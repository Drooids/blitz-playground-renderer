# D-0001 SDL3 for window and input
Status: Accepted
Date: 2026-12-29

## Context
We need a window, an OpenGL context and keyboard/mouse input on Windows now, Linux later. The old repo shipped both SDL2 and GLFW.

## Decision
Use **SDL3**, built as a static library from a pinned release by CMake (`cmake/Dependencies.cmake`).

## Alternatives
- **GLFW:** fine for windows and input, but nothing for audio or gamepads, which we will need.
- **SDL2:** SDL3 is the current major version, and the Dear ImGui backend for it is maintained.
- **Raw Win32:** more code and no Linux path.

## Consequences
One dependency covers window, input, and later audio and gamepad. Static linking means no `SDL3.dll` to ship. SDL's first build takes a few minutes.
