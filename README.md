# First Game Engine

A personal 3D game engine developed with C++23, with Vulkan rendering planned.

## Project Overview

First Game Engine is a personal game engine project.
The goal is to build a modular and extensible 3D
game engine while exploring modern C++, computer
graphics, GPU programming and software architecture.

The engine and game application are maintained
as separate CMake targets.

## Technology Stack

- Language: C++23
- Compiler: MSYS2 UCRT64 GCC (16.2.0 in the recorded Debug build)
- Build System: CMake
- Build Generator: Ninja
- Testing Framework: GoogleTest
- Test Runner: CTest
- Logging: spdlog 1.15.3
- Window and platform events: GLFW 3.4
- Graphics API: Vulkan (planned)

## Project Structure

```text
first_game/
├── engine/
│   ├── include/
│   └── core/
│       ├── engine/      # Current runtime
│       ├── math/        # Planned
│       ├── platform/    # Planned separation
│       ├── rendering/   # Planned
│       └── concurrency/ # Planned
├── game/
│   └── src/
├── tests/
├── cmake/
├── third_party/
├── docs/
├── CMakeLists.txt
└── CMakePresets.json
```

## Build Instructions

### Requirements

- CMake 3.24+
- GCC with C++23 library support (including std::expected and its monadic operations)
- Ninja
- Git

Dependencies (spdlog, GLFW and GoogleTest 1.15.2) are downloaded via CMake FetchContent; the first configuration needs network access.

### Windows: MSYS2 UCRT64

The local CMakeUserPresets.json defines ucrt64-debug and ucrt64-release, inheriting the shared presets and selecting the compiler under C:/msys64/ucrt64/bin. Adjust the compiler paths if MSYS2 is installed elsewhere. Ensure the UCRT64 bin directory is on PATH when running the executable or tests directly.

~~~powershell
cmake --preset ucrt64-debug
cmake --build --preset ucrt64-debug
ctest --preset ucrt64-debug
.\build\ucrt64-debug\game\GAME.exe
~~~

For Release, use ucrt64-release in the configure, build and test commands.

### Shared Debug Build

When a compatible toolchain is already available in the shell:

```bash
cmake --preset debug
cmake --build --preset debug
```

### Shared Release Build

```bash
cmake --preset release
cmake --build --preset release
```

## Run Tests (shared Debug preset)

```bash
ctest --test-dir build/debug --output-on-failure
```

## Development Roadmap

- [x] Initial project skeleton
- [x] Engine and Game separation
- [x] Debug and Release presets
- [x] GoogleTest integration
- [ ] Core and Platform systems (Milestone 2)
  - [x] M2.1 Logging
  - [x] M2.2 Assertions and error handling (Error / Result)
  - [x] M2.3 Application lifecycle
  - [x] M2.4 GLFW window
  - [x] M2.5 Event system
  - [ ] M2.6 Input system
  - [ ] M2.7 Timer / Delta Time
  - [ ] M2.8 Game loop
- [ ] Vulkan rendering foundation
- [ ] Resource management
- [ ] 3D rendering pipeline
- [ ] Scene system
- [ ] Editor and tools
- [ ] Complete game demo

## Current Development Status

As of 2026-12-19: M2.5 is complete. The game opens a GLFW window, polls platform events, consumes queued close and framebuffer resize events and logs their arrival. The Debug CTest log in the supplied snapshot records 20/20 tests passed. No rendering pipeline exists yet; the 16 ms sleep in the application loop is temporary. Next: M2.6 Input System.

## Documentation

- [Architecture Overview](docs/architecture/overview.md)
- [Event System](docs/architecture/Event-System.md)
- [ADR-001: Static Engine Library](docs/decisions/ADR-001-static-engine-library.md)

## License

To be determined.
