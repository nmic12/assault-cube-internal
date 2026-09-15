# AssaultCube Internal

A C++ project created to explore low-level Windows programming, process memory interaction and runtime application behavior using AssaultCube as a learning environment.

The project focuses on understanding how an application can interact with memory and game structures from inside the target process.

## What I Worked On

My main contribution to the project is contained in:

```text
Hack/*
features/*
```

These components contain the core application and feature logic that I implemented.

External libraries and supporting components used by the project were not written by me.

## Technical Concepts

While developing this project, I worked with:

- C++
- Pointers
- Memory addresses and offsets
- Runtime memory reading and writing
- DLL injection concepts
- In-process application logic
- ImGui
- Debugging native applications

## Architecture

At a high level, the project follows this structure:

```text
Target Process
     │
     ▼
Injected C++ Module
     │
     ├── Memory / Game State
     │
     ├── Feature Logic
     │
     └── ImGui Interface
```

Because the module runs inside the target process, it can directly interact with runtime memory structures through pointers and offsets.

## Learning Goals

The main objective of this project was to gain practical experience with concepts that are difficult to explore through traditional application development, including:

- How native applications organize data in memory
- Pointer-based access to runtime structures
- Reading and modifying values at runtime
- Working with offsets
- DLL-based modules
- Debugging low-level C++ code
- Integrating a real-time user interface with ImGui

## Technologies

- C++
- Windows
- ImGui
- DLLs

## Disclaimer

This project was developed as a personal learning project focused on C++, memory management concepts and low-level software behavior.

It is published as part of my programming portfolio to document the technical concepts explored during development.
