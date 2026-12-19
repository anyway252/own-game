# 游戏引擎事件系统（Event System）

| 项目 | 内容 |
| --- | --- |
| 所属项目 | FirstGameEngine |
| 开发阶段 | Milestone 2.5 — Event System |
| 记录日期 | 2026-12-19 |
| 实现环境 | C++23 / GLFW 3.4 / CMake / GoogleTest |
| 当前状态 | 基础事件生产与消费链路完成 |

本文记录本阶段确定的事件系统设计，作为后续 Input、Renderer 和 Game Loop 模块的开发依据。本文已根据 2026-12-19 上传的源码快照核对接口；代码片段为便于阅读统一了排版。

## 1. 设计目标

事件（Event）表示引擎运行过程中已经发生的事情，例如窗口关闭请求、帧缓冲区尺寸变化，以及未来的键盘与鼠标输入。

事件系统在平台层与应用层之间建立统一的数据传递机制：

- 将 GLFW 产生的窗口事件转换为引擎自己的数据类型。
- 让 Window 只负责接收、转换和保存事件，不直接依赖 Renderer、Input 或游戏逻辑。
- 通过 FIFO 队列传递事件，保持入队顺序。
- 在 Application 主循环中集中处理事件。
- 现阶段采用单窗口、主线程、单消费者模型，避免提前引入复杂事件总线或多线程机制。

## 2. 总体架构

### 2.1 事件传递流程

```mermaid
flowchart TD
    A["用户操作 / 操作系统事件"] --> B["GLFW"]
    C["Application::Run()"] --> D["Engine::PollEvent()"]
    D --> E["Window::PollEvent()"]
    E --> B
    B --> F["GLFW Callback"]
    F --> G["Window EventQueue::push()"]
    C --> H["Application::processEvent()"]
    H --> I["Engine::TryPopEvent()"]
    I --> J["Window::TryPopEvent()"]
    J --> K["EventQueue::tryPop()"]
    G --> K
    K --> L["事件类型判断与处理"]
```

从执行顺序来看，每次应用程序循环先调用平台事件处理，再消费引擎事件：

```text
Application::Run()
  ├─ Engine::PollEvent()
  │    └─ Window::PollEvent()
  │         └─ glfwPollEvents()
  │              └─ Callback()
  │                   └─ EventQueue::push()
  │
  └─ Application::processEvent()
       └─ Engine::TryPopEvent()
            └─ Window::TryPopEvent()
                 └─ EventQueue::tryPop()
                      └─ Application 根据事件类型进行处理
```

上述流程描述正常的逐帧处理路径。部分 GLFW 窗口操作也可能在事件轮询函数之外触发回调。

### 2.2 模块职责与所有权

| 模块 | 职责 |
| --- | --- |
| GLFW | 处理平台窗口事件，并调用注册的回调函数 |
| Window | 持有 GLFW 窗口及 EventQueue，将平台事件转换为引擎事件 |
| EventQueue | 保存事件、保持 FIFO 顺序、提供安全的出队接口 |
| Engine | 封装 Window，对 Application 提供事件轮询和出队接口 |
| Application | 组织运行循环，消费事件并决定后续行为 |

```text
Application
└── Engine（直接成员对象）
    └── Window（直接成员对象）
        ├── GLFWwindow*（底层窗口句柄）
        └── EventQueue（直接成员对象）
            └── std::queue<Event>
```

EventQueue 的生命周期与 Window 一致。事件由队列按值持有，取出后由调用者持有并销毁。

## 3. 事件类型

事件定义位于 `engine/include/Engine/event.hpp`，统一置于 `Engine` 命名空间。

```cpp
struct WindowCloseEvent
{
};

struct FramebufferResizeEvent
{
    int width;
    int height;
};

using Event = std::variant<
    WindowCloseEvent,
    FramebufferResizeEvent
>;
```

| 类型 | 数据 | 语义 |
| --- | --- | --- |
| WindowCloseEvent | 无额外数据 | 收到用户关闭窗口的请求 |
| FramebufferResizeEvent | width、height | 帧缓冲区的新像素尺寸 |

这里的 Resize 事件描述帧缓冲区像素尺寸，窗口位置移动属于不同的事件。未来 Vulkan Renderer 可以依据帧缓冲区尺寸变化决定是否重建 Swapchain。最小化窗口时尺寸可能为零，渲染器需要在后续实现中考虑这种情况。

### 为什么使用 std::variant？

`std::variant` 让同一个 Event 类型在不同时间保存不同的事件对象，并记录当前有效的类型。当前选择这一方式可以避免为每个事件建立虚函数继承体系。

处理事件可以使用：

- `std::get_if<T>(&event)`：类型匹配则返回指针，否则返回空指针。
- `std::holds_alternative<T>(event)`：检查当前事件是否为类型 T。
- `std::get<T>(event)`：在已知类型匹配的前提下获取事件数据。

