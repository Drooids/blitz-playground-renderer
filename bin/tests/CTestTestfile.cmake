# CMake generated Testfile for 
# Source directory: C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests
# Build directory: C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test("math" "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/Debug/test_math.exe")
  set_tests_properties("math" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/Debug/test_math.exe" _BACKTRACE_TRIPLES "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;6;add_test;C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test("math" "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/Release/test_math.exe")
  set_tests_properties("math" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/Release/test_math.exe" _BACKTRACE_TRIPLES "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;6;add_test;C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test("math" "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/MinSizeRel/test_math.exe")
  set_tests_properties("math" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/MinSizeRel/test_math.exe" _BACKTRACE_TRIPLES "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;6;add_test;C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test("math" "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/RelWithDebInfo/test_math.exe")
  set_tests_properties("math" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/bin/tests/RelWithDebInfo/test_math.exe" _BACKTRACE_TRIPLES "C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;6;add_test;C:/Users/Guest/Downloads/blitz-engine-scaffold/blitz/tests/CMakeLists.txt;0;")
else()
  add_test("math" NOT_AVAILABLE)
endif()
