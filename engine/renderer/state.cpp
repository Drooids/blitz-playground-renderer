// state.cpp - see state.h.
#include "renderer/state.h"

#include <glad/gl.h>

void renderer_set_defaults() {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
}
