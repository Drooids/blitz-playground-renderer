// math.h - our own small math library for 3D graphics.
// Status: working. Checked by tests/test_math.cpp (against GLM) and tests/test_math_properties.cpp
// (against known facts). Read docs/modules/math.md for the ideas behind it.
//
// Conventions (these match OpenGL and GLM, which is what makes comparing possible):
//   * Right-handed coordinates: x points right, y points up, z points TOWARDS you.
//   * Angles are in RADIANS.
//   * Matrices are COLUMN-MAJOR: the 16 floats are stored one column after another,
//     so the element at (row r, column c) is m[c * 4 + r]:
//
//             col 0   col 1   col 2   col 3
//       row 0 [ m[0]   m[4]   m[8]    m[12] ]
//       row 1 [ m[1]   m[5]   m[9]    m[13] ]
//       row 2 [ m[2]   m[6]   m[10]   m[14] ]
//       row 3 [ m[3]   m[7]   m[11]   m[15] ]
//
//   * Multiplying a matrix by a vector is  M * v  (matrix on the left).
//     mat4_mul(a, b) means "a * b": b is applied FIRST, then a.
//   * Clip space (what the projection produces) has x, y and z each in [-1, +1]. Depth -1 is the NEAR
//     plane and +1 is the FAR plane, so depth grows with distance. Careful: VIEW space looks down -z
//     (right-handed) while raw clip space looks towards +z (left-handed). The projection matrices do
//     that flip for us. See docs/learning-notes/clip-space.md.
#pragma once

struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };
struct Mat4 { float m[16]; };

// ---- Vec3 ---------------------------------------------------------------------
Vec3  vec3_add(Vec3 a, Vec3 b);
Vec3  vec3_sub(Vec3 a, Vec3 b);
Vec3  vec3_scale(Vec3 v, float s);
// Dot product: the length of a times the length of b times the cosine of the angle between them.
// Positive = pointing the same way, 0 = at 90 degrees. Lighting uses it.
float vec3_dot(Vec3 a, Vec3 b);
// Cross product: the result is perpendicular to both inputs. Used to build coordinate axes.
Vec3  vec3_cross(Vec3 a, Vec3 b);
float vec3_length(Vec3 v);
// Same direction, length 1. The zero vector has no direction: it returns (0, 0, 0), not NaN (D-0006).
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

// Camera matrix ("view matrix"). The camera does not move: the WORLD moves the opposite way, so the eye
// sits at the origin looking down -z. Built from three perpendicular axes made from (eye, target, up).
// Precondition: `up` must not be parallel to the direction from eye to target.
Mat4  mat4_look_at(Vec3 eye, Vec3 target, Vec3 up);

// Perspective projection: far things look smaller. fov_y is the vertical field of
// view, aspect = width / height. z_near and z_far are the nearest/farthest distances
// you can see. (Names avoid "near"/"far", which are macros in windows.h.)
Mat4  mat4_perspective(float fov_y_radians, float aspect, float z_near, float z_far);

// Orthographic projection: no perspective, everything keeps its size. It squeezes the box
// [left,right] x [bottom,top] x [-z_near,-z_far] into [-1,1] on each axis.
Mat4  mat4_ortho(float left, float right, float bottom, float top, float z_near, float z_far);
