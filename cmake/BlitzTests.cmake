# =============================================================================
# blitz_add_test(<name> [GL] SOURCES <files...> LIBS <libraries...>)
#
# One line per test program. It builds the program, registers it with CTest, and:
#   * gives it the engine's warnings,
#   * lets tests #include "blitz_test.h" and "gl_test.h" from the tests/ folder,
#   * labels it "unit" (needs nothing special) or "gl" (needs an OpenGL context),
#   * treats exit code 77 as "skipped" rather than "failed".
#
# Run only some:   ctest -L unit      ctest -L gl      ctest -R math
# =============================================================================
function(blitz_add_test name)
  cmake_parse_arguments(T "GL;TODO" "" "SOURCES;LIBS" ${ARGN})
  add_executable(${name} ${T_SOURCES})
  target_include_directories(${name} PRIVATE ${PROJECT_SOURCE_DIR}/tests)
  target_link_libraries(${name} PRIVATE ${T_LIBS})
  blitz_set_warnings(${name})
  add_test(NAME ${name} COMMAND ${name} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  if(T_GL)
    set(label gl)
  else()
    set(label unit)
  endif()
  if(T_TODO)
    list(APPEND label todo)   # unfinished task for Dren: `ctest -LE todo` leaves it out
  endif()
  set_tests_properties(${name} PROPERTIES SKIP_RETURN_CODE 77 LABELS "${label}")
  if(BLITZ_SANITIZE AND NOT MSVC)
    # Tell LeakSanitizer to ignore the known third-party start-up allocation (see lsan.supp).
    set_tests_properties(${name} PROPERTIES
      ENVIRONMENT "LSAN_OPTIONS=suppressions=${PROJECT_SOURCE_DIR}/tests/lsan.supp")
  endif()
endfunction()
