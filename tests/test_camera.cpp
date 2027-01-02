// test_camera.cpp - tests for engine/camera. No GPU, no window: the camera is pure maths.
//
// Each check states a fact about what a camera must do: "looking straight ahead means -z",
// "an orbit camera stays the same distance from its target", "switching modes does not make the view jump".
#include <cmath>

#include "blitz_test.h"
#include "camera/camera.h"

static const float kPi = 3.14159265358979f;

static bool vec_is(Vec3 v, float x, float y, float z, float eps = 1e-4f) {
    return std::fabs(v.x - x) <= eps && std::fabs(v.y - y) <= eps && std::fabs(v.z - z) <= eps;
}
static bool finite(Vec3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); }
static bool mat_is(Mat4 a, Mat4 b, float eps = 1e-4f) {
    for (int i = 0; i < 16; ++i)
        if (!(std::fabs(a.m[i] - b.m[i]) <= eps)) return false;
    return true;
}
static bool mat_finite(Mat4 m) {
    for (int i = 0; i < 16; ++i)
        if (!std::isfinite(m.m[i])) return false;
    return true;
}
static Vec3 point(Mat4 m, Vec3 p) {
    Vec4 r = mat4_mul_vec4(m, Vec4{p.x, p.y, p.z, 1.0f});
    return Vec3{r.x, r.y, r.z};
}
static Vec3 ndc(Mat4 projection, Vec3 view_point) {
    Vec4 r = mat4_mul_vec4(projection, Vec4{view_point.x, view_point.y, view_point.z, 1.0f});
    return Vec3{r.x / r.w, r.y / r.w, r.z / r.w};
}

