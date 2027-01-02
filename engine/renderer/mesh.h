// mesh.h - vertex data living on the GPU, and a way to draw it.
//
// A MESH is a list of vertices (here: only positions, 3 floats each) copied into GPU memory.
// Two OpenGL objects are involved:
//   * VBO (vertex buffer object): the raw bytes in GPU memory. Just numbers, no meaning.
//   * VAO (vertex array object):  the "reading instructions": which buffer to read, how many
//                                 floats make one attribute, how far apart the vertices are.
// Core-profile OpenGL refuses to draw without a VAO.
//
// Docs: docs/modules/renderer.md
#pragma once
#include "geom/geom.h"

struct Mesh {
    unsigned int vao = 0;     // reading instructions
    unsigned int vbo = 0;     // the data itself
    int vertex_count = 0;
    unsigned int ebo = 0;     // index buffer; 0 = not indexed
    int index_count = 0;
};

// Copies `vertex_count` vertices to the GPU. `positions` holds 3 floats per vertex: x, y, z.
// Returns false (and logs) if `positions` is null or `vertex_count` is not positive.
// OpenGL failures are not detected here; debug builds report them through the debug callback.
bool mesh_create(Mesh* m, const float* positions, int vertex_count);

// Copies indexed mesh data to the GPU. Attributes: 0 position, 1 normal, 2 uv, 3 color.
// Returns false (and logs) if the data is empty. Destroy an existing mesh before reusing it.
bool mesh_create_from_data(Mesh* m, const MeshData* data);

// Draws the mesh as triangles with whatever shader program is currently in use.
void mesh_draw(const Mesh* m);

// Frees the GPU memory. Call BEFORE window_destroy (the OpenGL context must still exist).
void mesh_destroy(Mesh* m);
