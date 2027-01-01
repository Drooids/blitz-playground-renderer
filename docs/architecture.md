# Architecture

How the engine is organised, and the rules that keep it easy to change. Read this before adding or
changing a module. The rules are checked by a script (`tools/check_deps.py`, run by `ctest`), so they
cannot silently rot.

## Layers

Code is stacked in layers. **A module may only use modules in the same layer or below it. Never above.**

    apps        sandbox/
    ------------------------------------------------------------------------
    layer 1     renderer            gui              camera
                 shader, mesh        ImGui wrapper    orbit / fly, view + projection
    ------------------------------------------------------------------------
    layer 0     core                math
                 window, file, log   Vec3, Vec4, Mat4
    ------------------------------------------------------------------------
    outside     SDL3, glad, Dear ImGui, stb_image   (third-party, see third-party.md)

Why it matters: if `math` knew about OpenGL, you could not test it without a graphics card. If `core` knew
about the renderer, you could not change the renderer without touching the window code. One-way arrows mean
you can understand, test and replace each module on its own.

### Who may include whom

The single source of truth is `tools/module_deps.txt`:

| Module | May include |
| --- | --- |
| `core` | nothing from the engine |
| `math` | nothing from the engine (plain C++ only: no OpenGL, no SDL) |
| `renderer` | `core`, `math` |
| `gui` | `core` |
| `camera` | `math` |

`sandbox/` and `tests/` are applications of the engine and may include anything.

## The modules today

| Module | What it is for | Public headers | Automated tests | Page |
| --- | --- | --- | --- | --- |
| `core` | Window, OpenGL context, reading files, logging | `window.h` `file.h` `log.h` | `test_file`; window via manual checklist | [core](modules/core.md) |
| `math` | Vectors and matrices, our own | `math.h` | `test_math`, `test_math_properties` | [math](modules/math.md) |
| `renderer` | Shader programs and meshes | `shader.h` `mesh.h` | `test_renderer_gl` (draws and reads pixels) | [renderer](modules/renderer.md) |
| `gui` | Debug panel (Dear ImGui wrapper) | `gui.h` | manual checklist (no logic of its own) | [gui](modules/gui.md) |
| `camera` | Orbit and fly cameras, view and projection matrices (no SDL, no OpenGL) | `camera.h` | `test_camera` (pure maths); input mapping via manual checklist | [camera](modules/camera.md) |

## Planned modules

Not built yet. Add each to `tools/module_deps.txt` when its folder is created.

| Module | Stage | May include |
| --- | --- | --- |
| `geom` (CPU mesh data) | 1 | `math` |
| `gen_shapes`, `gen_door` | 2 | `math`, `geom` |
| `assets` | 3 | `core`, `math`, `geom` |
| `scene` | 4 | `math`, `geom` |
| `theme` | 5 | `core`, `math` |
| `collision` | 7 | `math`, `geom` |

`renderer` will also include `geom`. Apps (`sandbox`, `workbench`, `game`) connect `scene`, `theme` and `renderer`.

## One frame, from top to bottom

    sandbox main loop
      |- SDL events ----------> core: window_handle_event / gui: gui_process_event
      |- (later) update game logic in fixed steps
      |- renderer: glUseProgram(shader.program) + mesh_draw(mesh)   <- uses math for matrices (step 5)
      |- gui: panel drawn on top
      '- core: window_swap

## How the tests mirror the layers

- **No GPU needed** (`math`, `file`, `camera`): plain unit tests, run anywhere, in milliseconds.
- **Anything that calls OpenGL** (`renderer`): tests with a hidden window that draw and read pixels back.
- **The architecture itself**: `dependency_rules` checks the table above on every `ctest`.

Details: [testing.md](testing.md).

## Folder map

    engine/<module>/   the module's code (headers are the public contract)
    sandbox/           the app we run while learning
    tests/             all tests, one program per area; blitz_test.h and gl_test.h are the helpers
    docs/              this documentation; docs/decisions/ explains WHY
    shaders/           GLSL files read at run time
    third_party/       small libraries kept in the repo (glad, stb); the rest are downloaded by CMake
    tools/             helper scripts and the module table

## Adding a module (the short version)

1. Add a row to `tools/module_deps.txt`, a library in `engine/CMakeLists.txt`, and a row in the table above.
2. Write the header first: the contract (see [module-standard.md](module-standard.md)).
3. Write tests in the same change (`blitz_add_test` in `tests/CMakeLists.txt`).
4. Copy `docs/modules/_template.md` and fill it in.
5. If you made a real choice between alternatives, add a record in `docs/decisions/`.

## Shortcuts that are allowed, and how they are tracked

A temporary shortcut gets a `TEMP:` comment in the code and a line in the *TEMP list* in
[engine-plan.md](engine-plan.md). Nothing temporary is allowed to be invisible.
