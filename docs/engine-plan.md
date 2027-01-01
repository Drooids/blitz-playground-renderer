# Engine Plan: C++ in C Style, Data-Driven Entities

Working plan. First written December 15, 2026. **Updated December 31, 2026.**

## What changed in this update (December 31)

* Work is now split into two tracks, **learn** and **engine**, and every task is tagged **[L]** or **[E]**.
* Every module must meet the [module standard](module-standard.md): a header contract, a docs page, decision records and **tests**.
  Tests are part of "done" for every step (see the Tests column in stage 1).
* Added [architecture.md](architecture.md), [testing.md](testing.md) and [decisions/](decisions/).
* Stage 0 is done. Stage 1 steps 1 to 3 are done or in progress; steps 4 to 9 now have owners and required tests.

*Earlier (December 29):* stage 0 and stage 1 written, OpenGL 4.5 core chosen, platform and library decisions added, asset import and the rest moved to Future features.

## Decisions so far

* **Language:** C++ written in a C style. No exceptions, no RTTI, no deep inheritance. Flat structs, free functions, arenas and handles. STL stays out of hot paths.
* **Physics scope (to start):** raycasts, sphere/capsule/AABB overlap, static triangle mesh collision, hitboxes and hurtboxes, simple trajectories, glass breaking as an event. No rigid body solver. Jolt stays an option for later.
* **Scripting:** none at first. Behaviors are native C++ with DLL hot reload. Lua is embedded later only if it is missing. No custom language, no Blueprint-style visual scripting for gameplay.
* **Node graph (maybe later):** a dataflow graph for the procedural modelers only, since those are a closed set of geometry operations.
* **Graphics API:** **OpenGL 4.5 core** for the early stages. Move to Vulkan or D3D12 only after the graphics concepts are understood and some parts have been written by hand. Keep the renderer interface small so a later backend swap stays possible.
* **Platform:** Windows first. Linux (including SteamOS) is a later version. macOS is not planned (OpenGL stops at 4.1 there).
* **Libraries:** SDL3 (window and input), glad (OpenGL loader), stb_image (images, from stage 2), Dear ImGui (debug GUI). See `third-party.md`.
* **Math:** our own small library (`Vec3`, `Vec4`, `Mat4` as plain structs plus free functions), checked by unit tests against GLM. GLM is used only in tests. Revisit after stage 3: keep our own or adopt GLM.
* **Build:** CMake with pinned downloads (FetchContent), no committed binaries, presets for Visual Studio and Ninja. Debug builds use sanitizers (ASan everywhere; UBSan needs Clang on Windows).
* **2D playground:** the old 2D code is retired (kept on a `legacy-2d` branch). 2D experiments now use the 3D renderer with an orthographic camera looking down one axis, with objects kept at z = 0. The TypeScript engine stays as a quick math lab.
* **Documentation (learning rule):** every module gets a page in `docs/modules/` and plain-language comments in the code, written for someone learning. Docs are updated in the same commit as the code.

## How we work: two tracks

* **Learn track `[L]`** - you write it by hand in `learn/` (skeleton and tests provided, or just a goal). Used for the
  core graphics and maths ideas worth understanding from the inside.
* **Engine track `[E]`** - written quickly, complete and tested, in `engine/`. Used for plumbing and tools. The engine may
  pull ahead of `learn/`; that is fine as long as every module meets the [module standard](module-standard.md), so it can
  be studied and changed later.
* **Graduation:** a hand-written exercise that passes its tests moves into `engine/`.
* **TEMP:** if the engine track needs something not yet written by hand, it is marked `TEMP: replace with own` in the code
  and listed in the TEMP list at the end of this file.
* **Re-tagging is allowed.** Change a tag whenever you want to learn something that was marked `[E]`, or skip something marked `[L]`.
* **Tests are part of every task.** A task is not finished until its tests exist and `ctest` is green. A bug fix starts with a test
  that fails. See [testing.md](testing.md) and [decisions D-0007 and D-0008](decisions/).

## Architecture

