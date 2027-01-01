# D-0002 glad as the OpenGL loader
Status: Accepted
Date: 2026-12-29

## Context
OpenGL functions live inside the graphics driver and must be looked up at run time. The old repo used GLEW (and had a bug caused by GLEW's global `glewExperimental` flag being shadowed by a variable).

## Decision
Use **glad**, generated for exactly OpenGL 4.5 core, and keep the generated source in `third_party/glad/`.

## Alternatives
- **GLEW:** needs a DLL, loads every version, and has the experimental-flag trap.
- **Hand-written loader:** pointless work.

## Consequences
No DLL. Only the functions we asked for exist, so using something newer than 4.5 is a compile error, not a silent failure. To change version or extensions, regenerate (command in `third_party/glad/README.md`).
