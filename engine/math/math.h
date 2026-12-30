// math.h - our own small math library for 3D graphics.   >>> YOU WRITE THIS ONE <<<
//
// Every function below has a stub in math.cpp that returns zeros. The unit tests
// (tests/test_math.cpp) compare each function against GLM, a well-known math
// library, so the tests tell you whether yours is right. Red tests turning green
// one by one is the goal. Read docs/modules/math.md first.
//
// Conventions (these match OpenGL and GLM, which is what makes comparing possible):
//   * Right-handed coordinates: x points right, y points up, z points TOWARDS you.
//   * Angles are in RADIANS.
//   * Matrices are COLUMN-MAJOR: the 16 floats are stored one column after another,
//     so the element at (row r, column c) is m[c * 4 + r].
//   * Multiplying a matrix by a vector is  M * v  (matrix on the left).
//     mat4_mul(a, b) means "a * b": b is applied FIRST, then a.
//   * Clip space (what the projection produces) has depth from -1 to +1.
#pragma once

struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };
struct Mat4 { float m[16]; };

// ---- Vec3 ---------------------------------------------------------------------
Vec3  vec3_add(Vec3 a, Vec3 b);
Vec3  vec3_sub(Vec3 a, Vec3 b);
Vec3  vec3_scale(Vec3 v, float s);
// Dot product. Hint: it is the length of a times the length of b times the cosine of the
// angle between them. Positive = pointing the same way, 0 = at 90 degrees. Lighting uses it.
float vec3_dot(Vec3 a, Vec3 b);
// Cross product. Hint: the result is perpendicular to both inputs. Use it to build axes.
Vec3  vec3_cross(Vec3 a, Vec3 b);
float vec3_length(Vec3 v);
// Same direction, length 1. (What should you do for the zero vector? Decide, then document it.)
Vec3  vec3_normalize(Vec3 v);

// ---- Mat4 ---------------------------------------------------------------------
Mat4  mat4_identity();                 // does nothing when you multiply by it
Mat4  mat4_mul(Mat4 a, Mat4 b);        // a * b
Vec4  mat4_mul_vec4(Mat4 m, Vec4 v);   // M * v : moves a point/direction through the matrix

Mat4  mat4_translate(Vec3 t);          // moves things by t
Mat4  mat4_scale(Vec3 s);              // stretches things by s on each axis
Mat4  mat4_rotate_x(float radians);    // spins around the x axis
Mat4  mat4_rotate_y(float radians);
Mat4  mat4_rotate_z(float radians);

// Camera matrix ("view matrix"). Hint: the camera does not move, the WORLD moves
// the opposite way. Build three perpendicular axes for the camera from
// (eye, target, up) using normalize and cross, then think about what matrix
// brings the eye to the origin and lines those axes up with x, y, z.
Mat4  mat4_look_at(Vec3 eye, Vec3 target, Vec3 up);

// Perspective projection: far things look smaller. fov_y is the vertical field of
// view, aspect = width / height. z_near and z_far are the nearest/farthest distances
// you can see. (Names avoid "near"/"far", which are macros in windows.h.)
Mat4  mat4_perspective(float fov_y_radians, float aspect, float z_near, float z_far);

// Orthographic projection: no perspective, everything keeps its size. Hint: it only
// has to squeeze the box [left,right] x [bottom,top] x [-z_near,-z_far] into [-1,1] on each axis.
Mat4  mat4_ortho(float left, float right, float bottom, float top, float z_near, float z_far);
