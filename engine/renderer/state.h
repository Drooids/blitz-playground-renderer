// state.h - the fixed OpenGL state the renderer expects.
// Docs: docs/modules/renderer.md
#pragma once

// Turns on depth testing, so near surfaces hide far ones whatever the draw order.
// Precondition: a current OpenGL context. Call once after creating it.
// The target needs a depth buffer, cleared each frame.
void renderer_set_defaults();
