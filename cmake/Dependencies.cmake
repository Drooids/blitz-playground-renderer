# =============================================================================
# Third-party libraries that are DOWNLOADED at configure time (FetchContent).
# Versions are pinned, so everyone builds exactly the same thing.
# To update a library: change its GIT_TAG, rebuild, run the tests.
#
# Libraries kept inside the repo instead (small, generated): see third_party/.
# =============================================================================
include(FetchContent)

# ---- SDL3: window, OpenGL context, keyboard/mouse input ----------------------
# We build it as a STATIC library, so there is no SDL3.dll to ship next to the exe.
set(SDL_SHARED       OFF CACHE BOOL "" FORCE)
set(SDL_STATIC       ON  CACHE BOOL "" FORCE)
set(SDL_TESTS        OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES     OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL      OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG        release-3.4.22
  GIT_SHALLOW    TRUE)

# ---- Dear ImGui: the debug GUI (sliders, dropdowns, ...) ----------------------
# ImGui has no CMake file of its own, so we only download it here and build a
# small library out of its source files below.
FetchContent_Declare(imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG        v1.93.1
  GIT_SHALLOW    TRUE)

FetchContent_MakeAvailable(SDL3 imgui)

add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp                    # the built-in example window
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp      # connects ImGui to SDL3 input
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)  # draws ImGui with OpenGL
# SYSTEM = "treat as someone else's code": no warnings from these headers.
target_include_directories(imgui SYSTEM PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3)

# ---- GLM: ONLY used by the unit tests, as the "answer key" for our own math ---
# GLM never gets linked into the engine itself.
if(BLITZ_BUILD_TESTS)
  set(GLM_BUILD_TESTS   OFF CACHE BOOL "" FORCE)
  set(GLM_BUILD_LIBRARY OFF CACHE BOOL "" FORCE)
  set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.3
    GIT_SHALLOW    TRUE)
  FetchContent_MakeAvailable(glm)
endif()
