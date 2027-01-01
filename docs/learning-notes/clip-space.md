# Clip space: what OpenGL does with no matrices

Written from the notes that were in `math.h`, corrected and moved here (the header keeps a short version).

## With no matrices at all

The step 2 triangle used no matrices: the vertex shader did `gl_Position = vec4(a_position, 1.0)`. OpenGL still drew it,
because it keeps everything inside a fixed box and throws the rest away:

    x from -1 (left)   to +1 (right)
    y from -1 (bottom) to +1 (top)
    z from -1 (NEAR)   to +1 (FAR)      <- this is depth, not "screen position"

(Strictly, the box is [-w, +w] on each axis, and the GPU divides by w afterwards. With w = 1 that is the same thing.)
Anything outside is **clipped**. Try it: put a vertex at z = 0.9, then z = 1.1, and see the triangle disappear.
In this raw space there is no camera. It is as if the camera were fixed in place looking at the box, and the only way to
"move the camera" is to move the objects the opposite way.

## The handedness flip (the part that is easy to get wrong)

In that raw box, depth **grows** with distance: -1 is near, +1 is far. So if you stand at the origin and look into the
box, you look towards **+z**. That is a *left-handed* system.

Our world and camera maths are *right-handed*: the camera looks down **-z**, and a farther object has a more negative z.

The projection matrix bridges the two. That is why `mat4_perspective` has a `-1` in its last row (it copies `-z` into `w`),
and why `mat4_ortho` has a negative `sz`. The test "perspective: near plane -> depth -1" in `test_math_properties`
checks exactly this flip.

## The full chain

    gl_Position = P * V * M * vec4(a_position, 1.0)

- **M** (model): places the object in the world.
- **V** (view, `mat4_look_at`): moves the whole world the opposite way to the camera, so the camera sits at the origin looking down -z.
  "Moving the camera" and "moving the world the other way" are the same thing.
- **P** (projection): squeezes what the camera sees into the clip box, flipping z as described above.

With only `V * M` (no P) you are back in the raw box, and the camera's "view volume" is just that cube.

## Check yourself

1. Why does a point 10 units in front of the camera have a view-space z of **-10**, but a clip-space depth between -1 and +1?
2. What would you see if `mat4_perspective` forgot its `-1` in the last row?
3. In `camera.md`, why does the camera use `look_at(eye, eye + forward, up)` instead of storing a "target" in fly mode?