* **Entities** are handles (index plus generation) into flat arrays.
* **Components** are plain structs: mesh, collider, material, and behaviors such as Openable, Lockable, Breakable.
* **Behaviors** never reference each other directly. They talk through events (on\_interact, on\_damage, on\_unlock(key\_id)).
* **Materials** are a shader plus parameters and textures. One shader, many materials.
* **Authored as data:** levels and prefabs are text files that name components and give values. Data files describe, they do not compute.
* **Registry:** a table from component name to its code (size, create, update, on\_event). It exists because C++ cannot turn a string from a data file into a type at runtime. The loader never changes when a component is added.
* **Wiring in data:** on Button.pressed -> door\_front.Openable.open.
* **Script component (later):** just another registry entry pointing at a Lua file. The file is shared and cached by path, and each entity has its own state table.

## Build order

Each stage ends with something that runs. Do not start a stage until the previous one works.

### Stage 0. Clean base (**done**)

* Tag the current repo `v0-learning`. Move the 2D book code to a `legacy-2d` branch.
* New folder layout, dependencies downloaded by CMake, old committed binaries deleted **last**, after the new build works in both CMake and Visual Studio.
* Fresh clone builds with one command (or opening the folder in Visual Studio), sanitizers available in Debug.

**Done when:** a fresh clone builds, `sandbox` opens a window with a GUI panel, and the tests build. *Result: confirmed on Windows; the old code lives on a separate GitHub branch.*

### Stage 1. A learning renderer: window, shapes, shaders, cameras

Keep it as simple as possible: this stage is for learning how graphics works, not for building features. Each step is small and runnable,
and **each step ends with its tests green**.

| # | Step | Track | Tests that must exist | Status |
| --- | --- | --- | --- | --- |
| 1 | Math basics (`Vec3`, `Mat4`, ...) | [L] | `test_math`, `test_math_properties` | done |
| 2 | A triangle: vertex buffer, VAO, shader, draw call | [L] | `test_renderer_gl`: draw and read the pixels back | done |
| 3 | Shader loader: files, errors on screen, keep-old-on-failure | [L] | `test_file`, `test_renderer_gl` (reload rules) | in progress |
| 4 | Shapes: index buffers and the cube | [L] | unit: vertex/index counts, indices in range, normals have length 1; GL: draw probe | next |
| 4b | Plane and sphere generators | [E] | same as 4 | |
| 5 | Uniforms and transforms: send model/view/projection matrices to the shader | [L] | GL: a transformed shape lands on the expected pixels | |
| 5b | Camera module: orbit, fly, orthographic ("2D playground" view) | [E] | unit: camera maths (positions, matrices, clamping); input mapping via manual checklist | module done and tested (`test_camera`); appears on screen after step 5 |
| 6 | Shaders: `lit` (diffuse lighting maths) | [L] | GL: pixel probes on lit and unlit faces | |
| 6b | Shaders: `flat_color`, `vertex_color`, `normals` | [E] | GL: one pixel probe each | |
| 7 | GUI panel: shader and shape dropdowns, camera settings, wireframe, error text | [E] | manual checklist (no logic of its own); any list/selection logic is unit tested | |
| 8 | Shader hot reload: notice changed files by itself | [E] | unit: file-change detection with temp files; GL: edit file, reload, new colour | |
| 9 | Fixed timestep loop | [L] | unit: the accumulator gives the right number of steps for given frame times | |

**Done when:** you can pick any shape and any shader in the GUI, move around with a fly camera, edit a shader in your editor and see it
update live, and `ctest` is green (unit and GL).

**Not in stage 1:** model loading, textures, materials, the CPU mesh builder, entities, shadows. They are in Future features.

### Stage 2. Entities and transforms *(proposed: [E] with the transform maths [L])*

Handles and flat arrays. Spawn doors with plain C++ functions. No data files or registry yet.
*Note:* before starting, analyze **asset import** (glTF first: meshes, textures, how materials are encoded) and decide whether a first importer belongs in this stage. Meanwhile it is parked in Future features.

### Stage 3. Collision *(proposed: collision maths [L], plumbing and debug draw [E])*

Sphere, capsule, and AABB against a static triangle mesh. Raycast, sweep, and overlap behind one small interface. Swept test for projectiles. Then the character controller (collide and slide). Needs debug-drawn colliders and a spatial structure for the triangle mesh (see Future features).

### Stage 4. Behaviors in C++ *(proposed: [E])*

Openable, Lockable, Breakable as plain structs with update functions and events. Build the rock-breaks-glass case.

### Stage 5. Hot reload *(proposed: [E])*

