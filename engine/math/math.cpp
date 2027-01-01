// math.cpp - our own Vec3 / Vec4 / Mat4 maths. The conventions (column-major, right-handed, M * v)
// are listed at the top of math.h. Checked by tests/test_math.cpp (against GLM) and
// tests/test_math_properties.cpp (against known facts). Docs: docs/modules/math.md
#include "math/math.h"
#include <cmath>

// ---- Vec3 ---------------------------------------------------------------------
Vec3 vec3_add(Vec3 a, Vec3 b) { return Vec3{a.x + b.x, a.y + b.y, a.z + b.z}; }
Vec3 vec3_sub(Vec3 a, Vec3 b) { return Vec3{a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 vec3_scale(Vec3 v, float s) { return Vec3{v.x * s, v.y * s, v.z * s}; }
float vec3_dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
Vec3 vec3_cross(Vec3 a, Vec3 b) { return Vec3{a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
float vec3_length(Vec3 v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
// The zero vector has no direction, so it stays the zero vector instead of becoming NaN (D-0006).
Vec3 vec3_normalize(Vec3 a) {
    float l = vec3_length(a);

    if (l == 0.0f) {
        return Vec3{0, 0, 0};
    }

    return Vec3{a.x / l, a.y / l, a.z / l};
}

// ---- Mat4 ---------------------------------------------------------------------
Mat4 mat4_identity() { 
    return Mat4{ 
        1, 0, 0, 0, 
        0, 1, 0, 0,
        0, 0, 1, 0, 
        0, 0, 0, 1
    }; 
}
// The product a * b (b is applied FIRST, then a).
// A matrix is one flat array, stored column by column, so element (row r, column c) of m is m[c * 4 + r].
// result(r, c) = (row r of a) dot (column c of b) = sum over k of a(r, k) * b(k, c)
//              = a.m[k * 4 + r] * b.m[c * 4 + k]
Mat4 mat4_mul(Mat4 a, Mat4 b) {
    Mat4 result{};

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            result.m[c * 4 + r] = 
                a.m[0 * 4 + r] * b.m[c * 4 + 0] +
                a.m[1 * 4 + r] * b.m[c * 4 + 1] +
                a.m[2 * 4 + r] * b.m[c * 4 + 2] + 
                a.m[3 * 4 + r] * b.m[c * 4 + 3];
        }
    }

    return result;
}
Vec4 mat4_mul_vec4(Mat4 m, Vec4 v) {
    float v1 = m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12] * v.w;
    float v2 = m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13] * v.w;
    float v3 = m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14] * v.w;
    float v4 = m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15] * v.w;

    return Vec4{v1, v2, v3, v4};
}
// The offset lives in the LAST COLUMN (elements 12, 13, 14). The 1 in element 15 is the w part:
// points have w = 1 so they get moved; directions have w = 0 so they do not.
Mat4 mat4_translate(Vec3 t) {
    return Mat4{
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        t.x, t.y, t.z, 1
    };
}
Mat4 mat4_scale(Vec3 s) {
    return Mat4{
        s.x, 0, 0, 0,
        0, s.y, 0, 0,
        0, 0, s.z, 0,
        0, 0, 0, 1
    };
}
// Rotations about x, y and z: counter-clockwise when you look down the axis towards the origin (right-handed).
// The numbers are written COLUMN BY COLUMN, because that is the memory order: each line below is one COLUMN.
// That is why, on the page, the grid looks transposed compared with the textbook layout.
// It is the same matrix, just written in memory order.
Mat4 mat4_rotate_x(float radians) { 
    float c = std::cos(radians);
    float s = std::sin(radians);
    return Mat4{
        1, 0, 0, 0,
        0, c, s, 0,
        0, -s, c, 0,
        0, 0, 0, 1
    }; 
}
Mat4 mat4_rotate_y(float radians) {
    float c = std::cos(radians);
    float s = std::sin(radians);
    return Mat4{
        c, 0, -s, 0,
        0, 1, 0, 0,
        s, 0, c, 0,
        0, 0, 0, 1
    };
}
Mat4 mat4_rotate_z(float radians) { 
    float c = std::cos(radians);
    float s = std::sin(radians);
    return Mat4{
        c, s, 0, 0,
        -s, c, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };
}
// The camera's own axes as seen from the world: z points BACK from the target to the eye (the camera
// looks down -z), x points right, y points up.
// The view matrix moves the whole WORLD the opposite way, so the eye ends up at the origin and these
// axes line up with x, y, z: the rotation part holds the axes as ROWS (the transpose of a basis is its
// inverse), and the last column is -dot(axis, eye), which slides the eye to the origin.
// Precondition: `up` must not be parallel to the view direction (the cross product would be zero).
Mat4 mat4_look_at(Vec3 eye, Vec3 target, Vec3 up) {
    Vec3 z = vec3_normalize(vec3_sub(eye, target));
    Vec3 x = vec3_normalize(vec3_cross(up, z));
    Vec3 y = vec3_cross(z, x);

    return Mat4{
        x.x, y.x, z.x, 0,
        x.y, y.y, z.y, 0,
        x.z, y.z, z.z, 0,
        -vec3_dot(x, eye), -vec3_dot(y, eye), -vec3_dot(z, eye), 1
    };
}
// Squeezes the view frustum (a pyramid with its tip cut off) into the [-1, 1] cube.
//  * x_scale and y_scale divide by tan(fov / 2), so what is inside the field of view lands in [-1, 1]
//    (x also divides by the aspect ratio).
//  * z_scale and z_offset map depth so that z = -z_near gives -1 and z = -z_far gives +1.
//  * The -1 in the last row copies -z into w. The GPU divides everything by w afterwards, and that
//    division is what makes far things look smaller.
Mat4 mat4_perspective(float fov_y, float aspect, float z_near, float z_far) {
    const float tan_half_fov = std::tan(fov_y * 0.5f);
    const float inv_range = 1.0f / (z_near - z_far);

    const float x_scale = 1.0f / (aspect * tan_half_fov);
    const float y_scale = 1.0f / tan_half_fov;
    const float z_scale = (z_far + z_near) * inv_range;
    const float z_offset = (2.0f * z_far * z_near) * inv_range;

    return Mat4{x_scale, 0.0f, 0.0f,    0.0f,  0.0f, y_scale, 0.0f,     0.0f,
                0.0f,    0.0f, z_scale, -1.0f, 0.0f, 0.0f,    z_offset, 0.0f};
}
// Scales (sx, sy, sz) and moves (tx, ty, tz) the box [left,right] x [bottom,top] x [-z_near,-z_far] into the
// [-1, 1] cube. w stays 1, so there is no perspective: size does not change with distance.
// sz is negative because we look down -z, so "farther" means a more negative z.
Mat4 mat4_ortho(float left, float right, float bottom, float top, float z_near, float z_far) {
    const float inv_rl = 1.0f / (right - left);
    const float inv_tb = 1.0f / (top - bottom);
    const float inv_fn = 1.0f / (z_far - z_near);

    const float sx = 2.0f * inv_rl;
    const float sy = 2.0f * inv_tb;
    const float sz = -2.0f * inv_fn;

    const float tx = -(right + left) * inv_rl;
    const float ty = -(top + bottom) * inv_tb;
    const float tz = -(z_far + z_near) * inv_fn;

    return Mat4{sx, 0.0f, 0.0f, 0.0f, 0.0f, sy, 0.0f, 0.0f, 0.0f, 0.0f, sz, 0.0f, tx, ty, tz, 1.0f};
}
