// camera_controls.cpp - see camera_controls.h.
#include "camera_controls.h"

#include <imgui.h>

void camera_controls_handle_event(CameraControls* c, const SDL_Event* e) {
    if (e->type == SDL_EVENT_MOUSE_WHEEL) c->wheel += e->wheel.y;   // + = wheel rolled away from you
}

void camera_controls_update(Camera* cam, CameraControls* c, float dt, bool gui_wants_mouse,
                            bool gui_wants_keyboard) {
    // Always read the relative mouse state, even when we ignore it: it reports movement since the LAST
    // call, so skipping a frame would make the camera jump later.
    float dx = 0.0f, dy = 0.0f;
    const SDL_MouseButtonFlags buttons = SDL_GetRelativeMouseState(&dx, &dy);

    if (!gui_wants_mouse) {
        if (buttons & SDL_BUTTON_RMASK) {
            // Dragging right turns the view right (yaw decreases); dragging down looks down (pitch decreases).
            camera_rotate(cam, -dx * c->mouse_sensitivity, -dy * c->mouse_sensitivity);
        }
        if (c->wheel != 0.0f) camera_zoom(cam, c->wheel * c->zoom_step);
    }
    c->wheel = 0.0f;

    if (!gui_wants_keyboard && cam->mode == CAMERA_FLY) {
        const bool* keys = SDL_GetKeyboardState(nullptr);
        const float right = (keys[SDL_SCANCODE_D] ? 1.0f : 0.0f) - (keys[SDL_SCANCODE_A] ? 1.0f : 0.0f);
        const float forward = (keys[SDL_SCANCODE_W] ? 1.0f : 0.0f) - (keys[SDL_SCANCODE_S] ? 1.0f : 0.0f);
        const float up = (keys[SDL_SCANCODE_E] ? 1.0f : 0.0f) - (keys[SDL_SCANCODE_Q] ? 1.0f : 0.0f);
        const float boost = keys[SDL_SCANCODE_LSHIFT] ? 3.0f : 1.0f;
        camera_fly_move(cam, right, up, forward, c->move_speed * boost, dt);
    }
}

// Shows a matrix the way maths books write it (rows), even though it is STORED column by column.
static void matrix_text(const char* label, const Mat4& m) {
    ImGui::TextUnformatted(label);
    for (int r = 0; r < 4; ++r)
        ImGui::Text("  %7.3f %7.3f %7.3f %7.3f", m.m[0 * 4 + r], m.m[1 * 4 + r], m.m[2 * 4 + r], m.m[3 * 4 + r]);
}

void camera_controls_panel(Camera* cam, CameraControls* c) {
    ImGui::SeparatorText("Camera");

    int mode = cam->mode;
    bool changed = ImGui::RadioButton("Orbit", &mode, CAMERA_ORBIT);
    ImGui::SameLine();
    changed |= ImGui::RadioButton("Fly (WASD + Q/E)", &mode, CAMERA_FLY);
    if (changed) camera_set_mode(cam, static_cast<CameraMode>(mode));   // keeps what you see

    ImGui::Checkbox("Orthographic", &cam->orthographic);
    ImGui::SameLine();
    if (ImGui::Button("2D view")) camera_set_2d_view(cam);

    if (cam->orthographic) ImGui::DragFloat("Visible height", &cam->ortho_height, 0.05f, 0.1f, 100.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    else ImGui::SliderAngle("Field of view", &cam->fov_y, 20.0f, 120.0f, "%.0f deg", ImGuiSliderFlags_AlwaysClamp);
    ImGui::DragFloatRange2("Near / far", &cam->z_near, &cam->z_far, 0.05f, 0.01f, 1000.0f, "%.2f", nullptr,
                           ImGuiSliderFlags_AlwaysClamp);
    if (cam->mode == CAMERA_ORBIT) ImGui::DragFloat("Distance", &cam->distance, 0.05f, 0.1f, 1000.0f, "%.2f",
                                                       ImGuiSliderFlags_AlwaysClamp);

    ImGui::SliderFloat("Mouse sensitivity", &c->mouse_sensitivity, 0.001f, 0.02f, "%.3f");
    ImGui::SliderFloat("Fly speed", &c->move_speed, 0.5f, 20.0f);

    const Vec3 eye = camera_position(cam);
    ImGui::Text("Eye: %.2f  %.2f  %.2f", eye.x, eye.y, eye.z);
    const Vec3 f = camera_forward(cam);
    ImGui::Text("Looking: %.2f  %.2f  %.2f", f.x, f.y, f.z);

    // STAGE 1, step 5 (yours): send these two matrices to the shader as uniforms. Until then we only show them.
    const float aspect = ImGui::GetIO().DisplaySize.y > 0.0f ? ImGui::GetIO().DisplaySize.x / ImGui::GetIO().DisplaySize.y : 1.0f;
    matrix_text("View matrix", camera_view_matrix(cam));
    matrix_text("Projection matrix", camera_projection_matrix(cam, aspect));
}
