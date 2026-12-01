
# First Game Engine

A 3D Game Engine developed with C++20 and Vulkan.

## Project Overview

First Game Engine is a personal game engine project.
The goal is to build a modular and extensible 3D
game engine while exploring modern C++, computer
graphics, GPU programming and software architecture.

The engine and game application are maintained
as separate CMake targets.

## Technology Stack

- Language: C++20
- Compiler: GCC 13.2
- Build System: CMake
- Build Generator: Ninja
- Testing Framework: GoogleTest
- Test Runner: CTest
- Graphics API: Vulkan (planned)

## Project Structure

```text
first_game/
├── engine/
│   ├── include/
│   ├── core/
│   ├── math/
│   ├── platform/
│   ├── rendering/
│   └── concurrency/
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
- GCC with C++20 support
- Ninja
- Git

### Debug Build

```bash
cmake --preset debug
cmake --build --preset debug
```

### Release Build

```bash
cmake --preset release
cmake --build --preset release
```

## Run Tests

```bash
ctest --test-dir build/debug --output-on-failure
```

## Development Roadmap

- [x] Initial project skeleton
- [x] Engine and Game separation
- [x] Debug and Release presets
- [x] GoogleTest integration
- [ ] Core and Platform systems
- [ ] Vulkan rendering foundation
- [ ] Resource management
- [ ] 3D rendering pipeline
- [ ] Scene system
- [ ] Editor and tools
- [ ] Complete game demo

## License

To be determined.
