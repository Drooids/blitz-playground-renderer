// flat_color.frag.glsl - fragment shader: runs once per pixel the triangle covers and
// outputs that pixel's colour as (red, green, blue, alpha), each 0..1. Try changing it,
// then press "Reload shaders" in the sandbox.
#version 450 core

out vec4 frag_color;

void main() {
    frag_color = vec4(1.0, 0.5, 0.4, 1.0);
}
