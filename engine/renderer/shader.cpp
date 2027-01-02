// shader.cpp - see shader.h.
#include "renderer/shader.h"

#include <glad/gl.h>

#include <cstdio>

#include "core/file.h"
#include "core/log.h"

// Writes a problem to the console AND into the caller's buffer (if they gave one).
static void report(char* error, int error_size, const char* what, const char* log) {
    LOG_ERROR("%s:\n%s", what, log);
    if (error && error_size > 0) std::snprintf(error, static_cast<size_t>(error_size), "%s:\n%s", what, log);
}

unsigned int shader_compile_stage(unsigned int stage_type, const char* source, char* error,
                                  int error_size) {
    GLuint shader = glCreateShader(stage_type);        // ask the driver for an empty shader object
    glShaderSource(shader, 1, &source, nullptr);       // hand it our text (1 string, null-terminated)
    glCompileShader(shader);                           // the driver compiles it now

    // Did it work? Ask the driver, and if not, ask it WHY (the "info log").
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        report(error, error_size,
               stage_type == GL_VERTEX_SHADER ? "Vertex shader failed to compile"
                                              : "Fragment shader failed to compile",
               log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

unsigned int shader_create_program(const char* vertex_source, const char* fragment_source,
                                   char* error, int error_size) {
    if (error && error_size > 0) error[0] = '\0';

    GLuint vs = shader_compile_stage(GL_VERTEX_SHADER, vertex_source, error, error_size);
    // If the vertex shader failed, its message is already in `error`. Compile the fragment shader
    // anyway only when the first one worked, so we do not overwrite the first message.
    GLuint fs = vs ? shader_compile_stage(GL_FRAGMENT_SHADER, fragment_source, error, error_size) : 0;
    if (vs == 0 || fs == 0) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        report(error, error_size, "Shader program failed to link", log);
        glDeleteShader(vs);
        glDeleteShader(fs);
        glDeleteProgram(program);
        return 0;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

void shader_destroy_program(unsigned int program) {
    if (program) glDeleteProgram(program);
}

// ---- High level ----------------------------------------------------------------------------

bool shader_load(Shader* s, const char* vertex_path, const char* fragment_path) {
    std::snprintf(s->vertex_path, sizeof(s->vertex_path), "%s", vertex_path);
    std::snprintf(s->fragment_path, sizeof(s->fragment_path), "%s", fragment_path);
    s->error[0] = '\0';
    return shader_reload(s);
}

bool shader_reload(Shader* s) {
    char* vertex_text = file_read_text(s->vertex_path);
    char* fragment_text = file_read_text(s->fragment_path);

    if (!vertex_text || !fragment_text) {
        // Say WHICH file failed (the vertex file is checked first).
        std::snprintf(s->error, sizeof(s->error), "Could not read %s",
                      vertex_text ? s->fragment_path : s->vertex_path);
        if (vertex_text) file_free_text(vertex_text);
        if (fragment_text) file_free_text(fragment_text);
        return false;
    }

    char err[SHADER_ERROR_SIZE];
    unsigned int program = shader_create_program(vertex_text, fragment_text, err, sizeof(err));

    // We are finished with the source text whether or not it compiled.
    file_free_text(vertex_text);
    file_free_text(fragment_text);

    if (program == 0) {
        // `err` already says which stage failed (compile or link) and why, so copy it as it is.
        // Do NOT touch s->program: the old working program keeps drawing (decision D-0004).
        std::snprintf(s->error, sizeof(s->error), "%s", err);
        return false;
    }

    shader_destroy_program(s->program);   // the old program (0 on the first load is harmless)
    s->program = program;
    s->error[0] = '\0';
    return true;
}

void shader_destroy(Shader* s) {
    shader_destroy_program(s->program);
    s->program = 0;
    s->error[0] = '\0';
}

// Send the matrix to the GPU, and use u_model, u_view and u_projection in
// shaders/vertex_color.vert.glsl.
// Idea: a "uniform" is a value that stays the same for every vertex of a draw call. You look up its
// location by name, then upload 16 floats to it. Our layout is already what OpenGL expects.
// Done when: test_transform_gl passes; then remove its TODO flag in tests/CMakeLists.txt.
void shader_set_mat4(unsigned int program, const char* name, const float* matrix) {
    if (program == 0 || name == nullptr || matrix == nullptr) {
        return;
    }
    const int loc = glGetUniformLocation(program, name);
    if (loc < 0) {
        return; // Uniform unused/optimized out or misspelled.
    }
    glProgramUniformMatrix4fv(program, loc, 1, GL_FALSE, matrix);
}
