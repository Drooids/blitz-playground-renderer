# =============================================================================
# Compiler settings shared by every target.
# =============================================================================

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)           # stick to standard C++, no compiler extras

if(WIN32)
  # Stop windows.h from defining macros called min, max, near, far (they break code).
  add_compile_definitions(NOMINMAX WIN32_LEAN_AND_MEAN)
endif()
if(MSVC)
  add_compile_options(/utf-8)           # read source files as UTF-8
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS)   # allow plain fopen (MSVC calls it "unsafe")
endif()

# ---- Sanitizers --------------------------------------------------------------
# A sanitizer is a checker compiled into your program. It catches bugs such as
# reading memory you do not own (AddressSanitizer) or integer overflow and
# other "undefined behaviour" (UBSan). Slower, so only used for debug builds.
if(BLITZ_SANITIZE)
  if(MSVC)
    # MSVC only has AddressSanitizer (no UBSan). It conflicts with the /RTC1
    # run-time checks MSVC turns on in Debug, so we remove those.
    # NOTE: this branch has not been tested yet (written on Linux).
    string(REPLACE "/RTC1" "" CMAKE_C_FLAGS_DEBUG   "${CMAKE_C_FLAGS_DEBUG}")
    string(REPLACE "/RTC1" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
    add_compile_options(/fsanitize=address)
    add_link_options(/INCREMENTAL:NO)
  else()
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
  endif()
  message(STATUS "Blitz: sanitizers ON")
endif()

# ---- Warnings ----------------------------------------------------------------
# Warnings are the compiler telling you "this looks like a mistake".
# We turn them on for OUR code only, never for downloaded libraries.
function(blitz_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()
