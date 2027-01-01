# gui: the debug panel

Files: `engine/gui/gui.h`, `gui.cpp` - Status: **working** (wrapper only; panels are written in the sandbox).

## What it is

Dear ImGui, a library for quick developer tools: sliders, checkboxes, dropdowns, colour pickers.
It is not the in-game UI that players see - it is for *us*, to poke at the engine while it runs.

## Immediate mode, in one example

Most GUI libraries make you create a button object once and listen for clicks. ImGui is different:
you run this **every frame**, and the button exists only while you keep calling it:

    if (ImGui::Button("Reload shaders")) {
        reload_shaders();          // runs on the frame the button is clicked
    }

No setup, no cleanup, and the GUI always shows the current value of your variables, because you
pass them in each frame: `ImGui::SliderFloat("FOV", &fov, 30.0f, 120.0f);`.

## How a frame uses it

    gui_begin_frame();     // "a new GUI frame starts"
    ImGui::Begin("Blitz"); // a window inside our window
      ...widgets...
    ImGui::End();
    gui_end_frame();       // draws all of it. Call this AFTER drawing the 3D scene.

## Input

`gui_process_event` must see every SDL event, so ImGui knows about clicks and keys. When you drag a
slider the mouse belongs to the GUI, not to the camera: check `gui_wants_mouse()` before moving the camera.

## The `imgui.ini` file

ImGui remembers window positions in `imgui.ini` next to where you run the program. It is git-ignored.

## Purpose

A thin wrapper that starts, feeds and draws Dear ImGui so the sandbox only calls five functions. It contains no
decisions of its own; the panels themselves are written where they are used (currently `sandbox/main.cpp`).

## API

| Function | What it does |
| --- | --- |
| `gui_init(Window*)`, `gui_shutdown()` | Starts / stops ImGui with the SDL3 and OpenGL backends |
| `gui_process_event(const SDL_Event*)` | Gives ImGui every SDL event |
| `gui_begin_frame()`, `gui_end_frame()` | Brackets one frame of GUI; `end` draws it |
| `gui_wants_mouse()`, `gui_wants_keyboard()` | True while the GUI is using the input (the camera should then ignore it) |

## Design decisions

Immediate-mode GUI chosen for speed of writing tools (see above). Dear ImGui is pinned in `cmake/Dependencies.cmake`.

## Known limits

- No docking or multi-viewport.
- The OpenGL backend is told `"#version 450"`, which ties the GUI to the same GL version as the engine.
- `imgui.ini` (window positions) is written to the working directory and is git-ignored.

## Changing this module

- Updating ImGui: change the tag in `cmake/Dependencies.cmake`, rebuild, run the manual checklist.
- `Window` comes from `core`; the GUI draws after the 3D scene (call `gui_end_frame` last before `window_swap`).

## Tests

None automated: the module has no logic of its own and needs a real window and input. It is covered by the
[manual checklist](../testing.md#manual-checklist-what-cannot-be-automated-yet). If logic is ever added here, move it into a
function that can be unit tested.
