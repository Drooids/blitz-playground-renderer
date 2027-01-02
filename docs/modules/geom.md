# geom: mesh data and generators

Files: `engine/geom/` - Status: **in progress**

## Concept

A mesh is a list of corners (vertices) and a list saying which three make each triangle (indices).
This module builds meshes on the CPU. It does not draw them.

## Technical

### Design
`MeshData` owns two `std::vector`s and is filled when building, not every frame. Front faces are
counter-clockwise. `renderer` copies it to the GPU with `mesh_create_from_data`.

### Known limits
No tangents, materials, transforms or merging yet. `geom_box` is a placeholder until task 1.7.

### Changing this module
The `Vertex` layout is read by `mesh.cpp` and by the `location` numbers in shaders.

### Tests
`test_plane`; `test_box` (label `todo`).
