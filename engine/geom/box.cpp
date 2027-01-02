// box.cpp - see geom.h.
#include "geom/geom.h"

// replace the placeholder with a real box.
// Idea: a box is 6 flat faces. A corner belongs to 3 faces with 3 different normals, so each face
// needs its own 4 vertices. Each face is 2 triangles (6 indices), counter-clockwise from outside.
// See plane.cpp for one face. Done when: test_box passes; then remove its TODO flag in tests/CMakeLists.txt.
namespace {
struct FaceDef {
    Vec3 normal;
    Vec3 corners[4]; // Counter-clockwise when viewed from outside.
    Vec3 color;
};
} // namespace

void geom_box(MeshData* out, Vec3 size) {
    const float x = size.x * 0.5f;
    const float y = size.y * 0.5f;
    const float z = size.z * 0.5f;

    const FaceDef faces[6] = {
        // +Z (front)
        {{0.0f, 0.0f, 1.0f}, {{-x, -y, z}, {x, -y, z}, {x, y, z}, {-x, y, z}}, {0.9f, 0.3f, 0.3f}},
        // -Z (back)
        {{0.0f, 0.0f, -1.0f}, {{x, -y, -z}, {-x, -y, -z}, {-x, y, -z}, {x, y, -z}}, {0.3f, 0.8f, 0.3f}},
        // +X (right)
        {{1.0f, 0.0f, 0.0f}, {{x, -y, z}, {x, -y, -z}, {x, y, -z}, {x, y, z}}, {0.3f, 0.5f, 0.9f}},
        // -X (left)
        {{-1.0f, 0.0f, 0.0f}, {{-x, -y, -z}, {-x, -y, z}, {-x, y, z}, {-x, y, -z}}, {0.9f, 0.8f, 0.2f}},
        // +Y (top)
        {{0.0f, 1.0f, 0.0f}, {{-x, y, z}, {x, y, z}, {x, y, -z}, {-x, y, -z}}, {0.8f, 0.4f, 0.9f}},
        // -Y (bottom)
        {{-0.0f, -1.0f, 0.0f}, {{-x, -y, -z}, {x, -y, -z}, {x, -y, z}, {-x, -y, z}}, {0.2f, 0.8f, 0.8f}},
    };

    const float uvs[4][2] = {
        {0.0f, 0.0f},
        {1.0f, 0.0f},
        {1.0f, 1.0f},
        {0.0f, 1.0f},
    };
    const uint32_t face_indices[6] = {0, 1, 2, 0, 2, 3};

    out->vertices.clear();
    out->indices.clear();
    out->vertices.reserve(24);
    out->indices.reserve(36);

    for (const FaceDef& f : faces) {
        const uint32_t base = static_cast<uint32_t>(out->vertices.size());
        for (int i = 0; i < 4; ++i) {
            out->vertices.push_back({f.corners[i], f.normal, uvs[i][0], uvs[i][1], f.color});
        }
        for (uint32_t idx : face_indices) {
            out->indices.push_back(base + idx);
        }
    }
}