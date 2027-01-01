// flat_color.vert.glsl - vertex shader: runs once per vertex.
// Receives the position from the vertex buffer (attribute 0, set up in mesh.cpp) and says
// where it lands. gl_Position is a vec4; w = 1 for now (see docs/modules/math.md).
#version 450 core

layout(location = 0) in vec3 a_position;

void main() {
    gl_Position = vec4(a_position, 1.0);
}
