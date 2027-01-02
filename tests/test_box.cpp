#include "blitz_test.h"
#include "mesh_checks.h"

int main() {
    MeshData m;
    geom_box(&m, Vec3{2.0f, 4.0f, 6.0f});
    blitz_check(m.vertices.size() == 24, "a box has 24 vertices");
    blitz_check(m.indices.size() == 36, "a box has 36 indices");
    blitz_check(mesh_is_sound(m), "indices, normals and winding are valid");
    bool on_corners = true, outward = true;
    for (const Vertex& v : m.vertices) {
        const Vec3 p = v.position;
        on_corners = on_corners && std::fabs(p.x) == 1.0f && std::fabs(p.y) == 2.0f && std::fabs(p.z) == 3.0f;
        outward = outward && vec3_dot(p, v.normal) > 0.0f;
    }
    blitz_check(on_corners, "every vertex is a corner of the requested size");
    blitz_check(outward, "normals point out of the box");
    return blitz_finish();
}
