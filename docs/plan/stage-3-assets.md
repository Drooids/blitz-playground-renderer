# Stage 3: materials, textures and import

**Goal:** Generated and imported meshes render through one path.
**Done when:** see the [stage table](README.md).
**Detail level:** outline. Confirm scope and write the task table (as in stage 1) before starting.

## Scope

* `Material` is data (base color, textures, roughness, metallic), not a shader
* Color textures are sRGB, lighting is linear, the scene renders to an offscreen HDR buffer
* `assets`: static glTF 2.0 via cgltf, images via stb_image
* Meshes refer to materials by slot, so a theme can replace them later
* Units: 1 = 1 m, Y up

## Out of scope

* Skinned meshes, animation, asset cooker, compression

## Proposed tasks for Dren

* UVs for the door
* Color space conversion in the output shader

## Open questions

* Which glTF material fields are read first?
