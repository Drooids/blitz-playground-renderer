// Task 1.9: a model matrix sent to the shader must move the shape on screen.
#include "blitz_test.h"
#include "gl_test.h"
#include "renderer/mesh.h"
#include "renderer/shader.h"

int main() {
    GlTest gl;
    if (!gl_test_begin(&gl, 64, 64)) return blitz_skip("no OpenGL 4.5 context available here");

    Shader shader;
    blitz_check(shader_load(&shader, BLITZ_SHADER_DIR "/vertex_color.vert.glsl",
                            BLITZ_SHADER_DIR "/vertex_color.frag.glsl"), "the shader loads");
    MeshData data;
    geom_plane(&data, 0.4f, 0.4f, 0.0f);
    Mesh mesh;
    blitz_check(mesh_create_from_data(&mesh, &data), "the mesh is created");

    // Stand the floor piece upright (facing the viewer), then move it to the right half.
    const Mat4 model = mat4_mul(mat4_translate(Vec3{0.5f, 0.0f, 0.0f}), mat4_rotate_x(1.5707963f));
    const Mat4 identity = mat4_identity();
    gl_test_clear(&gl, 0.0f, 0.0f, 1.0f);
    glUseProgram(shader.program);
    shader_set_mat4(shader.program, "u_model", model.m);
    shader_set_mat4(shader.program, "u_view", identity.m);
    shader_set_mat4(shader.program, "u_projection", identity.m);
    mesh_draw(&mesh);

    unsigned char right[4], middle[4];
    gl_test_read_pixel(&gl, 48, 32, right);
    gl_test_read_pixel(&gl, 32, 32, middle);
    blitz_check(!gl_test_pixel_is(right, 0, 0, 255), "the shape appears where the matrix puts it");
    blitz_check(gl_test_pixel_is(middle, 0, 0, 255), "and no longer in the middle");

    glUseProgram(0);
    mesh_destroy(&mesh);
    shader_destroy(&shader);
    gl_test_end(&gl);
    return blitz_finish();
}
