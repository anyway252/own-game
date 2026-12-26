# 游戏主循环（Game Loop）

更新日期：2026-12-26 — M2.8。

## 1. 引擎与游戏分离

Application 负责生命周期、平台事件、输入、时间、帧率控制与退出。GameApplication 继承 Application，实现游戏逻辑。

~~~cpp
protected:
    virtual void OnUpdate(double deltaTime);
    virtual void OnRender();

    const Input& GetInput() const;
~~~

Application 提供虚析构函数及默认空钩子。OnUpdate 负责业务状态更新；OnRender 是未来渲染层的入口，目前没有实际图形输出。

## 2. 每帧顺序

实际控制流核心如下（排版简化）：

~~~cpp
m_timer.Reset();
while (!ShouldExit())
{
    auto frameStart = Clock::now();

    m_timer.Tick();
    m_input.BeginFrame();
    m_engine.PollEvent();
    processEvent();

    if (m_engine.ShouldClose())
        break;

    double deltaTime = std::min(
        m_timer.DeltaSeconds(), 0.1
    );

    OnUpdate(deltaTime);
    if (ShouldExit())
        break;

    OnRender();
    if (ShouldExit())
        break;

    if (config.targetFPS > 0)
        std::this_thread::sleep_until(
            frameStart + frameDuration
        );
}
~~~

BeginFrame 在轮询之前清除瞬时输入；游戏更新读取本帧已处理的事件；退出状态在事件处理、更新及渲染之后检查。

## 3. 帧率配置

~~~cpp
struct RunConfig
{
    std::uint32_t targetFPS{60};
};
Result<void> Run(RunConfig config = {});
~~~

| 调用 | 行为 |
| --- | --- |
| app.Run() | 默认 60 FPS |
| app.Run({.targetFPS = 144}) | 请求 144 FPS |
| app.Run({.targetFPS = 0}) | 关闭软件限帧 |

Run 在循环外按 1.0 / targetFPS 计算目标帧时间，并先检查零值避免除零。60 FPS 的预算约 16.67 ms；执行 5 ms 后剩余等待约 11.67 ms。超时帧不追加固定休眠。软件帧率控制不保证精确 FPS，未来需与 Vulkan present mode / VSync 协调；目前不支持运行期间动态调整。

## 4. 主动退出与清理

~~~cpp
void Application::RequestExit() noexcept
{
    m_exitRequested = true;
}
bool Application::ShouldExit() const
{
    return m_exitRequested || m_engine.ShouldClose();
}
~~~

Initialize 成功时清除退出标志。RequestExit 不直接销毁窗口；Run 返回后 main 调用 Shutdown，并检查 Result<void>。当前标志为普通 bool，仅在主线程访问。

## 5. 当前游戏示例

game/src/game_application.hpp 声明 GameApplication final : public Engine::Application。在 game_application.cpp 中重写两个钩子：持续按 W 时以 5 单位/秒累计一维位置，释放时输出位置日志；Esc 请求退出。OnRender 暂为空。main 初始化日志，创建 GameApplication，按 Initialize→Run→Shutdown 生命周期运行。

## 6. 自动化验收

ApplicationTest 五项：Initialize、InitializeTwice、ReinitializeAfterShutdown、RunWithoutInitialization、GameLoop。

GameLoop 测试使用 TestApplication，在第三次 OnUpdate 时调用 RequestExit，预期更新 3 次、渲染 2 次，最后一次模拟帧间隔位于 0~0.1 秒。测试使用不限帧模式。2026-12-26 的 Debug 日志记录 40/40 通过。

当前 gtest_discover_tests 的 DISCOVERY_TIMEOUT 30 是发现超时，非独立测试运行超时；建议后续增加运行超时以防主循环错误造成无限等待。

手动验收建议：检查 W 移动日志、Esc 退出、窗口关闭、鼠标模式与焦点切换；试验默认/144/不限帧配置。此次文档审阅未重新执行交互测试。

## 7. 下一阶段

M2.8 已完成实现且自动化测试通过。下一阶段为 Vulkan 渲染基础，按阶段设计 Instance、物理设备和逻辑设备、队列、Surface、Swapchain 及首个图形输出。固定步长物理、完整场景、GPU 同步、多线程和 AI 游戏接口不属于当前已实现能力。

相关文档：[时间系统](Timer-System.md) · [输入系统](Input-System.md) · [架构总览](overview.md)

