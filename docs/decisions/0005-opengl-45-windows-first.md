# D-0005 OpenGL 4.5 core, Windows first
Status: Accepted
Date: 2026-12-29

## Context
We want the fastest route to learning graphics. Vulkan and D3D12 are powerful but demand a lot of setup before the first triangle.

## Decision
Use **OpenGL 4.5 core profile** (direct state access, debug output) for the early stages, on **Windows first**. Keep the renderer's public surface small so a Vulkan/D3D12 backend remains possible. Linux/SteamOS comes later; macOS is not planned (OpenGL stops at 4.1 there).

## Alternatives
- **OpenGL 3.3:** wider reach, but no debug output or direct state access.
- **Vulkan/D3D12 now:** a steep start, and it would hide what we want to learn.

## Consequences
Needs a driver with 4.5, which any GPU from the last decade has. The debug callback gives readable errors. Software OpenGL (Mesa) can run the same tests on a server.
