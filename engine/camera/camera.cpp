// camera.cpp - see camera.h.
#include "camera/camera.h"

#include <cmath>

static const float kPi = 3.14159265358979f;
static const float kMaxPitch = 89.0f * kPi / 180.0f;   // stop just short of straight up/down
static const float kMinDistance = 0.1f;
static const float kMinOrthoHeight = 0.1f;

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

// Brings any angle into [-pi, pi] (turning 370 degrees is the same as turning 10).
static float wrap_angle(float a) {
    a = std::fmod(a + kPi, 2.0f * kPi);
    if (a < 0.0f) a += 2.0f * kPi;
    return a - kPi;
}

// The direction from yaw and pitch. With yaw = pitch = 0 this is (0, 0, -1): down the -z axis.
// cos(pitch) shrinks the horizontal part as you look up or down, so the vector always has length 1.
Vec3 camera_forward(const Camera* c) {
    const float cp = std::cos(c->pitch);
    return Vec3{-std::sin(c->yaw) * cp, std::sin(c->pitch), -std::cos(c->yaw) * cp};
}

// Right = forward x up, worked out by hand: it only depends on yaw, so it stays horizontal.
Vec3 camera_right(const Camera* c) {
    return Vec3{std::cos(c->yaw), 0.0f, -std::sin(c->yaw)};
}

Vec3 camera_position(const Camera* c) {
    if (c->mode == CAMERA_FLY) return c->position;
    // ORBIT: we look at the target, so the eye is `distance` BEHIND it along the view direction.
    return vec3_sub(c->target, vec3_scale(camera_forward(c), c->distance));
}

void camera_rotate(Camera* c, float d_yaw, float d_pitch) {
    c->yaw = wrap_angle(c->yaw + d_yaw);
    c->pitch = clampf(c->pitch + d_pitch, -kMaxPitch, kMaxPitch);
}

void camera_zoom(Camera* c, float amount) {
    if (c->orthographic) {
        // Distance makes no difference to size in an orthographic view, so zoom changes the visible area.
        c->ortho_height = std::fmax(c->ortho_height - amount, kMinOrthoHeight);
    } else if (c->mode == CAMERA_ORBIT) {
        c->distance = std::fmax(c->distance - amount, kMinDistance);
    } else {
        c->position = vec3_add(c->position, vec3_scale(camera_forward(c), amount));
    }
}

void camera_fly_move(Camera* c, float right, float up, float forward, float speed, float dt) {
    if (c->mode != CAMERA_FLY) return;
    const float step = speed * dt;   // distance covered this frame
    Vec3 move = vec3_scale(camera_right(c), right * step);
    move = vec3_add(move, vec3_scale(Vec3{0.0f, 1.0f, 0.0f}, up * step));
    move = vec3_add(move, vec3_scale(camera_forward(c), forward * step));
    c->position = vec3_add(c->position, move);
}

void camera_set_mode(Camera* c, CameraMode mode) {
    if (mode == c->mode) return;
    if (mode == CAMERA_FLY) {
        c->position = camera_position(c);   // the eye stays exactly where it is
    } else {
        // Orbit a point straight ahead of the eye, `distance` units away.
        c->target = vec3_add(c->position, vec3_scale(camera_forward(c), c->distance));
    }
    c->mode = mode;
}

void camera_set_2d_view(Camera* c) {
    c->mode = CAMERA_ORBIT;
    c->orthographic = true;
    c->yaw = 0.0f;
    c->pitch = 0.0f;
}

Mat4 camera_view_matrix(const Camera* c) {
    const Vec3 eye = camera_position(c);
    // Look one unit ahead: same direction as looking at the target in ORBIT mode.
    // Pitch is clamped below 90 degrees, so "up" is never parallel to the view direction.
    return mat4_look_at(eye, vec3_add(eye, camera_forward(c)), Vec3{0.0f, 1.0f, 0.0f});
}

Mat4 camera_projection_matrix(const Camera* c, float aspect) {
    if (!(aspect > 0.0f)) aspect = 1.0f;   // also catches NaN
    // Keep 0 < near < far whatever was typed into the fields. Written so that NaN is replaced too.
    const float z_near = c->z_near > 0.001f ? c->z_near : 0.001f;
    const float z_far = c->z_far > z_near + 0.01f ? c->z_far : z_near + 0.01f;
    if (c->orthographic) {
        const float half_h = c->ortho_height * 0.5f;
        const float half_w = half_h * aspect;
        return mat4_ortho(-half_w, half_w, -half_h, half_h, z_near, z_far);
    }
    return mat4_perspective(c->fov_y, aspect, z_near, z_far);
}
