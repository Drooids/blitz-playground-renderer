# D-0006 `vec3_normalize` of the zero vector returns zero
Status: Accepted
Date: 2026-12-31

## Context
Normalising divides by the length. For the zero vector that is 0/0, which gives NaN, and a NaN spreads silently through every later calculation until the screen goes blank.

## Decision
`vec3_normalize(0,0,0)` returns `(0,0,0)`. Covered by `test_math_properties`.

## Alternatives
- **Return NaN (the naive result):** hides the real cause far away from the bug.
- **Assert/abort:** would crash an engine over a case that can occur legitimately (a camera sitting exactly on its target).
- **Return an arbitrary unit vector:** invents data.

## Consequences
Callers can rely on a finite result. The zero vector is not a direction, so code that needs a real direction must check the length itself. `mat4_look_at` still has the precondition that `up` is not parallel to the view direction; that is documented on the module page, not fixed here.
