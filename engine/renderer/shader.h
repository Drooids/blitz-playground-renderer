// shader.h - turns shader source code (text) into a "shader program" the GPU can run.
//
// A shader program is two small programs glued together:
//   * the VERTEX shader runs once per vertex and decides where it lands on screen,
//   * the FRAGMENT shader runs once per pixel of a triangle and decides its colour.
// You write them in GLSL (a C-like language). The graphics DRIVER compiles them while
// our program runs, so a typo is not a build error - it shows up as a message at run time.
// That is why every step checks for errors, and why the messages are kept in a buffer
// the GUI can show on screen.
//
// Two layers:
//   * LOW LEVEL: functions that work on source text (shader_create_program, ...).
//   * HIGH LEVEL: the Shader struct, which remembers its two file paths and can be
//     reloaded. If a reload fails, the OLD working program stays in use and the error is
//     stored. That one rule is what makes live shader editing safe (stage 1, step 8).
//
// Style: plain structs and functions, no classes.
// Docs: docs/modules/renderer.md
#pragma once

// ---- Low level: from source text ------------------------------------------------------
// `error` is a buffer you provide (may be nullptr); on failure the message is written into it
// (and also logged to the console). On success it is set to an empty string.

// Compiles ONE stage (GL_VERTEX_SHADER or GL_FRAGMENT_SHADER). Returns the shader ID, or 0.
unsigned int shader_compile_stage(unsigned int stage_type, const char* source, char* error,
                                  int error_size);

// Compiles both stages and links them into a program. Returns the program ID, or 0.
unsigned int shader_create_program(const char* vertex_source, const char* fragment_source,
                                   char* error, int error_size);

// Frees a program. Safe to call with 0. Call BEFORE window_destroy.
void shader_destroy_program(unsigned int program);

// ---- High level: from files -------------------------------------------------------------
enum { SHADER_PATH_SIZE = 512, SHADER_ERROR_SIZE = 2048 };

struct Shader {
    unsigned int program = 0;                  // the program to draw with; 0 = nothing works yet
    char vertex_path[SHADER_PATH_SIZE] = {};   // remembered so we can reload later
    char fragment_path[SHADER_PATH_SIZE] = {};
    char error[SHADER_ERROR_SIZE] = {};        // last problem; "" (empty) = everything is fine
};

// Remembers the two paths, then loads them (calls shader_reload). Returns true on success.
// On failure s->program is 0 (first load) and s->error says why.
bool shader_load(Shader* s, const char* vertex_path, const char* fragment_path);

// Reads the two files again, compiles and links. On success the new program replaces the
// old one. On failure the old program is KEPT and s->error is filled in.
bool shader_reload(Shader* s);

// Sets a mat4 uniform on `program`. A name the shader does not use is ignored.
// `matrix` points to 16 floats, column-major (Mat4::m).
void shader_set_mat4(unsigned int program, const char* name, const float* matrix);

// Frees the program and clears the struct. Call BEFORE window_destroy.
void shader_destroy(Shader* s);