新增事件类型时需要修改 Event 的 variant 类型列表，以及相应的消费逻辑。这是当前封闭事件类型集合的设计代价。

## 4. 事件队列（EventQueue）

EventQueue 暂时与事件类型放在同一个头文件中，是对 `std::queue<Event>` 的轻量封装。

```cpp
class EventQueue
{
public:
    void push(Event event)
    {
        m_events.push(std::move(event));
    }

    std::optional<Event> tryPop()
    {
        if (m_events.empty())
            return std::nullopt;

        Event event = std::move(m_events.front());
        m_events.pop();
        return event;
    }

    bool empty() const
    {
        return m_events.empty();
    }

private:
    std::queue<Event> m_events;
};
```

所需标准库头文件为 `<variant>`、`<queue>`、`<optional>` 和 `<utility>`。

| 接口 | 作用 |
| --- | --- |
| push(Event) | 将事件移动到队列尾部 |
| tryPop() | 取出队首事件，队列为空时返回 std::nullopt |
| empty() | 查询队列是否为空 |

`tryPop()` 返回 `std::optional<Event>`，因为队列为空是正常状态。外层 optional 表示事件是否存在，内层 variant 表示事件的实际类型。

`std::expected<T, Error>`（项目中的 Result<T>）继续用于可能失败且需要返回错误信息的操作，例如引擎初始化。

## 5. GLFW 回调与事件生产

### 5.1 关联 Window 对象

在 Window::Initialize() 中，成功创建 GLFW 窗口后注册回调。首先关联底层 GLFW 窗口与引擎 Window 对象：

```cpp
glfwSetWindowUserPointer(m_window, this);
```

GLFW 回调提供的是 `GLFWwindow*`，而事件队列属于引擎的 Window。借助 user pointer 可以在回调中找回对应的 C++ 对象：

```cpp
auto* self = static_cast<Window*>(
    glfwGetWindowUserPointer(window)
);
```

该指针仅引用 Window，不拥有 Window。现有 Window 禁止拷贝，且在当前结构中作为稳定的直接成员对象使用。因此 native 窗口存续期间，其关联的 Window 对象应保持有效。

### 5.2 窗口关闭回调

```cpp
glfwSetWindowCloseCallback(
    m_window,
    [](GLFWwindow* window) noexcept
    {
        auto* self = static_cast<Window*>(
            glfwGetWindowUserPointer(window)
        );

        if (self)
            self->m_eventQueue.push(WindowCloseEvent{});
    }
);
```

GLFW 收到关闭请求时会设置窗口关闭标记，并触发已注册的关闭回调。回调只生成事件，不执行窗口销毁。现阶段运行循环仍通过 ShouldClose() 判断退出条件。

### 5.3 帧缓冲区尺寸变化回调

```cpp
glfwSetFramebufferSizeCallback(
    m_window,
    [](GLFWwindow* window, int width, int height) noexcept
    {
        auto* self = static_cast<Window*>(
            glfwGetWindowUserPointer(window)
        );

        if (self)
        {
            self->m_eventQueue.push(
                FramebufferResizeEvent{width, height}
            );
        }
    }
);
```

### 5.4 平台事件轮询

```cpp
void Window::PollEvent()
{
    if (m_window)
        glfwPollEvents();
}
```

`glfwPollEvents()` 处理等待中的平台事件，并调用相关回调。没有事件时通常直接返回，因此适合需要持续更新与渲染的游戏主循环。Windows 等平台的窗口拖动、缩放操作可能暂时阻塞事件处理。

## 6. 事件消费与处理

Window 和 Engine 提供相同的出队接口，保持层间封装。

```cpp
std::optional<Event> Window::TryPopEvent()
{
    return m_eventQueue.tryPop();
}

std::optional<Event> Engine::TryPopEvent()
{
    return m_window.TryPopEvent();
}
```

Application 在 processEvent() 中循环取出所有待处理事件。

```cpp
void Application::processEvent()
{
    while (auto event = m_engine.TryPopEvent())
    {
        if (auto* resize =
            std::get_if<FramebufferResizeEvent>(&*event))
        {
            Log::Info(
                "Framebuffer resize {} x {} ",
                resize->width,
                resize->height
            );
        }
        else if (std::holds_alternative<WindowCloseEvent>(*event))
        {
            Log::Info("Window close requested");
        }
    }
}
```

当前处理逻辑通过日志验证事件链路。未来 Application 或引擎模块将在此基础上组织输入状态更新和渲染资源调整。

### 主循环接入

现阶段 Application::Run() 的循环主体为：

```cpp
while (!m_engine.ShouldClose())
{
    m_engine.PollEvent();
    processEvent();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(16)
    );
}
```

