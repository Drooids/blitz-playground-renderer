# Engine modules. Each module is a small static library.
# Headers are included like this:  #include "core/window.h"  (path starts at engine/)

# ---- core: window, OpenGL context, logging ----------------------------------
add_library(blitz_core STATIC core/window.cpp core/file.cpp)
target_include_directories(blitz_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(blitz_core PUBLIC SDL3::SDL3 glad)
blitz_set_warnings(blitz_core)

# ---- math: our own Vec3/Vec4/Mat4 (you write this one, see docs/modules/math.md)
add_library(blitz_math STATIC math/math.cpp)
target_include_directories(blitz_math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
blitz_set_warnings(blitz_math)

# ---- geom: CPU mesh data and generators (no OpenGL)
add_library(blitz_geom STATIC geom/plane.cpp geom/box.cpp)
target_link_libraries(blitz_geom PUBLIC blitz_math)
blitz_set_warnings(blitz_geom)

# ---- camera: orbit / fly camera, view and projection matrices (pure maths, no SDL or OpenGL)
add_library(blitz_camera STATIC camera/camera.cpp)
target_link_libraries(blitz_camera PUBLIC blitz_math)
blitz_set_warnings(blitz_camera)

# ---- gui: thin wrapper around Dear ImGui -------------------------------------
add_library(blitz_gui STATIC gui/gui.cpp)
target_link_libraries(blitz_gui PUBLIC blitz_core imgui)
blitz_set_warnings(blitz_gui)

# ---- renderer: meshes and shaders (stage 1, see docs/modules/renderer.md) -----
add_library(blitz_renderer STATIC renderer/shader.cpp renderer/mesh.cpp renderer/state.cpp)
target_link_libraries(blitz_renderer PUBLIC blitz_core blitz_geom)   # blitz_core brings glad along
blitz_set_warnings(blitz_renderer)
