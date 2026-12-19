# Architecture Overview

Updated: 2026-12-19 — Milestone 2.5 (Event System).

## 1. General Architecture

The project separates reusable engine functionality from the game application.

| CMake target | Type | Responsibility |
| --- | --- | --- |
| Engine | Static library | Reusable engine systems and core runtime |
| GAME | Executable | Application entry point and future game-specific logic |
| EngineTests | Test executable | Unit and basic integration tests |

~~~text
GAME ──────────────► Engine (static library) ──► GLFW
                          │
                          └───────────────────► spdlog
EngineTests ───────► Engine
       └───────────► GoogleTest
~~~

See [ADR-001](../decisions/ADR-001-static-engine-library.md) for the library type decision.

## 2. Module Organization

### Core runtime (implemented)

Implementation files are in engine/core/engine/, with headers in engine/include/Engine/.

| Component | Responsibility |
| --- | --- |
| Application | Initialization state, main loop, event consumption, shutdown |
| Engine | Facade over Window and future engine subsystems |
| Window | GLFW initialization, native window ownership and event production |
| Event / EventQueue | Typed event data and FIFO delivery |
| Log | spdlog-based formatted Info, Warn and Error APIs |
| Error / Result | Explicit error codes and messages; std::expected<T, Error> |
| Assert | Debug-only invariant checking using ENGINE_ASSERT |

### Planned modules

- **Math:** vectors, matrices and quaternions.
- **Platform:** deeper separation of platform-specific code, starting with windowing and input. Window currently lives in the core runtime directory.
- **Rendering:** Vulkan initialization, GPU resource management and rendering pipeline.
- **Concurrency:** multithreading and task scheduling.

The corresponding directories under engine/core/ are placeholders, not implemented subsystems.

## 3. Ownership and Lifecycle

~~~text
main()
└── Application
    └── Engine
        └── Window
            ├── GLFWwindow* (owned native window)
            └── EventQueue
                └── std::queue<Event>
~~~

The C++ runtime objects are direct members of their owners. Window is non-copyable and invokes Shutdown in its destructor. The native window is created with GLFW_NO_API, leaving graphics initialization to the future renderer. Only one active Window is currently supported.

### Initialization

1. main creates Application and calls Initialize.
2. Application rejects double initialization and calls Engine::Initialize.
3. Engine creates the default WindowConfig and calls Window::Initialize.
4. Window validates dimensions, initializes GLFW, creates a native window and registers callbacks.
5. Errors propagate upward as Result<void>. Application marks itself initialized only on success. main reports errors and returns a nonzero exit code.

### Main loop and shutdown

~~~text
Application::Run()
  while (!Engine::ShouldClose())
    Engine::PollEvent()
    Application::processEvent()
    sleep_for(16 ms)  // temporary
Application::Shutdown()
  Engine::Shutdown()
    Window::Shutdown()
      glfwDestroyWindow()
      glfwTerminate()
~~~

The game entry point explicitly shuts down after Run returns and checks the run result. Window additionally provides destructor cleanup. The loop exits through GLFW's close flag; the close event is currently a notification.

## 4. Event System

~~~text
OS / user action
   ↓
GLFW callback (normally during glfwPollEvents)
   ↓
Window::m_eventQueue.push(Event)
   ↓
Window::TryPopEvent() → Engine::TryPopEvent()
   ↓
Application::processEvent()
   ↓
Log / future input and renderer handling
~~~

Event is a std::variant of WindowCloseEvent and FramebufferResizeEvent. EventQueue stores events by value in FIFO order. Its tryPop() returns std::optional<Event> to represent a pending event or an empty queue.

This initial model is single-threaded with one consumer. No event bus, asynchronous dispatcher or device input state has been implemented.

See [Event System](Event-System.md) for callback registration, event queue details and tests.

## 5. API Boundaries

Engine and Application serve as higher-level interfaces. Game should not access raw GLFW handles or rely directly on platform implementation.

Headers are placed under engine/include/Engine/. The directory is currently PUBLIC in CMake, so all these headers are technically accessible to dependent targets. This does not imply that every internal component is intended as a stable game-facing API.

GLFW is linked PRIVATE and its native handle is forward-declared in the Window header. spdlog is linked PUBLIC because the Log header uses fmt types provided through spdlog. GAME links Engine privately.

## 6. Build and Testing Architecture

CMake selects C++23, fetches dependencies via FetchContent and generates Ninja build rules. Shared Debug/Release presets and local UCRT64 presets isolate build directories. Tests are included when BUILD_TESTING is enabled and registered using gtest_discover_tests.

| Suite | Debug cases |
| --- | ---: |
| ApplicationTest | 3 |
| EventQueueTest | 2 |
| ResultTest | 9 |
| LogTest | 3 |
| EngineTest | 1 |
| AssertTest | 2 |
| **Total** | **20** |

The Debug assertion death test is excluded under NDEBUG. Application and Engine lifecycle tests currently initialize GLFW and therefore require a suitable windowing environment.

The supplied local CTest log records 20 passing tests on 2026-12-19. No new build or test execution was performed for this documentation update.

## 7. Current Limitations and Next Steps

- The runtime can create a window and consume close and framebuffer resize events; no rendering is implemented.
- Input state, timing and formal update/render scheduling are pending.
- The temporary 16 ms sleep is not a proper frame limiter with accurate Delta Time.
- Window exposes Clear() separately; Shutdown() does not call it. Pending events may remain if the same Window object is reinitialized without clearing.
- Log::Init() exists but is not called by the current game entry point; spdlog uses its default logging configuration unless initialized elsewhere.
- Future renderer work should handle zero-sized framebuffers and swapchain recreation.

Next: **M2.6 Input System**, extending the event chain with keyboard and mouse events and input state. The AI-player interface remains a long-term design direction and is not part of the current implementation.
