# All tests. Run with `ctest` (or Test Explorer in Visual Studio). See docs/testing.md.
include(${PROJECT_SOURCE_DIR}/cmake/BlitzTests.cmake)

# ---- unit tests: no GPU needed ------------------------------------------------------
# math, checked against GLM (the answer key; GLM exists only in tests)
blitz_add_test(test_math SOURCES test_math.cpp LIBS blitz_math glm::glm)
# math, checked against known facts (a rotation keeps lengths, near plane maps to -1, ...)
blitz_add_test(test_math_properties SOURCES test_math_properties.cpp LIBS blitz_math)
# camera: orbit/fly maths, projection choice, mode switching
blitz_add_test(test_camera SOURCES test_camera.cpp LIBS blitz_camera)
# file reading
blitz_add_test(test_file SOURCES test_file.cpp LIBS blitz_core)

# ---- GL tests: need an OpenGL 4.5 context (a hidden window; software GL on a server) -----
blitz_add_test(test_renderer_gl GL SOURCES test_renderer_gl.cpp LIBS blitz_renderer)

# ---- architecture rule: modules may only include headers from the layers below them --------
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
  add_test(NAME dependency_rules
           COMMAND ${Python3_EXECUTABLE} ${PROJECT_SOURCE_DIR}/tools/check_deps.py ${PROJECT_SOURCE_DIR})
  set_tests_properties(dependency_rules PROPERTIES LABELS unit)
endif()
