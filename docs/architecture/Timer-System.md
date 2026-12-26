# 时间系统（Timer / Delta Time）

更新日期：2026-12-26 — M2.7。

## 1. 设计目标与接口

Timer 测量真实时间，Application 决定如何使用时间。

| 接口 | 职责 |
| --- | --- |
| Timer() | 构造时调用 Reset |
| Reset() | 将起点和上一采样点设为同一时刻，清除数值 |
| Tick() | 更新帧间隔、累计时间和上一采样点 |
| DeltaSeconds() | 最近一次 Tick 的时间间隔（秒） |
| ElapsedSeconds() | 截至最近一次 Tick 的累计时间（秒） |

Timer 使用 std::chrono::steady_clock，适合测量时间间隔，不依赖可被校时的墙上时钟。

## 2. 时间计算

~~~cpp
auto now = Clock::now();
m_delta = std::chrono::duration<double>(
    now - m_previous
).count();
m_elapsed = std::chrono::duration<double>(
    now - m_start
).count();
m_previous = now;
~~~

time_point 相减得到 duration；duration<double> 默认以秒表示，count() 提取数值。m_start 表示 Reset 时间，m_previous 表示上次采样。查询接口返回最近一次 Tick 的缓存值。

Application::Run() 循环前 Reset，每帧开始调用 Tick；首帧 delta 通常极小，后续包含上一帧的执行和等待时间。

## 3. 原始 Delta Time 与模拟 Delta Time

~~~cpp
constexpr double MaxFrameDelta = 0.1;
double deltaTime = std::min(
    m_timer.DeltaSeconds(), MaxFrameDelta
);
~~~

Timer 保留真实测量值；传给 OnUpdate() 的模拟间隔最多 100 ms。暂停、卡顿或断点后的超长帧不会产生过大单步移动。超出部分不会由当前可变步长逻辑补回，累计真实时间也不会因此改变。速度 × deltaTime 可减少帧率对移动速度的影响，但不等同于确定性的固定步长物理模拟。

## 4. 与帧率控制的关系

frameDuration = 1 / targetFPS 是目标帧预算，例如 60 FPS 约 16.667 ms；它不同于真实 Delta Time。主循环通过 sleep_until(frameStart + frameDuration) 进行软件限帧，详见 [Game Loop](Game-Loop.md)。

## 5. 测试与限制

TimerTest 四项为 Initialization、Tick、Accumulation、Reset。避免要求实际休眠时间严格等于请求的时长；验证计时正值、累计和重置。2026-12-26 Debug CTest 日志中全部通过。

未来可以引入可注入时钟、暂停/恢复策略、固定物理时间步长，目前尚未实现。

