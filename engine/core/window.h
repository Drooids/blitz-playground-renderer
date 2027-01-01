// window.h - opens a window and an OpenGL context.
//
// Two things are created here:
//   1. A WINDOW: the rectangle on your desktop (SDL3 does this for us).
//   2. An OpenGL CONTEXT: the "connection" between our program and the graphics
//      card. Every OpenGL call needs one to exist, so we make it right after the window.
//
// Style: a plain struct holds the data, free functions work on it. No classes.
// Docs: docs/modules/core.md
#pragma once
#include <SDL3/SDL.h>

struct Window {
    SDL_Window* handle = nullptr;   // the SDL window
    SDL_GLContext gl = nullptr;     // the OpenGL context
    int width = 0;                  // drawable size in PIXELS (can differ from window size on hi-dpi screens)
    int height = 0;
    bool should_close = false;      // set to true when the user closes the window
};

// Creates the window and an OpenGL 4.5 core context. Returns false on failure
// (the reason is printed to the log).
bool window_create(Window* w, const char* title, int width, int height);

// Destroys everything window_create made. Safe to call on a half-created window.
void window_destroy(Window* w);

// Call this for EVERY event you get from SDL_PollEvent. It looks for "the user
// wants to quit" and sets w->should_close.
void window_handle_event(Window* w, const SDL_Event* e);

// Call once per frame: refreshes w->width / w->height (the user may have resized the window).
void window_update_size(Window* w);

// Shows what we drew this frame. We draw into a hidden "back" image and swap
// it with the visible one, so you never see a half-drawn frame.
void window_swap(Window* w);
