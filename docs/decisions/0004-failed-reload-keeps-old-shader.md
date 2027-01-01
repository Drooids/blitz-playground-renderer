# D-0004 A failed shader reload keeps the old program
Status: Accepted
Date: 2026-12-29

## Context
Shaders are compiled by the driver while the program runs, so a typo in a `.glsl` file is a run-time event. We want to edit shaders while the app runs (stage 1, step 8).

## Decision
`shader_reload` builds a **new** program first. Only if it compiles and links does it replace the old one (and delete it). On failure the old program stays in `shader.program`, and the message goes into `shader.error` for the GUI.

## Alternatives
- **Delete first, then rebuild:** a typo would blank the screen and make iteration painful.
- **Crash or exit on error:** unacceptable in a tool meant for experimentation.

## Consequences
The screen never goes blank because of a typo. A shader can be in a state of "working, but the file on disk is broken", which is why the error text is kept separately from the program. Covered by `test_renderer_gl` (the program ID is unchanged, the old pixels still draw, and a later good reload deletes the old program).
