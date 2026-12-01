
# Architecture Overview

## 1. General Architecture

The project consists of two main targets:

- Engine: A reusable C++ library.
- Game: An executable application that depends on Engine.

The Engine provides reusable functionality,
while Game contains application-specific logic.

## 2. Module Organization

### Core

Responsible for fundamental engine functionality,
including engine lifecycle management.

### Math

Will provide mathematical abstractions such as:

- Vector
- Matrix
- Quaternion

### Platform

Responsible for platform-dependent functionality,
such as window management and input handling.

### Rendering

Responsible for graphics rendering and GPU resource
management. Vulkan will be introduced in a later phase.

### Concurrency

Will provide multithreading and task management
functionality.

## 3. Dependency Structure

```text
        Game
         |
         v
       Engine
         |
    +----+----+
    |    |    |
   Core Math Platform
         |
      Rendering
         |
      Concurrency
```

This diagram represents the planned module
organization, not the final dependency graph.

## 4. Public API and Private Implementation

Public headers are placed under:

engine/include/

Internal implementation files are maintained
inside the corresponding engine modules.

Game should interact with Engine through its
public interfaces rather than depending on
internal implementation details.

## 5. Build Architecture

CMake manages project configuration and target
dependencies.

Ninja executes the generated build rules.

GCC compiles C++ source files.

Debug and Release configurations use separate
build directories through CMake Presets.

## 6. Testing Architecture

GoogleTest provides unit testing functionality.

CTest discovers and executes registered tests.

Tests are maintained independently from the
Game executable.
