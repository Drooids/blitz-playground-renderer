// Shared mesh checks.
#pragma once
#include <cmath>

#include "geom/geom.h"

// Indices in range, unit normals, and every triangle wound to face the way its normals point.
inline bool mesh_is_sound(const MeshData& m) {
    if (m.indices.size() % 3 != 0) return false;
    for (const Vertex& v : m.vertices)
        if (std::fabs(vec3_length(v.normal) - 1.0f) > 1e-4f) return false;
    for (size_t i = 0; i < m.indices.size(); i += 3) {
        for (size_t k = 0; k < 3; ++k)
            if (m.indices[i + k] >= m.vertices.size()) return false;
        const Vertex& a = m.vertices[m.indices[i]];
        const Vertex& b = m.vertices[m.indices[i + 1]];
        const Vertex& c = m.vertices[m.indices[i + 2]];
        if (vec3_dot(vec3_cross(vec3_sub(b.position, a.position), vec3_sub(c.position, a.position)), a.normal) <= 0.0f)
            return false;
    }
    return true;
}
