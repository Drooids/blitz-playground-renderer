# camera: orbit and fly cameras

Files: `engine/camera/camera.h`, `camera.cpp` (the module); `sandbox/camera_controls.h`, `.cpp` (input and panel, app side)
Status: **working** as maths and fully tested. It appears on screen once step 5 (matrices to the shader) is done.

## Purpose

Works out where the camera is and what it sees, and produces the two matrices the GPU needs: the **view** matrix and the
**projection** matrix. It does NOT read the keyboard or mouse and knows nothing about SDL or OpenGL, so all of it is
unit tested. It does not draw anything.

## How it works

**Yaw and pitch.** Two angles say where the camera looks:

    yaw    turn left/right around the up axis.  0 = looking down -z.  Positive = turn left.
    pitch  look up/down.  0 = level.  Positive = up.  Limited to +-89 degrees.

From them we get the direction the camera faces (`camera_forward`) and which way is right (`camera_right`). The pitch limit
stops the camera flipping upside down and keeps `look_at` (which needs "up" not parallel to the view direction) safe.

**Two modes.** They share yaw and pitch and differ in what stays fixed:

- **Orbit:** a *target* point stays fixed and the eye circles it at `distance`. Turning the camera swings the eye around
  the target, like turning a model in your hand. The eye is *derived*: `target - forward * distance`.
- **Fly:** the *eye* is fixed (until you move it) and turning rotates the view on the spot, like turning your head.
  `camera_fly_move` slides the eye along forward, right, or the world up axis.

**Switching modes does not make the view jump.** Orbit to fly keeps the eye where it is. Fly to orbit picks a target
`distance` units straight ahead. Tests check the view matrix is identical before and after.

**View matrix.** `mat4_look_at(eye, eye + forward, up)`. The camera never moves in the GPU's world: the world moves the opposite way
so the camera sits at the origin looking down -z (see the journey of a point in [math.md](math.md)).

**Projection.** Perspective (far things smaller) or orthographic (no shrinking). For orthographic, `ortho_height` says how many
world units fit vertically and the width follows from the window's aspect ratio. Zoom in orthographic mode changes
`ortho_height`, because moving away makes no difference to size.

**The 2D playground view.** `camera_set_2d_view`: orthographic, orbit, yaw = pitch = 0, so the camera looks straight down -z.
Objects kept at z = 0 then behave like a flat 2D scene.

## API

| Function / type | What it does |
| --- | --- |
| `Camera` | Plain struct: mode, yaw, pitch, target, distance, position, projection settings (defaults: orbit, 5 units out, 60 degree perspective) |
| `camera_forward`, `camera_right`, `camera_position` | Unit direction it faces, horizontal unit "right", where the eye is |
| `camera_rotate(c, d_yaw, d_pitch)` | Turn by radians; pitch clamps, yaw wraps, any value is safe |
| `camera_zoom(c, amount)` | Orbit: change distance. Fly: move forward. Orthographic: change visible height |
| `camera_fly_move(c, right, up, forward, speed, dt)` | Fly mode only: move by input amounts (about -1..1) for `dt` seconds |
| `camera_set_mode`, `camera_set_2d_view` | Change mode keeping the view; the 2D view |
| `camera_view_matrix`, `camera_projection_matrix(c, aspect)` | The two matrices (a zero, negative or NaN aspect counts as 1) |

## Design decisions

[D-0010](../decisions/0010-camera-conventions.md): conventions, one struct with two modes, no input inside the module.

## Known limits

- No roll, smoothing or inertia, and no panning (you can set `target` yourself).
- No collision: the fly camera passes through everything.
- `z_near` must be greater than 0 and less than `z_far`; this is not validated.
- The GUI panel edits fields directly (`distance`, `fov_y`, ...). Only the functions keep the invariants (pitch range, positive distance), so the panel limits its sliders to safe ranges.
- One camera at a time; no camera stack or blending.

## Changing this module

- The sign conventions (which way yaw turns, which way drag moves the view) are repeated in `sandbox/camera_controls.cpp`. Change one, check the other, and run `test_camera`.
- The view matrix depends on `mat4_look_at` and the projection on `mat4_perspective` / `mat4_ortho`. If those change, `test_camera` will show it.
- When matrices go to the GPU (step 5), upload `camera_view_matrix` and `camera_projection_matrix` once per frame, and compute `aspect` from the framebuffer size each frame (it changes when the window is resized).
- If the picture looks mirrored or upside down, suspect the handedness, not the camera: check `camera_right` against the math conventions first.

## Tests

`test_camera` (unit, 46 checks): default directions and handedness, yaw and pitch directions, forward always length 1 and right always
horizontal and perpendicular, orbit distance kept while rotating and the target staying straight ahead, pitch clamped (and the view matrix finite at the
limit), yaw wrapping, orbit zoom limits, fly movement along forward/right/world-up and proportional to time, fly doing nothing
in orbit mode, mode switching keeping the view both ways, projection choice, a bad aspect, orthographic edges and zoom, the 2D view, and
1000 rough rotations and zooms never producing NaN.
Not covered automatically: the keyboard and mouse mapping in `camera_controls.cpp` (see the manual checklist in [testing.md](../testing.md)).

## Using it in the sandbox (five small edits to `sandbox/main.cpp`)

1. `#include "camera_controls.h"` with the other includes.
2. Before the main loop: `Camera camera;` and `CameraControls camera_controls;`
3. In the event loop, after `gui_process_event(&e);`: `camera_controls_handle_event(&camera_controls, &e);`
4. After `window_update_size(&window);`: `camera_controls_update(&camera, &camera_controls, dt, gui_wants_mouse(), gui_wants_keyboard());`
5. In the panel, after the Wireframe checkbox: `camera_controls_panel(&camera, &camera_controls);`

The panel shows the mode, projection and both matrices, and they change as you drag with the right mouse button. The triangle does not
move yet: that happens when you do step 5 and send the matrices to the shader.
