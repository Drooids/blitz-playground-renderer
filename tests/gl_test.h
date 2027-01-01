// gl_test.h - run OpenGL code inside a test, with no visible window.
//
// What it does:
//   * creates a HIDDEN window and an OpenGL 4.5 core context (same version as the engine),
//   * creates an off-screen framebuffer of the size you ask for, and makes it the draw target,
//   * counts every OpenGL ERROR the driver reports (so a test can assert "zero GL errors"),
//   * lets you read pixels back, so a test can check what was actually drawn.
//
// On a machine without a GPU or a desktop (a server, CI), Linux falls back to SDL's
// "offscreen" video driver with Mesa's software renderer. If no OpenGL context can be made at all,
// gl_test_begin() returns false and the test should `return blitz_skip(...)`, not fail.
//
// Note: the context settings mirror engine/core/window.cpp. If you change one, change both.
// Docs: docs/testing.md
#pragma once
#include <SDL3/SDL.h>
#include <glad/gl.h>

#include <cstdio>
#include <cstdlib>

struct GlTest {
    SDL_Window* window = nullptr;
    SDL_GLContext context = nullptr;
    unsigned int fbo = 0;     // the off-screen framebuffer we draw into
    unsigned int color = 0;   // its colour image (RGBA, 8 bits per channel)
    unsigned int depth = 0;   // its depth buffer
    int width = 0;
    int height = 0;
};

// Number of OpenGL errors reported by the driver since gl_test_begin().
inline int& gl_test_error_count() {
    static int n = 0;
    return n;
}

// Counts real API mistakes (bad enum, invalid operation, ...). It deliberately IGNORES:
//   * performance / portability chatter (only type ERROR is counted), and
//   * shader compiler messages: a broken shader is reported by the driver here AND in the info
//     log. Our code reads the info log, and tests that break a shader on purpose check that.
inline void GLAD_API_PTR gl_test_debug_callback(GLenum source, GLenum type, GLuint, GLenum, GLsizei,
                                                const GLchar* message, const void*) {
    if (type == GL_DEBUG_TYPE_ERROR && source != GL_DEBUG_SOURCE_SHADER_COMPILER) {
        ++gl_test_error_count();
        std::printf("      [OpenGL error] %s\n", message);
    }
}

inline void gl_test_end(GlTest* t) {
    if (t->fbo) glDeleteFramebuffers(1, &t->fbo);
    if (t->color) glDeleteTextures(1, &t->color);
    if (t->depth) glDeleteRenderbuffers(1, &t->depth);
    if (t->context) SDL_GL_DestroyContext(t->context);
    if (t->window) SDL_DestroyWindow(t->window);
    SDL_Quit();
    *t = GlTest{};
}

// Returns false (and cleans up) if OpenGL 4.5 is not available here.
inline bool gl_test_begin(GlTest* t, int width, int height) {
#if defined(__linux__)
    // No desktop to open a window on? Use SDL's off-screen driver (Mesa renders in software).
    if (!std::getenv("DISPLAY") && !std::getenv("WAYLAND_DISPLAY"))
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
#endif
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::printf("      [gl_test] SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);

    t->window = SDL_CreateWindow("blitz test", width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (t->window) t->context = SDL_GL_CreateContext(t->window);
    if (!t->window || !t->context) {
        std::printf("      [gl_test] no OpenGL 4.5 context: %s\n", SDL_GetError());
        gl_test_end(t);
        return false;
    }
    SDL_GL_MakeCurrent(t->window, t->context);
    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress))) {
        std::printf("      [gl_test] glad could not load OpenGL\n");
        gl_test_end(t);
        return false;
    }

    gl_test_error_count() = 0;
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(gl_test_debug_callback, nullptr);

    // The off-screen target: a colour image + a depth buffer, joined in a framebuffer.
    t->width = width;
    t->height = height;
    glCreateTextures(GL_TEXTURE_2D, 1, &t->color);
    glTextureStorage2D(t->color, 1, GL_RGBA8, width, height);
    glCreateRenderbuffers(1, &t->depth);
    glNamedRenderbufferStorage(t->depth, GL_DEPTH_COMPONENT24, width, height);
    glCreateFramebuffers(1, &t->fbo);
    glNamedFramebufferTexture(t->fbo, GL_COLOR_ATTACHMENT0, t->color, 0);
    glNamedFramebufferRenderbuffer(t->fbo, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, t->depth);
    if (glCheckNamedFramebufferStatus(t->fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::printf("      [gl_test] framebuffer incomplete\n");
        gl_test_end(t);
        return false;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, t->fbo);
    glViewport(0, 0, width, height);
    return true;
}

// Clears the off-screen target (colour channels 0..1) and its depth buffer.
inline void gl_test_clear(GlTest* t, float r, float g, float b) {
    glBindFramebuffer(GL_FRAMEBUFFER, t->fbo);
    glViewport(0, 0, t->width, t->height);
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// Reads one pixel back. (0,0) is the BOTTOM-left corner, like OpenGL's own coordinates.
inline void gl_test_read_pixel(GlTest* t, int x, int y, unsigned char rgba[4]) {
    glBindFramebuffer(GL_FRAMEBUFFER, t->fbo);
    glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
}

// True when the pixel is the expected colour (0..255 per channel) within `tolerance`.
inline bool gl_test_pixel_is(const unsigned char p[4], int r, int g, int b, int tolerance = 3) {
    auto close = [&](int a, int e) { return std::abs(a - e) <= tolerance; };
    return close(p[0], r) && close(p[1], g) && close(p[2], b);
}
