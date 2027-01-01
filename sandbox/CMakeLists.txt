add_executable(sandbox main.cpp camera_controls.cpp)
target_link_libraries(sandbox PRIVATE blitz_core blitz_gui blitz_math blitz_renderer blitz_camera)
blitz_set_warnings(sandbox)

# While developing, shaders are read straight from the source folder, so you can
# edit a .glsl file in your editor and see the change without copying anything
# (this is what makes shader hot reload simple). A shipped game will use a copy next to the exe.
target_compile_definitions(sandbox PRIVATE BLITZ_SHADER_DIR="${PROJECT_SOURCE_DIR}/shaders")
