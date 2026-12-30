# Engine modules. Each module is a small static library.
# Headers are included like this:  #include "core/window.h"  (path starts at engine/)

# ---- core: window, OpenGL context, logging ----------------------------------
add_library(blitz_core STATIC core/window.cpp)
target_include_directories(blitz_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(blitz_core PUBLIC SDL3::SDL3 glad)
blitz_set_warnings(blitz_core)

# ---- math: our own Vec3/Vec4/Mat4 (you write this one, see docs/modules/math.md)
add_library(blitz_math STATIC math/math.cpp)
target_include_directories(blitz_math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
blitz_set_warnings(blitz_math)

# ---- gui: thin wrapper around Dear ImGui -------------------------------------
add_library(blitz_gui STATIC gui/gui.cpp)
target_link_libraries(blitz_gui PUBLIC blitz_core imgui)
blitz_set_warnings(blitz_gui)

# ---- renderer: planned for stage 1, no code yet (see docs/modules/renderer.md)
# When the first .cpp file arrives, add a blitz_renderer library here.
