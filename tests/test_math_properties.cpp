// test_math_properties.cpp - checks engine/math against KNOWN FACTS, not against GLM.
//
// test_math.cpp asks "do we match GLM?". This file asks "is the maths actually true?":
// a rotation keeps lengths, the near plane lands at depth -1, the camera moves to the origin...
// If both files pass, a bug would have to fool both a reference library and basic geometry.
// Each fact is something you can also verify on paper. See docs/modules/math.md.
#include <cmath>

#include "blitz_test.h"
#include "math/math.h"

static const float kPi = 3.14159265358979f;

// Apply a matrix to a POINT (w = 1: translation applies) or a DIRECTION (w = 0: it does not).
static Vec3 point(Mat4 m, Vec3 p) {
    Vec4 r = mat4_mul_vec4(m, Vec4{p.x, p.y, p.z, 1.0f});
    return Vec3{r.x, r.y, r.z};
}
static Vec3 direction(Mat4 m, Vec3 d) {
    Vec4 r = mat4_mul_vec4(m, Vec4{d.x, d.y, d.z, 0.0f});
    return Vec3{r.x, r.y, r.z};
}
// Projection then the "divide by w" the GPU does automatically: gives normalised device coordinates.
static Vec3 ndc(Mat4 projection, Vec3 view_point) {
    Vec4 r = mat4_mul_vec4(projection, Vec4{view_point.x, view_point.y, view_point.z, 1.0f});
    return Vec3{r.x / r.w, r.y / r.w, r.z / r.w};
}

static bool vec_is(Vec3 v, float x, float y, float z, float eps = 1e-4f) {
    return std::fabs(v.x - x) <= eps && std::fabs(v.y - y) <= eps && std::fabs(v.z - z) <= eps;
}
static bool mat_is(Mat4 a, Mat4 b, float eps = 1e-4f) {
    for (int i = 0; i < 16; ++i)
        if (std::fabs(a.m[i] - b.m[i]) > eps) return false;
    return true;
}

