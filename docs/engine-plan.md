# Engine plan

Direction and lasting decisions. Stages and status are in [plan/](plan/README.md).

## Direction

Rendering first: assets that look different per theme, starting simple (vertex lit) and growing toward PBR.
Gameplay comes after. The long-term target is Silent Hill-like games. Blender and asset import stay part of the workflow.

## Decisions

* C++17 in C style. STL stays out of hot paths.
* OpenGL 4.5 core, SDL3, glad, Dear ImGui, stb_image; cgltf from stage 3. Windows first, Linux later, macOS not planned.
* Own math, checked against GLM. Revisit after stage 5.
* Generators are libraries hosted by one `workbench` app ([D-0013](decisions/0013-generators-as-libraries.md)).
* Materials are data, themes sit on top ([D-0012](decisions/0012-materials-are-data-themes.md)).
* Work split ([D-0011](decisions/0011-work-split.md)).

## Gameplay design (for stage 7 and later)

* Entities are handles into flat arrays; components are plain structs.
* Behaviors (Openable, Lockable, Breakable) talk through events, never to each other directly.
* Levels and prefabs are data files that describe and do not compute. A registry maps component names to code.
* No scripting at first. Lua only if missed. No visual scripting for gameplay.
* Physics starts with overlaps, raycasts, static mesh collision, hit and hurt boxes, simple trajectories. No rigid body solver.
* Projectiles use swept tests. Glass breaking is an event that swaps in shards.

## Parked

FBX and OBJ import, asset cooker, texture compression, culling and instancing, text rendering, profiler, CI,
golden-image tests, Linux and SteamOS, Vulkan or D3D12, license tracking, a node graph for generators.

## Open questions

* What is the first game: the door demo or something larger?
* Data file format for themes and levels.
* Project name ("blitz" is a working name).

## TEMP list

Nothing yet. Format: `<where>`: the shortcut, what replaces it, which task.
