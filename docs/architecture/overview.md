# Architecture Overview

Updated: 2026-12-26 — Milestone 2.8 (Core & Platform).

## 1. Architecture

| Target | Type | Responsibility |
| --- | --- | --- |
| Engine | Static library | Reusable engine runtime |
| GAME | Executable | Entry point and game-specific logic |
| EngineTests | Test executable | Unit and basic integration tests |

~~~mermaid
flowchart LR
    G[GAME] --> E[Engine static library]
    T[EngineTests] --> E
    T --> GT[GoogleTest]
    E --> W[GLFW]
    E --> L[spdlog]
~~~

See [ADR-001](../decisions/ADR-001-static-engine-library.md) for the static library decision.

## 2. Core runtime modules

Headers are located in engine/include/Engine/, implementations in engine/core/engine/.

| Component | Responsibility |
| --- | --- |
| Application | Lifecycle, event consumption, timing and input integration, frame pacing, update/render hooks and graceful exit |
| Engine | Facade over Window and future engine subsystems |
| Window | GLFW window ownership, event callbacks and cursor mode |
| Event / EventQueue | Typed event payloads and FIFO delivery |
| Input | Keyboard and mouse state, per-frame transitions, scroll and focus |
| Timer | Monotonic elapsed time and raw Delta Time |
| Log | spdlog-based Info, Warn and Error APIs |
| Error / Result | Error codes and messages via std::expected |
| Assert | Debug invariant checks using ENGINE_ASSERT |
| GameApplication (GAME) | Game-specific OnUpdate and OnRender overrides |

Math, deeper platform separation, Vulkan rendering, concurrency, resources and scenes remain planned, not implemented.

## 3. Ownership and lifecycle

~~~text
main()
└── GameApplication : Engine::Application
    ├── Engine
    │   └── Window
    │       ├── GLFWwindow* (owned native window)
    │       └── EventQueue
    ├── Input
    └── Timer
~~~

Application and Engine own subsystems by value. Window is non-copyable and invokes Shutdown in its destructor. Only one active Window is supported; GLFW_NO_API leaves graphics initialization to the future renderer.

1. main initializes Log, constructs GameApplication and calls Initialize().
2. Application rejects double initialization and delegates to Engine.
3. Engine uses the default WindowConfig; Window validates it, initializes GLFW, creates the native window, registers callbacks and queues the initial focus state.
4. Result<void> propagates initialization errors. On success Application sets its initialized state and clears the exit-request flag.
5. main calls Run(), then Shutdown(), including when Run returns an error. Shutdown destroys the window, terminates GLFW and resets Input.

## 4. Execution and data flow

~~~mermaid
flowchart TD
    A[Reset Timer once] --> B[Check ShouldExit]
    B --> C[Frame start and Tick]
    C --> D[Input BeginFrame]
    D --> E[Poll platform events]
    E --> F[Drain event queue into Input]
    F --> G[Check window close flag]
    G --> H[Clamp Delta Time to 0.1 s]
    H --> I[OnUpdate]
    I --> J[Check ShouldExit]
    J --> K[OnRender]
    K --> L[Check ShouldExit]
    L --> M[Sleep until deadline if capped]
    M --> B
~~~

OS/user events become engine Event values through GLFW callbacks and are queued in Window. Application pulls them through Engine::TryPopEvent(), updates Input, then calls GameApplication::OnUpdate(). Game code queries a const Input& via protected GetInput().

Timer records real time. Application bounds the simulation interval to 100 ms and provides a configurable software frame cap, defaulting to 60 FPS. Zero disables that cap. RequestExit() sets a flag instead of destroying resources; the loop and all platform operations are currently single-threaded.

GLFW is linked PRIVATE; its native handle is forward-declared. spdlog is PUBLIC because the Log API uses formatting types. GAME links Engine privately. Public include visibility does not make every internal type a stable external API.

Related modules: [Event System](Event-System.md), [Input System](Input-System.md), [Timer System](Timer-System.md), [Game Loop](Game-Loop.md).

## 5. Testing architecture

CMake uses C++23, FetchContent, Ninja and separate Debug/Release build directories. Tests are registered via GoogleTest discovery when BUILD_TESTING is enabled.

| Suite | Latest Debug cases |
| --- | ---: |
| ApplicationTest | 5 |
| EventQueueTest | 3 |
| InputTest | 13 |
| TimerTest | 4 |
| ResultTest | 9 |
| LogTest | 3 |
| EngineTest | 1 |
| AssertTest | 2 |
| **Total** | **40** |

The local build/ucrt64-debug/Testing/Temporary/LastTest.log dated 2026-12-26 reports 40 passed and zero failures. The older Release log dated 2026-12-24 records 29 passing tests. This documentation review did not execute a new build, tests or interactive verification. Window lifecycle tests require a suitable windowing environment.

## 6. Current limitations and next steps

- Vulkan rendering and visible geometry are not implemented; OnRender() remains a placeholder.
- Variable-step updates and software pacing are not fixed-step physics or an exact FPS guarantee. VSync integration is pending.
- Current keyboard mappings cover W, A, S, D, Space, Escape, LeftShift and LeftControl; mouse mappings cover five buttons. No action rebinding, character input or controllers.
- Window::Shutdown() does not call Clear(): review stale queued events before relying on repeated window reuse. The reinitialization test does not explicitly assert old queue contents.
- Input's header lacks an include guard in the inspected version; adding one before wider header reuse is recommended.
- Cursor mode validates window state and mode but does not check GLFW errors after the call. Physical cursor behavior still needs manual verification.
- EventQueue and RequestExit() are not thread-safe; no multi-window support, async dispatcher or event bus.
- The AI-native game interface remains a future design direction, not an implemented protocol.

Next: **Milestone 3 — Vulkan rendering foundation**.

