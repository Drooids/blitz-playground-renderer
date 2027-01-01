# D-0003 Our own math, checked against GLM and against known facts
Status: Accepted
Date: 2026-12-29

## Context
The goal is to learn how the linear algebra behind graphics works. A library hides exactly that. But handwritten math has silent bugs: a wrong sign gives a black screen with no error.

## Decision
Write our own `Vec3`, `Vec4`, `Mat4` (plain structs, free functions, column-major, right-handed, as OpenGL expects). Check them two independent ways:
1. `test_math`: results equal **GLM** on sample inputs. GLM is linked only into tests.
2. `test_math_properties`: results satisfy facts we can verify on paper (rotation keeps length, near plane maps to -1, the camera sends the eye to the origin).

## Alternatives
- **Use GLM in the engine:** faster to start, teaches nothing.
- **Only compare with GLM:** would pass if we copied GLM's mistakes in the same way. The second kind of test breaks that.

## Consequences
The engine has no math dependency. We own performance (no SIMD yet) and missing features (no inverse, transpose or quaternions yet). Revisit after stage 3: keep our own or adopt GLM.
