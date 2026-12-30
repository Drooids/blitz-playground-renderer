# math: vectors and matrices

Files: `engine/math/math.h`, `math.cpp`, tests in `tests/test_math.cpp` - Status: **stubs: you write this**.

## Why we write it ourselves

Graphics is mostly the same few pieces of math applied millions of times. Writing them yourself is the
fastest way to really understand them. To make sure you did not make a silent mistake, the tests compare
every function against **GLM**, a well-known library. GLM is used *only* in the tests, never in the engine.

## How to work

1. Run the tests (`ctest`). All 18 are red.
2. Pick the next function, read its comment in `math.h`, write it in `math.cpp`.
3. Run the tests again. When a test turns green, you got it. When it stays red, the test prints which
   function, so you know where to look.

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
