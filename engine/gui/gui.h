// gui.h - the debug GUI (Dear ImGui), wrapped in a handful of functions.
//
// ImGui is an "immediate mode" GUI: there are no button objects that live on.
// EVERY frame you simply write  `if (ImGui::Button("Reload")) { ... }`  and it
// draws the button and tells you if it was clicked. Very little code, perfect for tools.
//
// A frame looks like this:
//     gui_begin_frame();
//     ImGui::Begin("My panel"); ...widgets...; ImGui::End();
//     gui_end_frame();          // draws everything (call after you drew the 3D scene)
//
// Docs: docs/modules/gui.md
#pragma once
#include <imgui.h>

#include "core/window.h"

bool gui_init(Window* w);
void gui_shutdown();

// Give ImGui every SDL event so it can react to the mouse and keyboard.
void gui_process_event(const SDL_Event* e);

void gui_begin_frame();
void gui_end_frame();

// True while the mouse / keyboard is "used" by the GUI (e.g. you are dragging a
// slider). Your camera should ignore input in that case.
bool gui_wants_mouse();
bool gui_wants_keyboard();
