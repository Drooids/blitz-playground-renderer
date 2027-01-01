// test_math.cpp - checks engine/math against GLM (the "answer key").
//
// Each CHECK prints PASS or FAIL. While you are still writing the math library, many
// tests FAIL: that is expected. The process exits with a non-zero code if anything fails.
#include <cmath>
#include <cstdio>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "math/math.h"

static int g_total = 0;
static int g_failed = 0;

static void check(bool ok, const char* name) {
    ++g_total;
    if (!ok) ++g_failed;
    std::printf("%s  %s\n", ok ? "PASS" : "FAIL", name);
}

static bool close(float a, float b) { return std::fabs(a - b) < 1e-4f; }

static bool vec3_eq(Vec3 a, const glm::vec3& b) {
    return close(a.x, b.x) && close(a.y, b.y) && close(a.z, b.z);
}

// Compare all 16 floats. Both we and GLM store matrices column-major, so this is direct.
static bool mat_eq(const Mat4& a, const glm::mat4& b) {
    const float* r = glm::value_ptr(b);
    for (int i = 0; i < 16; ++i)
        if (!close(a.m[i], r[i])) return false;
    return true;
}

static Mat4 from_glm(const glm::mat4& g) {
    Mat4 m;
    const float* p = glm::value_ptr(g);
    for (int i = 0; i < 16; ++i) m.m[i] = p[i];
    return m;
}

int main() {
    const Vec3 a{1.0f, 2.0f, 3.0f};
    const Vec3 b{-4.0f, 0.5f, 2.0f};
    const glm::vec3 ga(1.0f, 2.0f, 3.0f), gb(-4.0f, 0.5f, 2.0f);

    // ---- Vec3 ----
    check(vec3_eq(vec3_add(a, b), ga + gb), "vec3_add");
    check(vec3_eq(vec3_sub(a, b), ga - gb), "vec3_sub");
    check(vec3_eq(vec3_scale(a, 2.5f), ga * 2.5f), "vec3_scale");
    check(close(vec3_dot(a, b), glm::dot(ga, gb)), "vec3_dot");
    check(vec3_eq(vec3_cross(a, b), glm::cross(ga, gb)), "vec3_cross");
    check(close(vec3_length(a), glm::length(ga)), "vec3_length");
    check(vec3_eq(vec3_normalize(a), glm::normalize(ga)), "vec3_normalize");

    // ---- Mat4 basics ----
    check(mat_eq(mat4_identity(), glm::mat4(1.0f)), "mat4_identity");

    const glm::mat4 gt = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, -2.0f, 3.0f));
    const glm::mat4 gr = glm::rotate(glm::mat4(1.0f), 0.7f, glm::vec3(0.0f, 1.0f, 0.0f));
    check(mat_eq(mat4_mul(from_glm(gt), from_glm(gr)), gt * gr), "mat4_mul (order matters)");

    const glm::vec4 gv = gt * glm::vec4(0.5f, 1.5f, -2.0f, 1.0f);
    const Vec4 v = mat4_mul_vec4(from_glm(gt), Vec4{0.5f, 1.5f, -2.0f, 1.0f});
    check(close(v.x, gv.x) && close(v.y, gv.y) && close(v.z, gv.z) && close(v.w, gv.w),
          "mat4_mul_vec4");

    // ---- Transforms ----
    check(mat_eq(mat4_translate(Vec3{1.0f, -2.0f, 3.0f}), gt), "mat4_translate");
    check(mat_eq(mat4_scale(Vec3{2.0f, 0.5f, 3.0f}),
                 glm::scale(glm::mat4(1.0f), glm::vec3(2.0f, 0.5f, 3.0f))), "mat4_scale");
    check(mat_eq(mat4_rotate_x(0.7f), glm::rotate(glm::mat4(1.0f), 0.7f, glm::vec3(1, 0, 0))),
          "mat4_rotate_x");
    check(mat_eq(mat4_rotate_y(0.7f), glm::rotate(glm::mat4(1.0f), 0.7f, glm::vec3(0, 1, 0))),
          "mat4_rotate_y");
    check(mat_eq(mat4_rotate_z(0.7f), glm::rotate(glm::mat4(1.0f), 0.7f, glm::vec3(0, 0, 1))),
          "mat4_rotate_z");

    // ---- Camera and projections ----
    check(mat_eq(mat4_look_at(Vec3{3.0f, 2.0f, 5.0f}, Vec3{0, 0, 0}, Vec3{0, 1, 0}),
                 glm::lookAt(glm::vec3(3, 2, 5), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0))),
          "mat4_look_at");
    check(mat_eq(mat4_perspective(glm::radians(60.0f), 16.0f / 9.0f, 0.1f, 100.0f),
                 glm::perspective(glm::radians(60.0f), 16.0f / 9.0f, 0.1f, 100.0f)),
          "mat4_perspective");
    check(mat_eq(mat4_ortho(-2.0f, 2.0f, -1.0f, 1.0f, 0.1f, 50.0f),
                 glm::ortho(-2.0f, 2.0f, -1.0f, 1.0f, 0.1f, 50.0f)),
          "mat4_ortho");

    std::printf("\n%d / %d passed\n", g_total - g_failed, g_total);
    return g_failed == 0 ? 0 : 1;
}
