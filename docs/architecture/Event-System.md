# 游戏引擎事件系统（Event System）

更新日期：2026-12-26。所属阶段：M2.5 基础事件、M2.6 输入扩展、M2.8 主循环接入。

## 1. 设计目标与结构

Window 将 GLFW 产生的事件转换成引擎定义的数据，并按 FIFO 顺序保存。Application 统一消费事件并更新 Input；游戏层不直接依赖 GLFW。当前为单窗口、主线程、单消费者模型。

~~~mermaid
flowchart TD
    A[用户操作或系统事件] --> B[GLFW Callback]
    B --> C[Window EventQueue]
    C --> D[Engine TryPopEvent]
    D --> E[Application processEvent]
    E --> F[Input OnEvent]
    E --> G[事件日志]
    F --> H[GameApplication OnUpdate]
~~~

## 2. 事件类型

事件定义位于 engine/include/Engine/event.hpp。Event 使用 std::variant，保存当前有效的一种事件对象。

| 事件 | 数据 | 语义 |
| --- | --- | --- |
| WindowCloseEvent | 无 | 窗口关闭请求 |
| FramebufferResizeEvent | width, height | 帧缓冲区像素尺寸变化 |
| KeyPressEvent | key | 键盘按下 |
| KeyReleaseEvent | key | 键盘释放 |
| KeyRepeatedEvent | key | 键盘重复 |
| MouseMoveEvent | x, y | 光标位置 |
| MouseButtonPressEvent | button | 鼠标按钮按下 |
| MouseButtonReleaseEvent | button | 鼠标按钮释放 |
| MouseScrollEvent | xOffset, yOffset | 水平与垂直滚动量 |
| WindowFocusEvent | focused | 输入焦点变化或初始状态 |

KeyCode 与 MouseButton 由引擎定义。Window 的 ToKeyCode、ToMouseButton 映射 GLFW 编码，忽略未识别值。Resize 描述的是像素尺寸而非窗口位置；未来渲染器需处理零尺寸及 swapchain 重建。

## 3. EventQueue

EventQueue 是 std::queue<Event> 的简单封装，事件由队列按值持有。

~~~cpp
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
~~~

empty() 查询是否为空。optional 表示事件是否存在，variant 表示事件的具体类型。std::get_if<T>(&event) 检查类型并返回匹配对象指针，std::holds_alternative<T>(event) 判断类型；Result<T> 仍用于可能失败且需要明确错误信息的操作。

## 4. GLFW 回调

初始化时通过 glfwSetWindowUserPointer(m_window, this) 关联 Window；回调通过 glfwGetWindowUserPointer(window) 取回对应对象并向 m_eventQueue 入队。

| GLFW 接口 | 事件 |
| --- | --- |
| glfwSetWindowCloseCallback | WindowCloseEvent |
| glfwSetFramebufferSizeCallback | FramebufferResizeEvent |
| glfwSetKeyCallback | KeyPressEvent, KeyReleaseEvent, KeyRepeatedEvent |
| glfwSetCursorPosCallback | MouseMoveEvent |
| glfwSetMouseButtonCallback | MouseButtonPressEvent, MouseButtonReleaseEvent |
| glfwSetScrollCallback | MouseScrollEvent |
| glfwSetWindowFocusCallback | WindowFocusEvent |

注册焦点回调之后，Window 还通过 glfwGetWindowAttrib(m_window, GLFW_FOCUSED) 获取并入队初始焦点值。窗口关闭回调只生成通知；Window::ShouldClose() 读取 GLFW 关闭标记，回调不直接销毁窗口。

## 5. 消费与每帧顺序

Window::TryPopEvent() 调用队列的 tryPop()；Engine::TryPopEvent() 转发给 Window。

~~~cpp
m_input.BeginFrame();
m_engine.PollEvent();
processEvent();
~~~

Application::processEvent() 的核心：

~~~cpp
while (auto event = m_engine.TryPopEvent())
{
    m_input.OnEvent(*event);
    // 记录 Resize、Close、KeyPress、
    // KeyRelease、KeyRepeated 等事件日志。
}
~~~

Input 接收所有事件，处理键鼠状态、鼠标移动、滚轮和焦点；GameApplication 通过 GetInput() 查询结果。某些平台操作可能在显式轮询之外触发回调，因此回调应保持轻量、队列应及时消费。

## 6. 生命周期与边界

- 生产和消费均在主线程执行，EventQueue 无线程安全保证。
- Window::Clear() 可排空队列，但当前 Shutdown() 尚未调用 Clear()；重复初始化应注意残留旧事件。
- 当前队列无固定容量上限，无事件合并、订阅广播、多消费者或内存池。
- 部分回调声明为 noexcept，而入队可能分配内存，尚未制定内存不足处理策略。
- 新增事件类型需同步修改 Event variant 与相关消费逻辑。暂不增加 AI 专用协议。

## 7. 测试与验收

EventQueueTest 包括 EmptyQueue、FIFO、KeyboardEvent 三项。InputTest、ApplicationTest 进一步验证状态处理和主循环。2026-12-26 保存的 Debug CTest 日志记录全部 40 项通过；本次未重新测试。

~~~powershell
cmake --build --preset ucrt64-debug
ctest --preset ucrt64-debug --output-on-failure
~~~

手动检查窗口缩放、关闭、键盘日志及切换窗口焦点。此次文档更新未重新进行交互测试。

相关文档：[输入系统](Input-System.md) · [主循环](Game-Loop.md)

