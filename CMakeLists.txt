# =============================================================================
# Blitz Engine - top-level build file
#
# This file only wires things together. The real work happens in:
#   cmake/CompilerSettings.cmake  - warnings, sanitizers, C++ standard
#   cmake/Dependencies.cmake      - downloads SDL3, imgui (and GLM for tests)
#   third_party/                  - small libraries we keep inside the repo
#   engine/                       - the engine modules (core, math, gui, ...)
#   sandbox/                      - the app we run while learning
#   tests/                        - unit tests (our math checked against GLM)
# =============================================================================
cmake_minimum_required(VERSION 3.25)
project(blitz VERSION 0.1.0 LANGUAGES C CXX)

# ---- Options you can switch on the command line (-DNAME=ON/OFF) -------------
option(BLITZ_SANITIZE      "Build with AddressSanitizer (+ UBSan on Clang/GCC)" OFF)
option(BLITZ_BUILD_TESTS   "Build the unit tests (downloads GLM)"              ON)
option(BLITZ_BUILD_SANDBOX "Build the sandbox application"                      ON)

# Single-config generators (Ninja, Makefiles) need a default build type.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # lets editors (clangd, VS Code) see flags
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

include(cmake/CompilerSettings.cmake)   # must come BEFORE any target is created
include(cmake/Dependencies.cmake)

add_subdirectory(third_party)
add_subdirectory(engine)

if(BLITZ_BUILD_SANDBOX)
  add_subdirectory(sandbox)
endif()

if(BLITZ_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
