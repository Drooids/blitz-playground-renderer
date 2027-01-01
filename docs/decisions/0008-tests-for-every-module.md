# D-0008 Every module has tests; GPU code is tested headless
Status: Accepted
Date: 2026-12-31

## Context
As the engine grows, bugs get harder to find. Graphics code is especially hard: a mistake usually produces a black screen with no message.

## Decision
- Every module has automated tests, and no public function is without one. A bug fix starts with a failing test.
- Logic is kept apart from OpenGL calls so it can be unit tested.
- Code that calls OpenGL is tested with a real context (`tests/gl_test.h`): a hidden window, an off-screen framebuffer, pixel read-back, and a count of OpenGL errors. Without a desktop, Linux uses SDL's offscreen driver and Mesa software rendering.
- Tests that cannot run on a machine are **skipped**, never faked.
- Math is verified two independent ways (D-0003).

## Alternatives
- **Test only pure logic:** leaves the renderer, the riskiest part, unprotected.
- **Golden-image comparison from the start:** brittle across drivers; pixel probes are enough for now.

## Consequences
Tests need a context (a few tenths of a second). Pixel checks use a tolerance, since drivers round differently. A manual checklist remains for window and GUI behaviour, and the testing page lists what is not covered.
