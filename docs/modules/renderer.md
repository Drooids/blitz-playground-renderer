# renderer: shapes, shaders, cameras

Files: `engine/renderer/shader.*`, `engine/renderer/mesh.*` - Status: **stage 1, step 3 (shaders from files) in progress**; later steps are still the plan.

`renderer_set_defaults()` (`state.h`) turns on depth testing; call it once after the context exists.

## How the GPU draws a triangle (the short version)

1. We put **vertices** (points with positions, maybe colours and normals) into a **buffer** on the GPU.
2. We tell the GPU how to read that buffer (**vertex array object, VAO**: "3 floats of position, then 3 floats of colour...").
3. We issue a **draw call** ("draw these as triangles").
4. For each vertex the GPU runs our **vertex shader**: a tiny program that decides where on screen the vertex lands
   (this is where the model/view/projection matrices from [math.md](math.md) are applied).
5. The GPU works out which pixels each triangle covers (**rasterization**).
6. For each pixel it runs our **fragment shader**: a tiny program that decides the pixel's colour.
7. A **depth buffer** remembers how far away each pixel is, so near things hide far things.

Shaders are written in GLSL, in their own files in `shaders/`.

## Stage 1 scope

Hardcoded shapes (triangle, quad, cube, plane), four small shaders, orbit/fly/ortho cameras,
a GUI panel to pick shape/shader/camera, and shader hot reload. Nothing else: no model loading,
no textures, no materials. See [stage 1](../plan/stage-1-basics.md).

## The four shaders

| Shader | Idea |
| --- | --- |
| `flat_color` | One colour for the whole shape. The "hello world". |
| `vertex_color` | Each vertex has a colour; the GPU blends between them. Shows what *interpolation* is. |
| `normals` | Paints each surface by its normal (the arrow pointing out of it). Great for debugging. |
| `lit` | Diffuse lighting: brightness = `max(0, dot(normal, direction_to_light))`. Makes a cube look 3D. |

## Shader loading and hot reload (design)

- A shader = two files: `name.vert.glsl` and `name.frag.glsl`, loaded from `BLITZ_SHADER_DIR`.
- Compile errors are never fatal: the log is stored and shown in the GUI panel.
- **Hot reload:** remember each file's last-modified time. About twice a second (or when you press Reload) compare
  the times. If a file changed, compile into a **new** program. If compiling and linking both succeed, swap it in and
  delete the old one. If not, keep drawing with the old one and show the error. Result: you edit a shader, save, and the
  picture changes without restarting - and a typo never crashes anything.

## Cameras

- **Orbit:** circles a point (mouse drag rotates, wheel zooms). Easiest to start with.
- **Fly:** WASD + mouse look. The one the plan wants for stage 1.
- **Orthographic, 2D-style:** looks straight along one axis with no perspective. Objects kept at z = 0 behave like a 2D game,
  which is the new "2D playground".

## Keep the surface small

The rest of the engine should only call a few functions (create a mesh, create a shader, draw a mesh with a shader
and a camera). That keeps a later move to Vulkan or D3D12 possible. Do not design it bigger than that yet.

## Step 2: the triangle (what exists now)

Four small pieces of the code are left for you, marked `TODO(step2-A)` ... `TODO(step2-D)`. Search for `TODO(step2` to find them.

| Mark | File | What you write |
| --- | --- | --- |
| A | `sandbox/main.cpp` | The three vertices of the triangle (9 floats, clip space). |
| B | `engine/renderer/mesh.cpp` | Tell the VAO how to read the buffer: 3 floats per position, attribute 0. |
| C | `engine/renderer/shader.cpp` | Link the two compiled shaders into a program and check for errors. |
| D | `engine/renderer/mesh.cpp` | The draw call: bind the VAO, `glDrawArrays`. |

Already written for you: creating the buffer, binding it to a slot of the VAO, compiling one shader stage with
its error log, and the sandbox loop. Read those first, because C follows the pattern of the compile step.

**Symptoms while some pieces are still missing:** nothing is drawn, and the panel says *Shader program FAILED*
until C is done. After C but before B/D: a black screen with no error. That is normal, not a bug.

**Ownership rule:** whoever creates an OpenGL object destroys it, and always *before* the window and context are destroyed.

### Exercises after it works

1. Change the colour in the fragment shader and the triangle's corners.
2. Break the fragment shader on purpose (remove a semicolon): you should see a readable message and the program should not crash.
3. Tick *Wireframe*: you now see the three edges the GPU rasterizes.
4. Swap two vertices. Does anything change? (It will matter once we turn on back-face culling.)
5. Add a second attribute for colour per vertex: the first step of the `vertex_color` shader.

## Step 3: shaders from files (what exists now)

The two shaders no longer live as strings in `main.cpp`. They are files in `shaders/`:
`flat_color.vert.glsl` and `flat_color.frag.glsl`. Three pieces are left for you:

| Mark | File | What you write |
| --- | --- | --- |
| A | `engine/core/file.cpp` | `file_read_text`: read a whole file into a buffer. Tests: `tests/test_file.cpp`. |
| B | `engine/renderer/shader.cpp` | `shader_reload`: read the two files, build a program, swap it in only if it worked. |
| C | `sandbox/main.cpp` | The "Reload shaders" button and the red error text in the panel. |

### The two layers

- **Low level:** `shader_create_program(vertex_text, fragment_text, error, error_size)`. Works on text, and puts any
  compiler message into the `error` buffer you give it (it also still prints to the console).
- **High level:** the `Shader` struct (program ID, two file paths, last error). `shader_load` remembers the paths
  and loads; `shader_reload` loads again from the same paths.

### The rule that makes live editing safe

If a reload fails, **the old working program stays in use** and the error is stored in `shader.error`. You edit a
shader, make a typo, press Reload: the red message appears and the triangle keeps drawing. Fix the typo, press Reload:
the new version appears. Step 8 (hot reload) only adds "notice by itself when the file changed".

### Where do the file paths come from?

`sandbox/CMakeLists.txt` defines `BLITZ_SHADER_DIR` as the `shaders/` folder in your source tree, so you edit the
file in your editor and the program reads that same file. A shipped game would copy the shaders next to the executable.

### Memory ownership

`file_read_text` returns memory you must give back with `file_free_text`. A buffer that is never freed is a *leak*.
Every path out of `shader_reload` (the success path and each error path) has to free what it read.

### Exercises after it works

1. Change the colour in `flat_color.frag.glsl`, save, press **Reload shaders**: the triangle changes without restarting.
2. Remove a semicolon, Reload: the error appears in the panel, the triangle keeps drawing in its old colour.
3. Fix it, Reload: the error disappears.
4. Make a path wrong in `main.cpp` (e.g. `flat_colour`): you should see "Could not read ...".
5. Write a vertex shader whose output does not match what the fragment shader expects: a *link* error should show.
6. Why did we pass the message through `"%s"` in `ImGui::TextWrapped`?
