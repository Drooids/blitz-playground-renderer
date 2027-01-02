// mesh.cpp - see mesh.h.
#include "renderer/mesh.h"

#include <glad/gl.h>

#include <cstddef>

#include "core/log.h"

bool mesh_create(Mesh* m, const float* positions, int vertex_count) {
    if (!positions || vertex_count <= 0) {
        LOG_ERROR("mesh_create: no vertex data");
        return false;
    }
    m->vertex_count = vertex_count;
    const GLsizei stride = 3 * sizeof(float);   // bytes from one vertex to the next (x, y, z)

    // PROVIDED: the buffer. Ask the GPU for a buffer and copy our floats into it.
    // GL_STATIC_DRAW = "we write it once and draw it many times".
    glCreateBuffers(1, &m->vbo);
    glNamedBufferData(m->vbo, static_cast<GLsizeiptr>(vertex_count) * stride, positions,
                      GL_STATIC_DRAW);

    // PROVIDED: the VAO, and "binding slot 0 reads from our buffer, starting at byte 0,
    // advancing `stride` bytes per vertex".
    glCreateVertexArrays(1, &m->vao);
    glVertexArrayVertexBuffer(m->vao, /*binding slot*/ 0, m->vbo, /*offset*/ 0, stride);

    // Describe attribute 0 (the position). Three calls, all on m->vao:
    //   1. glVertexArrayAttribFormat(vao, attribute 0, 3 components, GL_FLOAT, GL_FALSE, byte offset 0)
    //        -> "attribute 0 is made of 3 floats". (GL_FALSE: do not normalise.)
    //   2. glVertexArrayAttribBinding(vao, attribute 0, binding slot 0)
    //        -> "attribute 0 reads from binding slot 0 (the buffer set up above)".
    //   3. glEnableVertexArrayAttrib(vao, attribute 0)
    //        -> attributes are OFF by default. Forgetting this gives a black screen.
    // The vertex shader declares the same number: layout(location = 0) in vec3 a_position;
    // "attribute index" (here 0) must match it. Do not mix up the attribute index with the
    // binding slot: they are two different numbers that merely happen to both be 0 here.

    glVertexArrayAttribFormat(m->vao, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(m->vao, 0, 0);
    glEnableVertexArrayAttrib(m->vao, 0);

    return true;
}

bool mesh_create_from_data(Mesh* m, const MeshData* data) {
    if (!data || data->vertices.empty() || data->indices.empty()) {
        LOG_ERROR("mesh_create_from_data: no data");
        return false;
    }
    m->vertex_count = static_cast<int>(data->vertices.size());
    m->index_count = static_cast<int>(data->indices.size());

    glCreateBuffers(1, &m->vbo);
    glNamedBufferData(m->vbo, static_cast<GLsizeiptr>(data->vertices.size() * sizeof(Vertex)),
                      data->vertices.data(), GL_STATIC_DRAW);
    glCreateBuffers(1, &m->ebo);
    glNamedBufferData(m->ebo, static_cast<GLsizeiptr>(data->indices.size() * sizeof(uint32_t)),
                      data->indices.data(), GL_STATIC_DRAW);

    glCreateVertexArrays(1, &m->vao);
    glVertexArrayVertexBuffer(m->vao, 0, m->vbo, 0, sizeof(Vertex));
    glVertexArrayElementBuffer(m->vao, m->ebo);

    const int components[4] = {3, 3, 2, 3};
    const size_t offsets[4] = {offsetof(Vertex, position), offsetof(Vertex, normal), offsetof(Vertex, u),
                               offsetof(Vertex, color)};
    for (GLuint a = 0; a < 4; ++a) {
        glVertexArrayAttribFormat(m->vao, a, components[a], GL_FLOAT, GL_FALSE, static_cast<GLuint>(offsets[a]));
        glVertexArrayAttribBinding(m->vao, a, 0);
        glEnableVertexArrayAttrib(m->vao, a);
    }
    return true;
}

void mesh_draw(const Mesh* m) {
    // The draw call. Two lines:
    //   1. glBindVertexArray(m->vao)                          - "use these reading instructions"
    //   2. glDrawArrays(GL_TRIANGLES, first vertex 0, m->vertex_count)
    //        - "take vertices in groups of three, make triangles". This is what finally runs
    //          the vertex shader for every vertex and the fragment shader for every pixel.

    glBindVertexArray(m->vao);
    if (m->ebo) glDrawElements(GL_TRIANGLES, m->index_count, GL_UNSIGNED_INT, nullptr);
    else glDrawArrays(GL_TRIANGLES, 0, m->vertex_count);
}

void mesh_destroy(Mesh* m) {
    if (m->vao) glDeleteVertexArrays(1, &m->vao);
    if (m->vbo) glDeleteBuffers(1, &m->vbo);
    if (m->ebo) glDeleteBuffers(1, &m->ebo);
    m->ebo = 0;
    m->index_count = 0;
    m->vao = 0;
    m->vbo = 0;
    m->vertex_count = 0;
}
