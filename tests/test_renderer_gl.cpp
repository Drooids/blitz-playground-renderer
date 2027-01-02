// test_renderer_gl.cpp - tests for engine/renderer (shader + mesh) using a real OpenGL context.
//
// Uses gl_test.h: a hidden window + off-screen framebuffer. We DRAW and then READ PIXELS BACK,
// which proves the whole chain works (shader -> buffer -> draw call -> pixels), not just that
// functions returned without crashing. Skipped automatically if no OpenGL 4.5 is available.
#include <cstdio>
#include <cstring>

#include "blitz_test.h"
#include "core/file.h"
#include "gl_test.h"
#include "renderer/mesh.h"
#include "renderer/shader.h"
#include "renderer/state.h"

static const char* kVertex = R"(#version 450 core
layout(location = 0) in vec3 a_position;
void main() { gl_Position = vec4(a_position, 1.0); }
)";

// Builds a fragment shader that paints every pixel one colour (r, g, b in 0..1).
static void fragment_source(char* out, size_t size, float r, float g, float b) {
    std::snprintf(out, size, "#version 450 core\nout vec4 c;\nvoid main() { c = vec4(%f, %f, %f, 1.0); }\n", r, g, b);
}

static bool write_text(const char* path, const char* text) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return false;
    std::fputs(text, f);
    std::fclose(f);
    return true;
}

// Clears to blue, draws the mesh with `program`, and reads back the middle and a corner pixel.
static void draw_and_probe(GlTest* gl, unsigned int program, const Mesh* mesh, unsigned char center[4],
                           unsigned char corner[4]) {
    gl_test_clear(gl, 0.0f, 0.0f, 1.0f);   // blue background = (0,0,255)
    glUseProgram(program);
    mesh_draw(mesh);
    gl_test_read_pixel(gl, gl->width / 2, gl->height / 2, center);
    gl_test_read_pixel(gl, 1, 1, corner);
    // OpenGL does not free a deleted program while it is still the CURRENT one, so unbind it:
    // otherwise the "was the old program really deleted?" check below would be misleading.
    glUseProgram(0);
}

