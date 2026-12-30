// gui.cpp - see gui.h.
#include "gui/gui.h"

#include <backends/imgui_impl_opengl3.h>
#include <backends/imgui_impl_sdl3.h>

#include "core/log.h"

bool gui_init(Window* w) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();

    if (!ImGui_ImplSDL3_InitForOpenGL(w->handle, w->gl)) {
        LOG_ERROR("ImGui SDL3 backend failed to start");
        return false;
    }
    // "#version 450" = the GLSL shader language version matching OpenGL 4.5.
    if (!ImGui_ImplOpenGL3_Init("#version 450")) {
        LOG_ERROR("ImGui OpenGL backend failed to start");
        return false;
    }
    return true;
}

void gui_shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void gui_process_event(const SDL_Event* e) {
    ImGui_ImplSDL3_ProcessEvent(e);
}

void gui_begin_frame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void gui_end_frame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool gui_wants_mouse() { return ImGui::GetIO().WantCaptureMouse; }
bool gui_wants_keyboard() { return ImGui::GetIO().WantCaptureKeyboard; }
