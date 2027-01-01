# math: vectors and matrices

Files: `engine/math/math.h`, `math.cpp`, tests in `tests/test_math.cpp` - Status: **working**.

## Why we wrote it ourselves

Graphics is mostly the same few pieces of math applied millions of times. Writing them yourself is the
fastest way to really understand them. To make sure you did not make a silent mistake, the tests compare
every function against **GLM**, a well-known library. GLM is used *only* in the tests, never in the engine.

## How it was built (the exercise)

1. Run the tests (`ctest`). At the start all 18 `test_math` checks were red.
2. Pick the next function, read its comment in `math.h`, write it in `math.cpp`.
3. Run the tests again. A green test means the function matched GLM; a red one names the function.

Suggested order: Vec3 functions -> identity and multiply -> translate and scale -> rotations ->
`look_at` -> `perspective` and `ortho`.

## The ideas, in plain words

**Vector.** A list of numbers. `Vec3` is `(x, y, z)`. It can mean a *point* ("a place") or a *direction*
("which way, and how far").

**Dot product.** Takes two vectors and gives one number telling you how much they point the same way.
Lighting is built on it: a surface facing the light is bright, one at 90 degrees is dark.

**Cross product.** Takes two vectors and gives a third one perpendicular to both. Used to build coordinate axes.

**Matrix.** A grid of numbers that *does something* to a vector. A 4x4 matrix (`Mat4`) can move, rotate and
scale things, all in one multiplication. Why 4x4 for 3D? A fourth number `w` is added to every point
(set to 1) so that *moving* can be written as a multiplication too. You will see why when you write `translate`.

**Combining matrices.** Multiplying matrices gives a matrix that does both jobs. **Order matters**:
rotating then moving is not the same as moving then rotating. `mat4_mul(a, b)` applies `b` first.

**Column-major.** Our 16 floats are stored column by column, because OpenGL expects that. The number at
row `r`, column `c` is `m[c * 4 + r]`. Mixing this up is the classic "everything looks wrong" bug.

## The journey of a point

Every vertex of every shape goes through these spaces. Each arrow is one matrix:

    model space --(model matrix)--> world space --(view matrix)--> camera space
      --(projection matrix)--> clip space --(divide by w, automatic)--> screen

- **Model matrix:** places an object in the world (translate, rotate, scale).
- **View matrix** (`look_at`): the camera. Instead of moving the camera, we move the whole world the opposite way.
- **Projection matrix** (`perspective` or `ortho`): squeezes what the camera sees into a standard box.
  Perspective makes far things smaller. Orthographic keeps sizes (used for the 2D-style playground view).

## Conventions (so we agree with OpenGL and GLM)

Right-handed coordinates (x right, y up, z towards you), angles in radians, column-major storage,
`M * v` with the matrix on the left, clip-space depth from -1 to +1. Details at the top of `math.h`.

## Related: your TypeScript math lab

`playground-generic/ts` already has vectors and matrices. Use it to experiment quickly, then port the
idea here. If a result looks different in C++, the cause is almost always row-major vs column-major.

## Purpose

Vectors and 4x4 matrices for 3D graphics, written by hand to learn them. Pure maths: no OpenGL, no SDL, nothing from
other engine modules, so it can be tested anywhere.

## API

| Function | What it does |
| --- | --- |
| `vec3_add`, `vec3_sub`, `vec3_scale` | Component-wise arithmetic |
| `vec3_dot`, `vec3_cross` | Dot product (alignment), cross product (perpendicular vector) |
| `vec3_length`, `vec3_normalize` | Length; same direction with length 1 (zero vector stays zero) |
| `mat4_identity`, `mat4_mul`, `mat4_mul_vec4` | Do-nothing matrix; combine matrices (`a * b`: b first); transform a point or direction |
| `mat4_translate`, `mat4_scale`, `mat4_rotate_x/y/z` | Model transforms |
| `mat4_look_at` | The camera (view matrix) |
| `mat4_perspective`, `mat4_ortho` | Projections |

## Design decisions

[D-0003](../decisions/0003-own-math-checked-twice.md) own maths checked against GLM and against known facts,
[D-0006](../decisions/0006-normalize-zero-vector.md) normalising the zero vector.

## Known limits

- `float` only. No quaternions, matrix inverse or transpose, `Vec2`, or SIMD yet.
- `mat4_look_at`: `up` must not be parallel to the view direction (the result is not defined).
- `mat4_perspective` / `mat4_ortho`: `z_near` and `z_far` must differ, and `aspect`/`fov` must be positive.
- No input is validated. Garbage in, garbage out (documented per function in `math.h`).

## Changing this module

- The conventions (column-major, right-handed, `M * v`, clip depth -1..+1) are assumed by OpenGL and by every shader.
  Changing one changes the whole picture. They are listed at the top of `math.h`.
- When matrices reach the GPU (stage 1, step 5) they are uploaded as-is with `glUniformMatrix4fv(..., GL_FALSE, ...)`,
  because our layout already matches what OpenGL expects.
- If `test_math` fails but `test_math_properties` passes (or the reverse), the bug may be in the test setup: look at the
  difference in what each one asserts before changing the function.

## Tests

- `test_math` (unit): every function equals GLM's result on sample inputs (GLM is linked into tests only).
- `test_math_properties` (unit): known facts that need no reference library: rotations keep lengths, `x` cross `y` is `z`,
  the camera sends the eye to the origin, the near plane maps to -1 and the far plane to +1, an off-centre ortho box maps
  its corners to the +-1 cube, `mat4_mul` applies its right operand first, the zero vector stays zero.
- Not covered: `look_at` with a degenerate `up`; huge or tiny numbers.
