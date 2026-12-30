// window.cpp - see window.h for the big picture.
#include "core/window.h"

#include <glad/gl.h>

#include "core/log.h"

#ifndef NDEBUG
// OpenGL calls this function whenever the driver notices a mistake (wrong enum,
// bad state, ...). Without it OpenGL fails silently, which is very painful.
// It only exists in debug builds, and needs OpenGL 4.3+ (we ask for 4.5).
static void GLAD_API_PTR gl_debug_callback(GLenum source, GLenum type, GLuint id, GLenum severity,
                                       GLsizei length, const GLchar* message,
                                       const void* user_param) {
    (void)source; (void)type; (void)length; (void)user_param;
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) return;  // chatty, ignore
    LOG_ERROR("OpenGL (id %u): %s", id, message);
}
#endif

bool window_create(Window* w, const char* title, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        LOG_ERROR("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    // Tell SDL which kind of OpenGL context we want BEFORE creating the window.
    // "Core" profile = the modern OpenGL only, without the old 1990s functions.
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);   // draw to a hidden image, then swap
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);    // depth buffer: remembers what is in front
#ifndef NDEBUG
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#endif

    w->handle = SDL_CreateWindow(title, width, height,
                                 SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE |
                                     SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (!w->handle) {
        LOG_ERROR("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    w->gl = SDL_GL_CreateContext(w->handle);
    if (!w->gl) {
        LOG_ERROR("Could not create an OpenGL 4.5 context: %s", SDL_GetError());
        return false;
    }
    SDL_GL_MakeCurrent(w->handle, w->gl);

    // The driver holds the OpenGL functions. glad asks the driver for each one
    // (through SDL_GL_GetProcAddress) so that calls like glClear work.
    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress))) {
        LOG_ERROR("glad could not load the OpenGL functions");
        return false;
    }

    SDL_GL_SetSwapInterval(1);   // vsync: wait for the monitor, so we do not draw faster than it shows

#ifndef NDEBUG
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);   // report the error right at the bad call
    glDebugMessageCallback(gl_debug_callback, nullptr);
#endif

    window_update_size(w);
    return true;
}

void window_destroy(Window* w) {
    if (w->gl) SDL_GL_DestroyContext(w->gl);
    if (w->handle) SDL_DestroyWindow(w->handle);
    w->gl = nullptr;
    w->handle = nullptr;
    SDL_Quit();
}

void window_handle_event(Window* w, const SDL_Event* e) {
    if (e->type == SDL_EVENT_QUIT) w->should_close = true;
    if (e->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
        e->window.windowID == SDL_GetWindowID(w->handle)) {
        w->should_close = true;
    }
}

void window_update_size(Window* w) {
    SDL_GetWindowSizeInPixels(w->handle, &w->width, &w->height);
}

void window_swap(Window* w) {
    SDL_GL_SwapWindow(w->handle);
}
