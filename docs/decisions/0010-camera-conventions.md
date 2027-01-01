# D-0010 Camera conventions: yaw/pitch, one struct with two modes, no input inside
Status: Accepted
Date: 2026-12-31

## Context
The sandbox needs an orbit camera (to inspect shapes), a fly camera (to move around) and an orthographic "2D" view. The camera must be testable without a GPU and must not pull SDL into the engine's lower layers.

## Decision
- **Orientation as yaw and pitch** (radians, right-handed: yaw 0 looks down -z, positive yaw turns left, positive pitch looks up). Pitch is clamped to +-89 degrees.
- **One `Camera` struct with a mode** (orbit or fly), sharing the same orientation. Switching modes keeps the view unchanged.
- **Orthographic is a flag**, not a second camera type, so the same camera can switch projection.
- **The module has no input.** It depends on `math` only. The app (`sandbox/camera_controls.*`) turns keys and mouse into calls.

## Alternatives
- **Quaternion orientation:** avoids gimbal lock but gives full roll we do not want, and is harder to learn first. The pitch clamp removes the only problem yaw/pitch has here.
- **Separate `OrbitCamera` and `FlyCamera` structs:** duplicate code, and switching between them loses the view.
- **Input inside the camera module:** simple to use, but it would make the camera depend on SDL and impossible to unit test.

## Consequences
The whole camera is unit tested (`test_camera`). There is no roll. A future camera that needs roll or arbitrary orientation would be a new module or a decision that supersedes this one. The control mapping lives in the app and is checked by the manual checklist only.
