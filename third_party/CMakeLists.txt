# Small libraries that live inside the repo (see docs/third-party.md).

# glad: the OpenGL "loader". The graphics driver contains the OpenGL functions;
# glad asks the driver for each one at start-up so we can call them.
# Generated for OpenGL 4.5 core, see third_party/glad/README.md.
add_library(glad STATIC glad/src/gl.c)
target_include_directories(glad SYSTEM PUBLIC glad/include)
target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})

# stb_image: loads PNG/JPG/BMP/TGA files into memory. Used from stage 2 (textures).
add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE stb)
