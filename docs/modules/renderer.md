# renderer: shapes, shaders, cameras

Files: none yet - Status: **stage 1, not written**. This page explains the plan so you know what you are building.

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
no textures, no materials. See the checklist in [engine-plan.md](../engine-plan.md).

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
