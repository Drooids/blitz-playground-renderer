// geom.h - CPU-side mesh data and shape generators. No OpenGL, so it is testable anywhere.
// Docs: docs/modules/geom.md
#pragma once
#include <cstdint>
#include <vector>

#include "math/math.h"

struct Vertex {
    Vec3 position;
    Vec3 normal;   // unit length, points out of the surface
    float u, v;    // texture coordinates, 0..1 across a face
    Vec3 color;    // linear RGB, 0..1
};

// Every 3 indices make one triangle, counter-clockwise when seen from the front.
struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};

// Both functions REPLACE the contents of `out`. Sizes must be positive.
// A box centred on the origin with `size` as its full width, height and depth.
// 4 vertices per face (so each face has its own normal): 24 vertices, 36 indices.
void geom_box(MeshData* out, Vec3 size);

// A flat rectangle at height `y`, facing +y, centred on the y axis. 4 vertices, 6 indices.
void geom_plane(MeshData* out, float width, float depth, float y);
