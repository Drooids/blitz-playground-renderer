// camera_controls.h - connects the keyboard, the mouse and the GUI panel to a Camera.
//
// This is APP code (it lives in sandbox/), not engine code: the Camera module itself knows nothing
// about SDL. Other apps can reuse it or replace it with their own controls.
//
// Controls:
//   right mouse button + drag   turn the camera (orbit: swing around the target; fly: look around)
//   mouse wheel                 zoom (see camera_zoom)
//   W A S D                     fly mode only: forward / left / back / right
//   Q / E                       fly mode only: down / up     (hold Left Shift to move 3x faster)
//
// Docs: docs/modules/camera.md
#pragma once
#include <SDL3/SDL.h>

#include "camera/camera.h"

struct CameraControls {
    float mouse_sensitivity = 0.005f;   // radians of turn per pixel of mouse movement
    float move_speed = 3.0f;            // fly mode: world units per second
    float zoom_step = 0.5f;             // world units per mouse wheel notch
    float wheel = 0.0f;                 // wheel movement collected since the last update (internal)
};

// Call for EVERY SDL event (inside the SDL_PollEvent loop). It only collects the mouse wheel.
void camera_controls_handle_event(CameraControls* c, const SDL_Event* e);

// Call once per frame, before drawing. `dt` is the frame time in seconds.
// Pass gui_wants_mouse() / gui_wants_keyboard() so the camera ignores input the GUI is using.
void camera_controls_update(Camera* cam, CameraControls* c, float dt, bool gui_wants_mouse,
                            bool gui_wants_keyboard);

// Draws a "Camera" section in the current ImGui window: mode, projection, settings and the two matrices.
// (Call between ImGui::Begin and ImGui::End, or wrap it in your own window.)
void camera_controls_panel(Camera* cam, CameraControls* c);