Move behaviors into a DLL and reload while the game runs. (Design note: this works best if there are no global singletons and all state lives in memory owned by the host program. The new layout avoids singletons for this reason.)

### Stage 6. Data files and registry *(proposed: [E])*

Parser, registry, spawn\_from\_data. Built only after the pain of hand-written spawn functions is real.

### Stage 7. Prefabs and event wiring in data *(proposed: [E])*

### Stage 8. Procedural modelers *(proposed: geometry ideas [L], tooling [E])*

Door first, since it exercises mesh, collider, and a data block together. Then wall, house, building. Needs the CPU-side mesh builder from Future features.

### Stage 9. Lua, if still wanted *(proposed: [E])*

Add Script as one more registry entry.

## Rules for every stage

* Build a tiny test scene, not a general feature. One demo covers stages 2 to 6: a door you can walk up to, open, lock, and smash with a thrown rock.
* Projectiles use swept tests, never discrete overlap checks.
* Use a fixed update step with interpolation for rendering.
* Keep collision queries behind an interface so Jolt can be swapped in later.
* Compile debug builds with ASan/UBSan.
* Every module gets a docs page and plain-language code comments (see Decisions).
* Every module meets the [module standard](module-standard.md), including **tests for each public function** (normal, edge and failure case). A bug fix starts with a failing test.
* Dependencies point downward only ([architecture.md](architecture.md)); `ctest` checks it.
* Analyze first, then change slowly: no stage starts without its scope written down here.

## Future features (parked, not scheduled)

**Asset pipeline**
* glTF 2.0 import (via cgltf, a single-header C loader): meshes, hierarchy, materials, textures. Analyze first how textures are attached and how materials are encoded (glTF uses base color, metallic-roughness, normal map, emissive).
* FBX import (via ufbx) when FBX files actually appear; Blender can convert FBX to glTF in the meantime. OBJ as a simple debug format.
* Asset cooker: an offline tool converting source formats to our own binary format so the game loads only that.
* Texture compression (KTX2 / BC7), mipmaps, correct sRGB handling.

**Rendering**
* CPU-side mesh builder (required by the stage 8 procedural modelers).
* Blinn-Phong highlights, then PBR; shadow maps; HDR and tone mapping.
* Frustum culling, draw batching, instancing (repeated building pieces).
* Text rendering (stb\_truetype) and in-game UI such as "Press E" prompts.

**Tooling and quality**
* Debug draw (lines, boxes, colliders) - needed for stage 3.
* Profiler (Tracy), asserts, richer logging.
* CI on GitHub Actions running `ctest` on Windows and Linux (the tests already run headless).
* Golden-image comparison for rendering tests, once scenes are too complex for pixel probes.
* Unit tests for collision as soon as stage 3 starts (written first).
* Frame and scratch allocators alongside the arenas.

**Gameplay systems**
* Transform hierarchy (parent/child; doors need hinges).
* Spatial acceleration for triangle meshes (BVH or grid).
* Audio (miniaudio plus stb\_vorbis); glass breaking needs a sound.
* Input action mapping, rebinding, gamepad.
* Tweens and animation (door opening), later skeletal animation.
* Save/load.

**Platform and API**
* Linux / SteamOS support.
* Vulkan or D3D12 backend, after OpenGL is understood.
* License tracking for every dependency before shipping commercially.

## Glass breaking

Treat it as an event. On impact, compare speed or impulse against a threshold, remove the intact pane, and spawn the broken version. Shards only need gravity, ground collision, and a short lifetime.

* **Pre-fractured mesh:** shards made offline, swapped in on break, each given a velocity from the impact point.
* **Runtime fracture:** a Voronoi split around the impact point. More work, but each break is unique and it fits the procedural pipeline.

## Open questions

* Whether the first game is the door demo or something larger.
* Data file format: a small custom block format, TOML, or Lua tables.
* Math library: keep our own or adopt GLM (revisit after stage 3).
* Whether a first asset importer belongs in stage 2 (needs the asset-import analysis).
* Name of the project ("blitz" is a working name).
* Final owner tags ([L]/[E]) for stages 2 to 9; confirm before each stage starts.

*Resolved on December 29, 2026:* graphics API (OpenGL 4.5 core for now), SDL3, Windows first.

## TEMP list (shortcuts that must be replaced)

Nothing here yet. Format: `<where>` - what the shortcut is - what replaces it - which step.
