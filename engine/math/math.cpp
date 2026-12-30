// math.cpp - STUBS. Replace each `return ...{};` with a real implementation.
// Every function currently returns zeros, so every test in tests/ fails until you write it.
// Suggested order: vec3 functions -> identity/mul -> translate/scale -> rotate
//                  -> look_at -> perspective/ortho.
#include "math/math.h"

// ---- Vec3 ---------------------------------------------------------------------
Vec3 vec3_add(Vec3, Vec3) { return Vec3{}; }          // TODO
Vec3 vec3_sub(Vec3, Vec3) { return Vec3{}; }          // TODO
Vec3 vec3_scale(Vec3, float) { return Vec3{}; }       // TODO
float vec3_dot(Vec3, Vec3) { return 0.0f; }           // TODO
Vec3 vec3_cross(Vec3, Vec3) { return Vec3{}; }        // TODO
float vec3_length(Vec3) { return 0.0f; }              // TODO
Vec3 vec3_normalize(Vec3) { return Vec3{}; }          // TODO

// ---- Mat4 ---------------------------------------------------------------------
Mat4 mat4_identity() { return Mat4{}; }                           // TODO
Mat4 mat4_mul(Mat4, Mat4) { return Mat4{}; }                      // TODO
Vec4 mat4_mul_vec4(Mat4, Vec4) { return Vec4{}; }                 // TODO
Mat4 mat4_translate(Vec3) { return Mat4{}; }                      // TODO
Mat4 mat4_scale(Vec3) { return Mat4{}; }                          // TODO
Mat4 mat4_rotate_x(float) { return Mat4{}; }                      // TODO
Mat4 mat4_rotate_y(float) { return Mat4{}; }                      // TODO
Mat4 mat4_rotate_z(float) { return Mat4{}; }                      // TODO
Mat4 mat4_look_at(Vec3, Vec3, Vec3) { return Mat4{}; }            // TODO
Mat4 mat4_perspective(float, float, float, float) { return Mat4{}; }              // TODO
Mat4 mat4_ortho(float, float, float, float, float, float) { return Mat4{}; }      // TODO