以上片段对源码中多余的 std: 标签进行了排版简化，不涉及源代码修改。每次先处理平台事件，再消费本轮产生的事件。当轮询过程中收到关闭请求时，本轮仍会处理关闭事件，下一轮退出循环。随后由 Application::Shutdown() 正常执行资源释放。

16 ms 的休眠是当前窗口验证阶段避免空转的临时措施，不是正式帧率控制机制，后续由 M2.7/M2.8 替代。

## 7. 生命周期和线程约束

- GLFW 的事件轮询、回调注册、窗口创建及销毁在主线程完成。
- 当前生产与消费均发生于主线程，EventQueue 不提供线程安全保证，暂不加锁。
- 当前清理接口为 Window::Clear()，内部持续调用 EventQueue::tryPop() 直至队列为空。Window::Shutdown() 尚未调用 Clear()；关闭后重新初始化同一个对象前，需要注意可能残留的旧事件。这是待完善的生命周期细节，而非已实现的自动清理。
- Application::processEvent() 应在每次事件轮询后执行，否则队列会积累未消费的事件。
- 事件回调保持轻量，不在回调中直接执行复杂游戏逻辑、渲染或资源销毁。
- 现阶段回调设计使用 noexcept。队列内部仍可能分配内存，若分配失败且异常未在回调内处理，则会导致终止。目前未实现内存不足恢复或有界队列。

## 8. 文件组织

```text
engine/
├── include/Engine/
│   ├── event.hpp          # 事件类型及 EventQueue
│   ├── window.hpp         # 事件队列成员、事件出队接口
│   ├── engine.hpp         # 平台事件处理接口
│   └── application.hpp    # processEvent 声明
└── core/engine/
    ├── window.cpp         # GLFW 回调注册、事件生产
    ├── engine.cpp         # 事件接口转发
    └── application.cpp    # 事件消费及运行循环

game/src/main.cpp          # 应用程序入口及错误处理（当前未显式调用 Log::Init）
tests/
├── event_test.cpp         # 事件队列测试
└── CMakeLists.txt         # 注册测试源文件
```

EventQueue 为头文件内实现，无需为它单独添加编译单元。

## 9. 测试与验收

### 单元测试

本阶段增加事件队列的两类测试：

| 测试 | 验证内容 |
| --- | --- |
| EmptyQueue | 空队列查询与出队行为正确 |
| FIFO | 不同类型的事件可入队，取出顺序正确，事件数据保持完整 |

构建与测试：

```powershell
cmake --build --preset ucrt64-debug
ctest --preset ucrt64-debug
```

已观察到的测试结果为 20/20 通过。该结果来自用户展示的 CTest 输出及上传快照中的 build/ucrt64-debug/Testing/Temporary/LastTest.log（20 项均记录 Test Passed.），本次文档更新未重新运行。

### 手动集成验证

```powershell
.\build\ucrt64-debug\game\GAME.exe
```

1. 改变窗口尺寸（拖动边缘或最大化），检查帧缓冲区尺寸日志。
2. 点击关闭按钮，检查关闭请求与引擎退出行为。
3. 确认窗口可以正常响应操作，程序能够正常结束。

预期日志示例（实际格式以日志系统设置为准）：

```text
[info] Framebuffer resize 1280 x 800
[info] Framebuffer resize 1440 x 900
[info] Window close requested
Engine shutdown!
```

开发过程中曾出现窗口缩放后无日志的现象，经用户确认，原因为最新的编辑器修改未保存。构建仍使用磁盘上的旧代码。保存后问题得到解决。因此，遇到类似现象应先检查文件是否保存及构建目标是否更新，再排查回调、事件队列、消费逻辑和日志配置（当前 main 未显式调用 Log::Init()）。

## 10. 当前边界与后续开发

| 项目 | 当前状态 |
| --- | --- |
| 基础窗口事件类型 | 已完成设计与实现 |
| FIFO 事件队列 | 已完成，基础测试通过 |
| GLFW 回调与 Application 消费 | 基础链路完成 |
| 键盘、鼠标及按键状态 | M2.6 Input System |
| 时间管理与每帧 Delta Time | M2.7 Timer / Delta Time |
| 正式 Game Loop | M2.8 Game Loop |
| 多窗口、多线程、订阅广播、事件合并 | 尚未实施，按实际需求评估 |
| Renderer 与 Swapchain 重建 | 未来渲染阶段接入 |

当前队列为单消费者、无固定容量上限的队列。频繁高频输入时，事件积压和性能问题应通过后续分析决定是否需要合并事件、有界容量或其他优化。

不提前增加 AI 专用事件接口，也不冻结未来的外部接入协议。长期 AI 原生游戏引擎愿景在对应模块开发时重新评估。

## 参考资料

- [GLFW 3.4 Window Guide](https://www.glfw.org/docs/3.4/window_guide.html)
- [GLFW 3.4 Window Reference](https://www.glfw.org/docs/3.4/group__window.html)

