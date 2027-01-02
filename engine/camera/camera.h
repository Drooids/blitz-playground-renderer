// camera.h - a 3D camera: where it is, where it looks, and the two matrices the GPU needs.
//
// The camera turns its position and direction into:
//   * the VIEW matrix       (moves the world so the camera sits at the origin, looking down -z), and
//   * the PROJECTION matrix (perspective, or orthographic for 2D-style views).
// It does NOT read the keyboard or mouse. The app reads input and calls the functions below.
// That keeps this module free of SDL and OpenGL, so it is fully unit-tested (tests/test_camera.cpp).
//
// Two ways to move (Camera::mode):
//   CAMERA_ORBIT  the camera circles a TARGET point at a fixed distance (like turning a model in your hand).
//   CAMERA_FLY    the camera is a free-floating eye: turn on the spot, and move forward/sideways/up.
//
// Angles (radians), right-handed coordinates, same as the math module:
//   yaw    turn around the world up axis (+y). 0 = looking down -z. Positive = turn LEFT.
//   pitch  look up or down. 0 = level. Positive = look UP. Limited to +-89 degrees so the view never flips.
//
// Layer: depends on `math` only. Docs: docs/modules/camera.md
#pragma once
#include "math/math.h"

enum CameraMode { CAMERA_ORBIT, CAMERA_FLY };

// A plain struct: every field is visible and can be set directly (the GUI does). The defaults give an
// orbit camera 5 units in front of the origin, looking at it, with a 60 degree perspective view.
struct Camera {
    CameraMode mode = CAMERA_ORBIT;

    float yaw = 0.0f;                 // radians, kept in [-pi, pi]
    float pitch = 0.0f;               // radians, kept in [-89 deg, +89 deg]

    Vec3 target = {0.0f, 0.0f, 0.0f}; // ORBIT: the point we circle and look at
    float distance = 5.0f;            // ORBIT: how far the eye is from the target (> 0)
    Vec3 position = {0.0f, 0.0f, 5.0f}; // FLY: where the eye is

    bool orthographic = false;        // false = perspective, true = orthographic
    float fov_y = 1.0471976f;         // perspective: vertical field of view, radians (60 degrees)
    float ortho_height = 4.0f;        // orthographic: how many world units fit vertically on screen
    float z_near = 0.1f;              // nearest and farthest distances that are drawn (z_near < z_far)
    float z_far = 100.0f;
};

// ---- Where is the camera looking? (unit-length vectors, valid in both modes) ----------------------------
Vec3 camera_forward(const Camera* c);   // the direction the camera looks
Vec3 camera_right(const Camera* c);     // to the camera's right; always horizontal (y = 0)

// Where the eye is: the derived position in ORBIT mode (target minus forward * distance), `position` in FLY mode.
Vec3 camera_position(const Camera* c);

// ---- Moving the camera ---------------------------------------------------------------------------------------
// Turns the camera by the given angles (radians). ORBIT: swings around the target. FLY: turns on the spot.
// Pitch is clamped (it cannot go past straight up/down) and yaw wraps around, so any value is safe to pass.
void camera_rotate(Camera* c, float d_yaw, float d_pitch);

// Zoom by `amount` world units (positive = closer / in).
//   orthographic: shrinks ortho_height (never below 0.1).   ORBIT: reduces `distance` (never below 0.1).
//   FLY: moves the eye forward by `amount`.
void camera_zoom(Camera* c, float amount);

// FLY mode only (does nothing in ORBIT mode). right/up/forward are input amounts, normally -1..+1
// (e.g. from W/A/S/D). Moves `speed` units per second for `dt` seconds. `up` moves along the WORLD up axis.
void camera_fly_move(Camera* c, float right, float up, float forward, float speed, float dt);

// Switches mode WITHOUT changing what you see: the view before and after is the same.
// ORBIT->FLY keeps the eye where it is. FLY->ORBIT orbits a point `distance` units ahead.
void camera_set_mode(Camera* c, CameraMode mode);

// The "2D playground" view: orthographic, orbit mode, looking straight down -z at the target (yaw = pitch = 0).
// Objects kept at z = 0 then behave like a flat 2D scene.
void camera_set_2d_view(Camera* c);

// ---- The matrices for the GPU ----------------------------------------------------------------------------------
Mat4 camera_view_matrix(const Camera* c);

// `aspect` = window width / height. Zero, negative or NaN (a minimised window) is treated as 1.
// z_near and z_far are corrected to 0 < near < far for the matrix; the fields are not changed.
Mat4 camera_projection_matrix(const Camera* c, float aspect);
