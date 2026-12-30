# Unit tests. `ctest` (or the Test Explorer in Visual Studio) runs them.
# The math tests compare OUR math against GLM, so they only exist here, not in the engine.
add_executable(test_math test_math.cpp)
target_link_libraries(test_math PRIVATE blitz_math glm::glm)
blitz_set_warnings(test_math)
add_test(NAME math COMMAND test_math)
