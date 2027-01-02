// sandbox/main.cpp - the app we run while learning. Stage 1, step 3: shaders from files.
//
// It opens a window, loads a shader from the shaders/ folder, builds a one-triangle mesh and
// draws it every frame, with a GUI panel on top. Search for "TODO(step3" to find YOUR part here
// (the others are in engine/core/file.cpp and engine/renderer/shader.cpp).
// Search for "STAGE 1" for later steps.
#include <glad/gl.h>

#include "camera_controls.h"
#include "core/log.h"
#include "core/window.h"
#include "gui/gui.h"
#include "renderer/mesh.h"
#include "renderer/shader.h"
#include "renderer/state.h"

int main(int, char**) {
    Window window;
    if (!window_create(&window, "Blitz sandbox", 1280, 720)) return 1;
    if (!gui_init(&window)) return 1;
    renderer_set_defaults();

    LOG_INFO("OpenGL %s on %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)),
             reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    LOG_INFO("Shader folder: %s", BLITZ_SHADER_DIR);

    // ---- Build the things we draw (once, before the loop) ----------------------------
    // BLITZ_SHADER_DIR is set in sandbox/CMakeLists.txt. Two string literals written next to
    // each other are joined by the compiler, so this builds ".../shaders/vertex_color.vert.glsl".
    Shader shader;
    if (!shader_load(&shader, BLITZ_SHADER_DIR "/vertex_color.vert.glsl",
                     BLITZ_SHADER_DIR "/vertex_color.frag.glsl")) {
        LOG_ERROR("The shader did not load. The panel will show why; fix the file and press Reload.");
    }

    // A shape (box, task 1.7) standing on a floor, to look at with the camera.
    MeshData data;
    Mesh shape, floor_mesh;
    geom_box(&data, Vec3{2.0f, 2.0f, 2.0f});
    if (!mesh_create_from_data(&shape, &data)) return 1;
    geom_plane(&data, 10.0f, 10.0f, -1.0f);
    if (!mesh_create_from_data(&floor_mesh, &data)) return 1;

    float clear_color[3] = {0.10f, 0.12f, 0.16f};
    bool wireframe = false;
    Camera camera;
    CameraControls camera_controls;
    bool show_imgui_demo = false;
    Uint64 last_ticks = SDL_GetPerformanceCounter();

    // ---- The main loop: one pass = one frame ----------------------------------------
    while (!window.should_close) {
        // 1) INPUT: ask SDL what happened (key pressed, mouse moved, window closed...).
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            gui_process_event(&e);
            camera_controls_handle_event(&camera_controls, &e);
            window_handle_event(&window, &e);
        }

        // 2) TIME: how long did the last frame take? (seconds)
        // STAGE 1: replace this with a fixed timestep (see docs/engine-plan.md).
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = static_cast<float>(now - last_ticks) / static_cast<float>(SDL_GetPerformanceFrequency());
        last_ticks = now;

        // 3) DRAW the 3D scene.
        window_update_size(&window);
        camera_controls_update(&camera, &camera_controls, dt, gui_wants_mouse(), gui_wants_keyboard());
        glViewport(0, 0, window.width, window.height);
        glClearColor(clear_color[0], clear_color[1], clear_color[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // shader.program is 0 only if no shader has EVER loaded. After a failed reload it still
        // holds the old, working program, so the triangle keeps drawing while you fix a typo.
        if (shader.program != 0) {
            glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
            glUseProgram(shader.program);   // "from now on, draw with this shader program"
            // The camera matrices go to the shader (they take effect once task 1.9 is done).
            const float aspect = window.height > 0 ? static_cast<float>(window.width) / static_cast<float>(window.height) : 1.0f;
            const Mat4 model = mat4_identity();
            const Mat4 view = camera_view_matrix(&camera);
            const Mat4 projection = camera_projection_matrix(&camera, aspect);
            shader_set_mat4(shader.program, "u_model", model.m);
            shader_set_mat4(shader.program, "u_view", view.m);
            shader_set_mat4(shader.program, "u_projection", projection.m);
            mesh_draw(&floor_mesh);
            mesh_draw(&shape);
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }
        // STAGE 1 (step 5+): draw the selected shape with the selected shader and camera here.

        // 4) DRAW the GUI on top.
        gui_begin_frame();
        ImGui::Begin("Blitz");
        ImGui::Text("Frame time: %.2f ms  (%.0f FPS)", dt * 1000.0f, dt > 0.0f ? 1.0f / dt : 0.0f);
        ImGui::Text("Framebuffer: %d x %d", window.width, window.height);
        ImGui::ColorEdit3("Clear colour", clear_color);
        ImGui::Checkbox("Wireframe", &wireframe);
        camera_controls_panel(&camera, &camera_controls);

        ImGui::Separator();
        ImGui::Text("Shader: %s", shader.program != 0 ? "loaded" : "NOT loaded");

        // show the shader state in the panel. Two parts:
        //   1. A button:  if (ImGui::Button("Reload shaders")) { shader_reload(&shader); }
        //   2. The error text, only when there is one (shader.error[0] != '\0'):
        //        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%s", ...)  for a red title, and
        //        ImGui::TextWrapped("%s", shader.error)  for the message itself.
        //      (Always pass the message through "%s". A message may contain a '%' character, and
        //       passing it as the format string would be a bug.)
        //   Optional: also show shader.vertex_path / shader.fragment_path so you know which files are used.

        if (ImGui::Button("Reload shaders")) {
            shader_reload(&shader);
        }

        if (shader.error[0] != '\0') {
            ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Shader error:");
            ImGui::TextWrapped("%s, %s, %s", shader.error, shader.vertex_path, shader.fragment_path);
        }

        ImGui::Separator();
        ImGui::Checkbox("Show ImGui demo window", &show_imgui_demo);
        // STAGE 1: shader dropdown, shape dropdown, camera settings.
        ImGui::End();
        if (show_imgui_demo) ImGui::ShowDemoWindow(&show_imgui_demo);
        gui_end_frame();

        // 5) SHOW the finished frame.
        window_swap(&window);
    }

    // ---- Clean up. OpenGL objects must be freed while the context still exists, so
    // they go BEFORE window_destroy.
    mesh_destroy(&shape);
    mesh_destroy(&floor_mesh);
    shader_destroy(&shader);
    gui_shutdown();
    window_destroy(&window);
    return 0;
}
