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
