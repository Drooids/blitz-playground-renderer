# Blitz

A small 3D game engine, written in C++ in a "C style" (plain structs and functions),
built step by step as a way to learn graphics and engine programming.

**Status:** stage 0 - the project builds, opens a window with a GUI panel, and the math
tests exist but are red on purpose (you write the math). See `docs/engine-plan.md`.

## Build (Windows, Visual Studio 2022 or 2026)

1. Install Visual Studio 2022 or 2026 with the **Desktop development with C++** workload.
2. `File > Open > Folder...` and pick this folder. Visual Studio reads `CMakePresets.json`.
3. Choose **Windows MSVC Debug**, then build and run `sandbox`.

The first build downloads and compiles SDL3 and takes a few minutes. Full instructions,
command-line commands and troubleshooting: `docs/getting-started.md`.

## Where things are

| Folder | What it is |
| --- | --- |
| `docs/` | Plan, how-to guides and one explanation page per module. **Start with `docs/README.md`.** |
| `engine/` | The engine modules: `core` (window), `math`, `gui`, `renderer` (stage 1). |
| `sandbox/` | The app we run while learning. |
| `shaders/` | GLSL shader files (stage 1). |
| `tests/` | Unit tests (our math checked against GLM). |
| `third_party/` | Small libraries kept in the repo (glad, stb). Others are downloaded by CMake. |
| `cmake/` | Build helper files. |
| `assets/`, `tools/` | Empty for now. |
