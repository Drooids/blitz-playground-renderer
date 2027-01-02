#include "blitz_test.h"
#include "mesh_checks.h"

int main() {
    MeshData m;
    geom_plane(&m, 4.0f, 2.0f, -1.0f);
    blitz_check(m.vertices.size() == 4 && m.indices.size() == 6, "a plane has 4 vertices and 6 indices");
    blitz_check(mesh_is_sound(m), "indices, normals and winding are valid");
    blitz_check(m.vertices[1].position.x == 2.0f && m.vertices[1].position.y == -1.0f, "size and height are used");
    return blitz_finish();
}
