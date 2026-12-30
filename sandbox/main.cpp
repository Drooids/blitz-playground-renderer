// sandbox/main.cpp - the app we run while learning. Stage 0 version:
// it opens a window, clears it to a colour, and shows a small GUI panel.
//
// Everything you add in stage 1 (shapes, shaders, cameras) hooks into this loop.
// Search for "STAGE 1" to see where.
#include <glad/gl.h>

#include "core/log.h"
#include "core/window.h"
#include "gui/gui.h"

int main(int, char**) {
    Window window;
    if (!window_create(&window, "Blitz sandbox", 1280, 720)) return 1;
    if (!gui_init(&window)) return 1;

    LOG_INFO("OpenGL %s on %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)),
             reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    LOG_INFO("Shader folder: %s", BLITZ_SHADER_DIR);

    float clear_color[3] = {0.10f, 0.12f, 0.16f};
    bool show_imgui_demo = false;
    Uint64 last_ticks = SDL_GetPerformanceCounter();

    // ---- The main loop: one pass = one frame ----------------------------------
    while (!window.should_close) {
        // 1) INPUT: ask SDL what happened (key pressed, mouse moved, window closed...).
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            gui_process_event(&e);
            window_handle_event(&window, &e);
        }

        // 2) TIME: how long did the last frame take? (seconds)
        // STAGE 1: replace this with a fixed timestep (see docs/engine-plan.md).
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = static_cast<float>(now - last_ticks) / static_cast<float>(SDL_GetPerformanceFrequency());
        last_ticks = now;

        // 3) DRAW the 3D scene.
        window_update_size(&window);
        glViewport(0, 0, window.width, window.height);
        glClearColor(clear_color[0], clear_color[1], clear_color[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // STAGE 1: draw the selected shape with the selected shader and camera here.

        // 4) DRAW the GUI on top.
        gui_begin_frame();
        ImGui::Begin("Blitz");
        ImGui::Text("Frame time: %.2f ms  (%.0f FPS)", dt * 1000.0f, dt > 0.0f ? 1.0f / dt : 0.0f);
        ImGui::Text("Framebuffer: %d x %d", window.width, window.height);
        ImGui::ColorEdit3("Clear colour", clear_color);
        ImGui::Checkbox("Show ImGui demo window", &show_imgui_demo);
        // STAGE 1: shader dropdown, shape dropdown, camera settings, reload button.
        ImGui::End();
        if (show_imgui_demo) ImGui::ShowDemoWindow(&show_imgui_demo);
        gui_end_frame();

        // 5) SHOW the finished frame.
        window_swap(&window);
    }

    gui_shutdown();
    window_destroy(&window);
    return 0;
}
