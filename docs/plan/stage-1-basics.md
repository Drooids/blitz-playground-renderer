# Stage 1: renderer basics

**Goal:** understand and own the path from vertices to lit pixels.
**Done when:** you can fly around a lit cube, edit a shader and see it update, and `ctest -LE todo` is green.

**Scope:** depth, camera, indexed meshes, a minimal `geom` module, matrix uniforms, basic shaders, hot reload.
**Out of scope:** textures, materials, model loading, scene objects, collision.

Earlier work, done: math library, triangle, shaders from files, camera maths.

| Id | Task | Owner | Tests | Status |
| --- | --- | --- | --- | --- |
| 1.1 | Enable depth testing | AI | GL: near triangle wins regardless of draw order | done |
| 1.2 | Wire camera controls into the sandbox (steps in `modules/camera.md`) | AI | manual checklist | code done, visual check pending |
| 1.3 | Stop near equalling far in the panel, including typed input | AI | unit: projection stays finite | done |
| 1.4 | `mesh_create` header states only what is checked | AI | GL: bad arguments | done |
| 1.5 | `todo` test label; migrate module pages to Concept and Technical; script that checks pages and headings | AI | `ctest` | `todo` label done; rest pending |
| 1.6 | `geom` module: `MeshData` (position, normal, uv, color, indices); indexed drawing | AI | unit and GL | done |
| 1.7 | Box generator fills `MeshData` | Dren | counts, indices in range, unit normals | ready for you |
| 1.8 | Plane and sphere generators | AI | as 1.7 | plane done, sphere pending |
| 1.9 | Send model, view and projection matrices to the shader | Dren | GL: shape lands on expected pixels | ready for you |
| 1.10 | Lit shader (diffuse) | Dren | GL: lit face brighter than unlit | todo |
| 1.11 | Flat, vertex color and normals shaders; shape and shader dropdowns | AI | GL probes; manual | todo |
| 1.12 | Shader hot reload | AI | unit: change detection; GL: reload | todo |
| 1.13 | Remove finished `TODO(step...)` comments; refresh stale docs | AI | none | todo |

The fixed timestep moved to stage 7, where something first needs it.