int main() {
    const Vec3 a{1.0f, 2.0f, 3.0f};
    const Vec3 b{-4.0f, 0.5f, 2.0f};

    // ---- Vec3 ----------------------------------------------------------------------
    {
        Vec3 n = vec3_normalize(Vec3{3.0f, 4.0f, 12.0f});   // length is 13
        blitz_near(vec3_length(n), 1.0f, "normalize gives length 1");
        blitz_check(vec_is(n, 3.0f / 13, 4.0f / 13, 12.0f / 13), "normalize keeps the direction");

        // Decision D-0006: normalising the zero vector returns the zero vector (not NaN).
        Vec3 z = vec3_normalize(Vec3{0.0f, 0.0f, 0.0f});
        blitz_check(std::isfinite(z.x) && std::isfinite(z.y) && std::isfinite(z.z) &&
                        vec_is(z, 0, 0, 0),
                    "normalize(zero vector) returns the zero vector, not NaN (D-0006)");
    }
    {
        Vec3 c = vec3_cross(a, b);
        blitz_near(vec3_dot(c, a), 0.0f, "cross(a,b) is perpendicular to a", 1e-3f);
        blitz_near(vec3_dot(c, b), 0.0f, "cross(a,b) is perpendicular to b", 1e-3f);
        blitz_check(vec_is(vec3_cross(a, a), 0, 0, 0), "cross(a,a) is zero");
        Vec3 d = vec3_cross(b, a);
        blitz_check(vec_is(c, -d.x, -d.y, -d.z), "cross(a,b) = -cross(b,a)");
        blitz_check(vec_is(vec3_cross(Vec3{1, 0, 0}, Vec3{0, 1, 0}), 0, 0, 1),
                    "x cross y = z (right-handed)");
    }
    blitz_near(vec3_dot(a, b), vec3_dot(b, a), "dot is symmetric");
    blitz_near(vec3_dot(a, a), vec3_length(a) * vec3_length(a), "dot(a,a) = length squared", 1e-3f);
    blitz_check(vec_is(vec3_sub(vec3_add(a, b), b), a.x, a.y, a.z), "sub undoes add");

    // ---- Mat4 basics ------------------------------------------------------------------
    const Mat4 t = mat4_translate(Vec3{1.0f, -2.0f, 3.0f});
    const Mat4 r = mat4_rotate_y(0.7f);
    const Mat4 s = mat4_scale(Vec3{2.0f, 0.5f, 3.0f});
    blitz_check(mat_is(mat4_mul(mat4_identity(), r), r) && mat_is(mat4_mul(r, mat4_identity()), r),
                "identity changes nothing (either side)");
    blitz_check(mat_is(mat4_mul(mat4_mul(t, r), s), mat4_mul(t, mat4_mul(r, s))),
                "matrix multiplication is associative");
    blitz_check(vec_is(point(mat4_identity(), a), a.x, a.y, a.z), "identity leaves a point alone");
    blitz_check(vec_is(point(t, Vec3{0, 0, 0}), 1, -2, 3), "translate moves a point");
    blitz_check(vec_is(direction(t, a), a.x, a.y, a.z), "translate does NOT move a direction (w = 0)");
    blitz_check(vec_is(point(s, Vec3{1, 1, 1}), 2, 0.5f, 3), "scale stretches each axis");

    // ---- Rotations (right-handed: counter-clockwise when looking down the axis) -------------
    blitz_check(vec_is(direction(mat4_rotate_z(kPi / 2), Vec3{1, 0, 0}), 0, 1, 0), "rotate_z 90deg: x -> y");
    blitz_check(vec_is(direction(mat4_rotate_x(kPi / 2), Vec3{0, 1, 0}), 0, 0, 1), "rotate_x 90deg: y -> z");
    blitz_check(vec_is(direction(mat4_rotate_y(kPi / 2), Vec3{0, 0, 1}), 1, 0, 0), "rotate_y 90deg: z -> x");
    blitz_near(vec3_length(direction(mat4_rotate_x(0.9f), a)), vec3_length(a),
               "rotation keeps lengths", 1e-4f);
    blitz_check(mat_is(mat4_mul(mat4_rotate_z(0.8f), mat4_rotate_z(-0.8f)), mat4_identity()),
                "rotating by +angle then -angle gives identity");

    // Order matters: mat4_mul(A, B) applies B FIRST. Rotate (1,0,0) up to (0,1,0), THEN move by 10 in x.
    blitz_check(vec_is(point(mat4_mul(mat4_translate(Vec3{10, 0, 0}), mat4_rotate_z(kPi / 2)), Vec3{1, 0, 0}), 10, 1, 0),
                "mat4_mul(T, R) rotates first, then translates");
    blitz_check(vec_is(point(mat4_mul(mat4_rotate_z(kPi / 2), mat4_translate(Vec3{10, 0, 0})), Vec3{1, 0, 0}), 0, 11, 0),
                "mat4_mul(R, T) translates first, then rotates");

    // ---- look_at (the camera) ---------------------------------------------------------------
    {
        Vec3 eye{3, 2, 5}, target{0, 0, 0};
        Mat4 v = mat4_look_at(eye, target, Vec3{0, 1, 0});
        blitz_check(vec_is(point(v, eye), 0, 0, 0), "look_at: the eye moves to the origin");
        blitz_check(vec_is(point(v, target), 0, 0, -vec3_length(eye)),
                    "look_at: the target is straight ahead (-z) at the right distance");
        blitz_check(direction(v, Vec3{0, 1, 0}).y > 0.0f, "look_at: world 'up' is still up on screen");
    }
    {
        Vec3 eye{-4, 1, 2}, target{1, 1, -3};   // a different eye, target and up vector
        Mat4 v = mat4_look_at(eye, target, Vec3{0, 0, 1});
        blitz_check(vec_is(point(v, eye), 0, 0, 0), "look_at (2nd setup): eye -> origin");
        blitz_check(vec_is(point(v, target), 0, 0, -vec3_length(vec3_sub(target, eye)), 1e-3f),
                    "look_at (2nd setup): target ahead at the right distance");
    }

    // ---- Perspective: far things shrink, near/far planes map to -1 / +1 ---------------------
    {
        const float fov = kPi / 3, aspect = 16.0f / 9.0f, n = 0.1f, f = 100.0f;
        Mat4 p = mat4_perspective(fov, aspect, n, f);
        blitz_near(ndc(p, Vec3{0, 0, -n}).z, -1.0f, "perspective: near plane -> depth -1", 1e-3f);
        blitz_near(ndc(p, Vec3{0, 0, -f}).z, 1.0f, "perspective: far plane -> depth +1", 1e-3f);
        blitz_near(ndc(p, Vec3{0, n * std::tan(fov / 2), -n}).y, 1.0f, "perspective: top edge of the view -> y = +1", 1e-3f);
        blitz_near(ndc(p, Vec3{n * std::tan(fov / 2) * aspect, 0, -n}).x, 1.0f, "perspective: right edge (with aspect) -> x = +1", 1e-3f);
        blitz_check(ndc(p, Vec3{0, 0, -10}).z < ndc(p, Vec3{0, 0, -50}).z, "perspective: depth grows with distance");
        Vec4 clip = mat4_mul_vec4(p, Vec4{0, 0, -f, 1});
        blitz_near(clip.w, f, "perspective: clip w equals the distance (this is what the divide uses)", 1e-2f);
        Vec3 near_obj = ndc(p, Vec3{1, 0, -2}), far_obj = ndc(p, Vec3{1, 0, -20});
        blitz_check(near_obj.x > far_obj.x, "perspective: the same object looks smaller when farther away");
    }

    // ---- Orthographic: a box maps to the [-1,1] cube, no shrinking with distance ---------------
    {
        Mat4 o = mat4_ortho(1.0f, 5.0f, -3.0f, 7.0f, 0.5f, 20.0f);   // an off-centre box
        blitz_check(vec_is(point(o, Vec3{1, -3, -0.5f}), -1, -1, -1), "ortho: near-bottom-left corner -> (-1,-1,-1)");
        blitz_check(vec_is(point(o, Vec3{5, 7, -20}), 1, 1, 1), "ortho: far-top-right corner -> (1,1,1)");
        blitz_check(vec_is(point(o, Vec3{3, 2, -10.25f}), 0, 0, 0), "ortho: the box centre -> the origin");
        Vec4 clip = mat4_mul_vec4(o, Vec4{2, 1, -7, 1});
        blitz_near(clip.w, 1.0f, "ortho: w stays 1 (no perspective divide)");
        blitz_near(ndc(o, Vec3{2, 1, -3}).x, ndc(o, Vec3{2, 1, -15}).x, "ortho: size does not change with distance");
    }

    return blitz_finish();
}
