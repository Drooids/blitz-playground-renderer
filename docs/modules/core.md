# core: the window and the frame loop

Files: `engine/core/window.h`, `window.cpp`, `log.h` - Status: **working**.

## What it does

It opens a window and gets us ready to draw into it.

## The two things it creates

1. **A window.** The rectangle on your desktop. SDL3 does the operating-system part for us
   (Windows, Linux, ... all look the same to our code).
2. **An OpenGL context.** OpenGL is the language we use to talk to the graphics card (GPU).
   A context is the open "conversation" with it: every OpenGL command only works while one exists.
   We ask for version **4.5, core profile**: modern OpenGL only, without the old 1990s functions.

After that we call `gladLoadGL`. The OpenGL functions live inside your graphics driver, and glad
asks the driver for the address of each one so we can call them (`glClear`, `glDrawArrays`, ...).

## Plain structs, free functions

There is no `Window` class with hidden behaviour. `Window` is a struct holding a few values, and
`window_create(&window, ...)` and friends are ordinary functions. You can see all the data, and
the data is never hidden behind other code. This is the "C style" from the plan.

## One frame, step by step

A game is a loop. Each pass draws one picture (a *frame*):

1. **Input** - ask SDL for events (key pressed, mouse moved, window closed). Hand each one to the GUI
   and to `window_handle_event`.
2. **Time** - measure how long the last frame took.
3. **Draw the scene** - clear the screen, draw shapes.
4. **Draw the GUI** - on top of the scene.
5. **Swap** - we drew into a hidden image; swapping makes it the visible one. Without this you
   would see half-finished frames flicker.

`sandbox/main.cpp` is exactly this loop, with comments.

## Vsync

`SDL_GL_SetSwapInterval(1)` makes the swap wait for the monitor's refresh (e.g. 60 times a second),
so we do not waste power drawing frames nobody sees.

## The OpenGL debug callback

OpenGL normally fails silently: you call something wrong and you get a black screen. In debug
builds we register a function that OpenGL calls whenever it notices a mistake, and it prints the
message. This needs OpenGL 4.3+, which is one reason we ask for 4.5. If your screen is black, look
at the console first.

## Coming in stage 1

Replace the "measure last frame time" step with a **fixed timestep**: the game logic always advances
in equal slices (e.g. 1/60 s), however fast or slow drawing is. See `docs/engine-plan.md`.
