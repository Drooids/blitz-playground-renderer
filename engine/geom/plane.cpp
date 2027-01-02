// plane.cpp - see geom.h. Also a worked example of filling MeshData.
#include "geom/geom.h"

void geom_plane(MeshData* out, float width, float depth, float y) {
    const float x = width * 0.5f, z = depth * 0.5f;
    const Vec3 up = {0.0f, 1.0f, 0.0f};
    const Vec3 grey = {0.35f, 0.37f, 0.40f};
    out->vertices = {
        {{-x, y, z}, up, 0.0f, 0.0f, grey},
        {{x, y, z}, up, 1.0f, 0.0f, grey},
        {{x, y, -z}, up, 1.0f, 1.0f, grey},
        {{-x, y, -z}, up, 0.0f, 1.0f, grey},
    };
    out->indices = {0, 1, 2, 0, 2, 3};
}