int main() {
    // ---- directions --------------------------------------------------------------------------------------
    {
        Camera c;
        blitz_check(vec_is(camera_forward(&c), 0, 0, -1), "default camera looks down -z");
        blitz_check(vec_is(camera_right(&c), 1, 0, 0), "default camera's right is +x");

        c.yaw = kPi / 2;
        blitz_check(vec_is(camera_forward(&c), -1, 0, 0), "yaw +90deg turns the camera LEFT (to -x)");
        blitz_check(vec_is(camera_right(&c), 0, 0, -1), "...and its right becomes -z");

        c.yaw = 0.0f;
        c.pitch = kPi / 4;
        blitz_check(camera_forward(&c).y > 0.5f, "pitch +45deg looks UP");
    }
    {
        // For many angles: forward has length 1, right is horizontal and perpendicular to forward.
        bool unit = true, horizontal = true, perpendicular = true;
        for (float yaw = -3.0f; yaw <= 3.0f; yaw += 0.7f) {
            for (float pitch = -1.5f; pitch <= 1.5f; pitch += 0.5f) {
                Camera c;
                c.yaw = yaw;
                c.pitch = pitch;
                Vec3 f = camera_forward(&c), r = camera_right(&c);
                if (std::fabs(vec3_length(f) - 1.0f) > 1e-4f) unit = false;
                if (std::fabs(r.y) > 1e-6f) horizontal = false;
                if (std::fabs(vec3_dot(f, r)) > 1e-4f) perpendicular = false;
            }
        }
        blitz_check(unit, "forward always has length 1");
        blitz_check(horizontal, "right is always horizontal");
        blitz_check(perpendicular, "right is always perpendicular to forward");
    }

    // ---- orbit camera ---------------------------------------------------------------------------------------
    {
        Camera c;
        c.target = Vec3{1, 2, 3};
        c.distance = 5.0f;
        blitz_check(vec_is(camera_position(&c), 1, 2, 8), "orbit: default eye is `distance` in front of the target (+z)");
        blitz_check(vec_is(point(camera_view_matrix(&c), c.target), 0, 0, -5),
                    "orbit: the view matrix puts the target straight ahead at `distance`");

        camera_rotate(&c, 1.1f, 0.4f);
        Vec3 eye = camera_position(&c);
        blitz_near(vec3_length(vec3_sub(eye, c.target)), 5.0f, "orbit: rotating keeps the distance to the target", 1e-3f);
        blitz_check(vec_is(point(camera_view_matrix(&c), c.target), 0, 0, -5, 1e-3f),
                    "orbit: after rotating, the target is still straight ahead");
        blitz_check(!vec_is(eye, 1, 2, 8), "orbit: rotating really moves the eye");
    }
    {
        Camera c;
        camera_rotate(&c, 0.0f, 100.0f);   // try to flip over the top
        blitz_check(c.pitch < kPi / 2 && c.pitch > 1.5f, "pitch stops just short of straight up");
        blitz_check(mat_finite(camera_view_matrix(&c)), "view matrix is finite even at the pitch limit");
        camera_rotate(&c, 0.0f, -1000.0f);
        blitz_check(c.pitch > -kPi / 2 && c.pitch < -1.5f, "pitch stops just short of straight down");
    }
    {
        Camera a, b;
        camera_rotate(&a, 7.0f, 0.0f);
        camera_rotate(&b, 7.0f - 2.0f * kPi, 0.0f);
        blitz_check(a.yaw >= -kPi && a.yaw <= kPi, "yaw stays within [-pi, pi]");
        blitz_check(vec_is(camera_forward(&a), camera_forward(&b).x, camera_forward(&b).y, camera_forward(&b).z),
                    "turning a full circle more makes no difference");
    }
    {
        Camera c;
        camera_zoom(&c, 1.0f);
        blitz_near(c.distance, 4.0f, "orbit zoom in reduces the distance");
        camera_zoom(&c, 1000.0f);
        blitz_check(c.distance >= 0.1f && c.distance < 0.11f, "orbit zoom never reaches or passes the target");
        camera_zoom(&c, -3.0f);
        blitz_check(c.distance > 3.0f, "negative zoom moves away");
    }

    // ---- fly camera ---------------------------------------------------------------------------------------------
    {
        Camera c;
        c.mode = CAMERA_FLY;
        c.position = Vec3{0, 0, 0};
        camera_fly_move(&c, 0, 0, 1, 2.0f, 0.5f);   // forward at 2 units/s for half a second = 1 unit
        blitz_check(vec_is(c.position, 0, 0, -1), "fly: forward moves along the view direction");
        camera_fly_move(&c, 1, 0, 0, 4.0f, 0.25f);  // right, 1 unit
        blitz_check(vec_is(c.position, 1, 0, -1), "fly: strafing moves along 'right'");
        camera_fly_move(&c, 0, 1, 0, 2.0f, 1.0f);   // up, 2 units
        blitz_check(vec_is(c.position, 1, 2, -1), "fly: 'up' moves along the WORLD up axis");

        camera_fly_move(&c, 0, 0, -1, 2.0f, 0.5f);  // backwards 1 unit
        blitz_check(vec_is(c.position, 1, 2, 0), "fly: negative input moves backwards");

        Camera d;
        d.mode = CAMERA_FLY;
        d.position = Vec3{0, 0, 0};
        d.pitch = kPi / 4;                           // looking up 45 degrees
        camera_fly_move(&d, 0, 0, 1, 1.0f, 1.0f);
        blitz_check(d.position.y > 0.5f, "fly: moving forward while looking up also goes up");

        Camera e;
        e.mode = CAMERA_FLY;
        e.position = Vec3{0, 0, 0};
        camera_fly_move(&e, 0, 0, 1, 1.0f, 2.0f);
        Camera f = e;
        f.position = Vec3{0, 0, 0};
        camera_fly_move(&f, 0, 0, 1, 1.0f, 1.0f);
        blitz_near(vec3_length(e.position), 2.0f * vec3_length(f.position), "fly: distance moved is proportional to time");

        Camera orbit;
        Camera before = orbit;
        camera_fly_move(&orbit, 1, 1, 1, 10.0f, 1.0f);
        blitz_check(vec_is(camera_position(&orbit), camera_position(&before).x, camera_position(&before).y,
                           camera_position(&before).z),
                    "fly_move does nothing in orbit mode");
    }
    {
        Camera c;
        c.mode = CAMERA_FLY;
        c.position = Vec3{3, 1, 2};
        camera_zoom(&c, 2.0f);
        blitz_check(vec_is(c.position, 3, 1, 0), "fly: zoom moves the eye forward");
        c.mode = CAMERA_FLY;
        blitz_check(vec_is(point(camera_view_matrix(&c), c.position), 0, 0, 0), "fly: the view matrix puts the eye at the origin");
    }

    // ---- mode switching keeps the view -------------------------------------------------------------------------
    {
        Camera c;
        c.target = Vec3{1, 2, 3};
        camera_rotate(&c, 0.6f, -0.3f);
        Mat4 before = camera_view_matrix(&c);
        camera_set_mode(&c, CAMERA_FLY);
        blitz_check(mat_is(before, camera_view_matrix(&c)), "orbit -> fly: the view does not jump");
        camera_fly_move(&c, 1, 0, 2, 1.0f, 1.0f);
        Mat4 moved = camera_view_matrix(&c);
        camera_set_mode(&c, CAMERA_ORBIT);
        blitz_check(mat_is(moved, camera_view_matrix(&c)), "fly -> orbit: the view does not jump");
        camera_set_mode(&c, CAMERA_ORBIT);
        blitz_check(mat_is(moved, camera_view_matrix(&c)), "setting the current mode again changes nothing");
    }

    // ---- projections ----------------------------------------------------------------------------------------------
    {
        Camera c;
        c.fov_y = kPi / 3;
        c.z_near = 0.5f;
        c.z_far = 50.0f;
        blitz_check(mat_is(camera_projection_matrix(&c, 16.0f / 9.0f), mat4_perspective(kPi / 3, 16.0f / 9.0f, 0.5f, 50.0f)),
                    "perspective camera uses the fov, near and far");
        blitz_check(mat_finite(camera_projection_matrix(&c, 0.0f)) && mat_finite(camera_projection_matrix(&c, -2.0f)) &&
                        mat_finite(camera_projection_matrix(&c, std::nanf(""))),
                    "a zero, negative or NaN aspect (minimised window) gives a finite matrix");
    }
    {
        Camera c;
        c.orthographic = true;
        c.ortho_height = 6.0f;
        c.z_near = 0.1f;
        c.z_far = 100.0f;
        Mat4 p = camera_projection_matrix(&c, 2.0f);   // 6 units tall, 12 wide
        blitz_near(ndc(p, Vec3{0, 3, -10}).y, 1.0f, "ortho: half the height above the centre is the top edge");
        blitz_near(ndc(p, Vec3{6, 0, -10}).x, 1.0f, "ortho: half the width (height x aspect) is the right edge");
        blitz_near(ndc(p, Vec3{2, 1, -5}).x, ndc(p, Vec3{2, 1, -50}).x, "ortho: size does not change with distance");

        Camera z;
        z.orthographic = true;
        z.ortho_height = 4.0f;
        camera_zoom(&z, 1.0f);
        blitz_near(z.ortho_height, 3.0f, "ortho zoom in shrinks the visible height");
        camera_zoom(&z, 1000.0f);
        blitz_check(z.ortho_height >= 0.1f && z.ortho_height < 0.11f, "ortho zoom never reaches zero");
        blitz_near(z.distance, 5.0f, "ortho zoom leaves the orbit distance alone");
    }

    // ---- the 2D playground view -------------------------------------------------------------------------------------
    {
        Camera c;
        camera_rotate(&c, 1.0f, 0.5f);
        c.mode = CAMERA_FLY;
        camera_set_2d_view(&c);
        blitz_check(c.orthographic && c.mode == CAMERA_ORBIT && c.yaw == 0.0f && c.pitch == 0.0f,
                    "2D view: orthographic, orbit mode, looking straight down -z");
        c.ortho_height = 4.0f;
        Mat4 vp = mat4_mul(camera_projection_matrix(&c, 2.0f), camera_view_matrix(&c));
        Vec4 r = mat4_mul_vec4(vp, Vec4{1.0f, 2.0f, 0.0f, 1.0f});   // a point at z = 0, 1 right and 2 up
        blitz_near(r.x / r.w, 1.0f / 4.0f, "2D view: x on screen is world x / (half-width)");   // half-width = 2 * 2 = 4
        blitz_near(r.y / r.w, 1.0f, "2D view: y on screen is world y / (half-height)");         // half-height = 2
        Vec3 inside = ndc(vp, Vec3{0, 0, 0});
        blitz_check(inside.z > -1.0f && inside.z < 1.0f, "2D view: objects at z = 0 are inside the depth range");
    }

    // ---- everything stays finite under rough treatment ----------------------------------------------------------------
    {
        Camera c;
        bool ok = true;
        for (int i = 0; i < 1000; ++i) {
            camera_rotate(&c, 0.37f * i, (i % 2 ? 1.0f : -1.0f) * 0.9f);
            camera_zoom(&c, (i % 3 - 1) * 2.5f);
            if (!mat_finite(camera_view_matrix(&c)) || !finite(camera_position(&c))) ok = false;
        }
        blitz_check(ok, "1000 random-ish rotations and zooms never produce NaN");
    }

    {
        Camera c;
        c.z_near = 5.0f;
        c.z_far = 5.0f;
        blitz_check(mat_finite(camera_projection_matrix(&c, 1.0f)), "near == far still gives a finite matrix");
        c.z_near = 0.0f;
        c.z_far = -1.0f;
        c.orthographic = true;
        blitz_check(mat_finite(camera_projection_matrix(&c, 1.0f)), "bad near and far are corrected in ortho too");
    }
    return blitz_finish();
}
