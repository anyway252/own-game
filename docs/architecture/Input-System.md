# 输入系统（Input System）

更新日期：2026-12-26 — M2.6。

## 1. 职责和 API

Application 持有 Input。Window 负责平台事件及编码转换，Input 将 Event 变成可查询设备状态，GameApplication 决定具体业务行为。

| 查询或控制接口 | 含义 |
| --- | --- |
| IsKeyDown / IsMouseButtonDown | 当前持续按下 |
| IsKeyPressed / IsMouseButtonPressed | 本帧发生未按下→按下转换 |
| IsKeyReleased / IsMouseButtonReleased | 本帧发生按下→释放转换 |
| GetMouseX / GetMouseY | 最近采样的光标坐标 |
| GetMouseDeltaX / GetMouseDeltaY | 当前帧累计光标位移 |
| GetScrollX / GetScrollY | 当前帧累计滚动量 |
| HasFocus | 当前窗口输入焦点 |
| BeginFrame | 清除上一帧瞬时状态 |
| Reset | 清除所有设备状态与采样基准，保留焦点标志 |
| ResetMouseTracking | 清除位移，令第一次新采样成为基准 |
| OnEvent | 消费引擎事件 |

GetInput() 返回 const Input&。支持 W、A、S、D、Space、Escape、LeftShift、LeftControl，以及 Left、Right、Middle、Button4、Button5。无效枚举不用于访问状态数组。

## 2. 键鼠按键状态

键盘和鼠标各自使用三个 std::array<bool, Count>：Down、Pressed 和 Released。

| 操作 | Down | Pressed | Released |
| --- | ---: | ---: | ---: |
| 初始 | 0 | 0 | 0 |
| 接收按下 | 1 | 1 | 0 |
| 下一帧 BeginFrame | 1 | 0 | 0 |
| 接收重复事件 | 1 | 0 | 0 |
| 接收释放 | 0 | 0 | 1 |
| 下一帧 BeginFrame | 0 | 0 | 0 |

同帧按下并释放时，Down 为 false，而两个瞬时标记都可为 true。重复事件不产生新的 Pressed。当前按用户开发选择保留独立数组，未抽象通用 ButtonState 模板。

## 3. 鼠标移动和滚轮

首次 MouseMoveEvent 只建立坐标基准；后续将 x_new - x_old、y_new - y_old 累加到本帧位移。例如 100→120→150 累计 +50。BeginFrame 清除位移和滚动量而保留绝对坐标。滚轮 xOffset、yOffset 也累加。

## 4. 光标模式

Application::SetCursorMode(CursorMode) 经 Engine 转发至 Window，成功后调用 Input::ResetMouseTracking()。

| 模式 | GLFW 配置 | 用途 |
| --- | --- | --- |
| Normal | GLFW_CURSOR_NORMAL | 普通光标交互 |
| Captured | GLFW_CURSOR_DISABLED | 隐藏光标并提供连续虚拟坐标，供未来相机使用 |

切换模式后重新采样，以减少旧坐标造成的异常位移。当前未检查 glfwSetInputMode 调用后的 GLFW 错误状态，未实现原始鼠标运动扩展。

## 5. 窗口焦点

OnEvent 优先处理焦点事件，然后检查是否允许处理输入：

~~~cpp
if (auto* focus = std::get_if<WindowFocusEvent>(&event))
{
    m_focused = focus->focused;
    Reset();
    return;
}
if (!m_focused)
    return;
~~~

焦点变化时清空设备状态，未获得焦点时忽略输入，重新获得焦点时重建采样基准。清空状态不等同于人工产生释放事件。

## 6. 每帧集成

~~~cpp
m_input.BeginFrame();
m_engine.PollEvent();
processEvent();
OnUpdate(deltaTime);
~~~

游戏更新读取本帧消费完毕的状态。当前 demo 在 W 持续按下时执行 m_position += 5.0 * deltaTime，释放后记录位置。

## 7. 测试与限制

InputTest 共 13 项：KeyState、FrameState、KeyRepeat、PressAndReleaseInSameFrame、Reset、MouseInitialization、MouseDeltaAccumulation、MouseFrameState、MouseReset、MouseButtonState、ScrollAccumulation、WindowFocus、ResetMouseTracking。2026-12-26 保存的 Debug CTest 日志中全部通过，物理设备和捕获模式仍需手动验证。

目前无任意键位绑定、字符输入、手柄、多设备与跨线程访问；边沿记录为布尔量而非一帧内转换次数。已检视的 input.hpp 版本缺少 include guard，建议扩大复用前补上。

相关文档：[事件系统](Event-System.md) · [主循环](Game-Loop.md)