int main() {
    GlTest gl;
    if (!gl_test_begin(&gl, 64, 64)) return blitz_skip("no OpenGL 4.5 context available here");

    char frag_orange[256], frag_green[256];
    fragment_source(frag_orange, sizeof(frag_orange), 1.0f, 0.5f, 0.2f);   // -> (255, 128, 51)
    fragment_source(frag_green, sizeof(frag_green), 0.0f, 1.0f, 0.0f);     // -> (0, 255, 0)

    // ---- shader_create_program: success and each kind of failure ------------------------------
    char err[SHADER_ERROR_SIZE];
    unsigned int good = shader_create_program(kVertex, frag_orange, err, sizeof(err));
    blitz_check(good != 0, "a valid shader links");
    blitz_check(err[0] == '\0', "no error message when it works");

    unsigned int bad = shader_create_program(kVertex, "#version 450 core\nout vec4 c;\nvoid main() { c = vec4(1.0) }\n",
                                             err, sizeof(err));   // missing semicolon
    blitz_check(bad == 0, "a syntax error gives program 0");
    blitz_check(std::strstr(err, "ragment") != nullptr, "the message says it was the FRAGMENT shader");

    unsigned int bad_vertex = shader_create_program("#version 450 core\nvoid main() { oops }\n", frag_orange, err, sizeof(err));
    blitz_check(bad_vertex == 0 && std::strstr(err, "ertex") != nullptr, "a broken vertex shader is reported as VERTEX");

    // Link error: the vertex shader outputs a vec3, the fragment shader expects a vec4 of the same name.
    unsigned int bad_link = shader_create_program(
        "#version 450 core\nlayout(location = 0) in vec3 p;\nout vec3 v;\nvoid main() { v = p; gl_Position = vec4(p, 1.0); }\n",
        "#version 450 core\nin vec4 v;\nout vec4 c;\nvoid main() { c = v; }\n", err, sizeof(err));
    blitz_check(bad_link == 0 && std::strstr(err, "link") != nullptr, "mismatched stages fail to LINK, with a message");

    blitz_check(shader_create_program(kVertex, "#version 450 core\nvoid main() { oops }\n", nullptr, 0) == 0,
                "a null error buffer is allowed (no crash)");

    // ---- mesh: draw a triangle and look at the pixels ---------------------------------------------
    const float positions[9] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};
    Mesh mesh;
    blitz_check(mesh_create(&mesh, positions, 3), "mesh_create succeeds");
    blitz_check(mesh.vao != 0 && mesh.vbo != 0 && mesh.vertex_count == 3, "mesh holds a VAO, a VBO and 3 vertices");
    blitz_check(!mesh_create(&mesh, nullptr, 3) && !mesh_create(&mesh, positions, 0), "mesh_create rejects missing data");

    unsigned char center[4], corner[4];
    if (good) {
        draw_and_probe(&gl, good, &mesh, center, corner);
        blitz_check(gl_test_pixel_is(center, 255, 128, 51), "the middle of the triangle is orange");
        blitz_check(gl_test_pixel_is(corner, 0, 0, 255), "outside the triangle the background (blue) is untouched");
    }
    unsigned int green = shader_create_program(kVertex, frag_green, err, sizeof(err));
    if (green) {
        draw_and_probe(&gl, green, &mesh, center, corner);
        blitz_check(gl_test_pixel_is(center, 0, 255, 0), "a different shader gives a different colour");
    }

    // ---- Shader struct (loads from FILES; needs file_read_text and shader_reload) -----------------
    const char* vs_path = "blitz_gl_test_vs.glsl";
    const char* fs_path = "blitz_gl_test_fs.glsl";
    write_text(vs_path, kVertex);
    write_text(fs_path, frag_orange);

    Shader shader;
    blitz_check(shader_load(&shader, vs_path, fs_path), "shader_load: loads a shader from two files");
    blitz_check(shader.program != 0 && shader.error[0] == '\0', "shader_load: program set, no error");
    const unsigned int first_program = shader.program;
    if (shader.program) {
        draw_and_probe(&gl, shader.program, &mesh, center, corner);
        blitz_check(gl_test_pixel_is(center, 255, 128, 51), "file shader draws orange");
    }

    // The important rule (decision D-0004): a failed reload must NOT break what already works.
    write_text(fs_path, "#version 450 core\nout vec4 c;\nvoid main() { c = vec4(0.0, 1.0, 0.0, 1.0) }\n");   // typo
    blitz_check(!shader_reload(&shader), "reload with a typo returns false");
    blitz_check(shader.program == first_program && glIsProgram(first_program) == GL_TRUE,
                "failed reload KEEPS the old working program");
    blitz_check(shader.error[0] != '\0', "failed reload stores an error message");
    blitz_check(std::strncmp(shader.error, "Fragment shader failed to compile", 33) == 0,
                "the stored message says the FRAGMENT shader failed to COMPILE (not 'link')");
    if (shader.program) {
        draw_and_probe(&gl, shader.program, &mesh, center, corner);
        blitz_check(gl_test_pixel_is(center, 255, 128, 51), "after a failed reload it still draws the old colour");
    }

    write_text(fs_path, frag_green);   // fixed, and a new colour
    blitz_check(shader_reload(&shader), "reload after fixing the file returns true");
    blitz_check(shader.error[0] == '\0', "successful reload clears the error");
    blitz_check(shader.program != 0 && shader.program != first_program, "reload creates a new program");
    blitz_check(glIsProgram(first_program) == GL_FALSE, "the OLD program was deleted (no GPU leak)");
    if (shader.program) {
        draw_and_probe(&gl, shader.program, &mesh, center, corner);
        blitz_check(gl_test_pixel_is(center, 0, 255, 0), "live edit: the new colour appears");
    }

    Shader missing;
    blitz_check(!shader_load(&missing, "no_such_file.vert.glsl", "no_such_file.frag.glsl") && missing.program == 0 &&
                    missing.error[0] != '\0',
                "a missing file fails cleanly with a message");
    blitz_check(std::strstr(missing.error, "no_such_file.vert.glsl") != nullptr,
                "...and the message names the file that could not be read");

    // ---- depth: the near triangle wins even when the far one is drawn last -------------------------
    renderer_set_defaults();
    const float near_tri[9] = {-0.5f, -0.5f, -0.5f, 0.5f, -0.5f, -0.5f, 0.0f, 0.5f, -0.5f};
    const float far_tri[9] = {-0.5f, -0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.0f, 0.5f, 0.5f};
    Mesh near_mesh, far_mesh;
    blitz_check(mesh_create(&near_mesh, near_tri, 3) && mesh_create(&far_mesh, far_tri, 3), "depth test meshes are created");
    if (good && green) {
        gl_test_clear(&gl, 0.0f, 0.0f, 1.0f);
        glUseProgram(good);    // orange, near
        mesh_draw(&near_mesh);
        glUseProgram(green);   // green, far
        mesh_draw(&far_mesh);
        gl_test_read_pixel(&gl, gl.width / 2, gl.height / 2, center);
        glUseProgram(0);
        blitz_check(gl_test_pixel_is(center, 255, 128, 51), "the near triangle hides the far one drawn after it");
    }
    mesh_destroy(&near_mesh);
    mesh_destroy(&far_mesh);

    // ---- clean up, and check the driver never complained ------------------------------------------
    shader_destroy(&shader);
    blitz_check(shader.program == 0 && shader.error[0] == '\0', "shader_destroy clears the struct");
    shader_destroy_program(good);
    shader_destroy_program(green);
    shader_destroy_program(0);   // must be harmless
    mesh_destroy(&mesh);
    blitz_check(mesh.vao == 0 && mesh.vbo == 0 && mesh.vertex_count == 0, "mesh_destroy clears the struct");
    std::remove(vs_path);
    std::remove(fs_path);

    blitz_check(gl_test_error_count() == 0, "the driver reported no OpenGL errors during the whole test");
    gl_test_end(&gl);
    return blitz_finish();
}
