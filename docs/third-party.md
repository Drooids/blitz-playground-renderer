# Third-party libraries

| Library | Version | Used for | How we get it | License |
| --- | --- | --- | --- | --- |
| SDL3 | release-3.4.22 | Window, OpenGL context, input | CMake downloads it (`cmake/Dependencies.cmake`), built static | zlib |
| Dear ImGui | v1.93.1 | Debug GUI | CMake downloads it | MIT |
| glad | generated, GL 4.5 core | Loads the OpenGL functions | Kept in `third_party/glad/` | see generated headers |
| stb_image | v2.34 | Loading image files (stage 2) | Kept in `third_party/stb/` | public domain / MIT |
| GLM | 1.0.3 | **Tests only**: the answer key for our own math | CMake downloads it | MIT |

Because the product may be commercial, keep this table up to date when you add or upgrade a library,
and check each license before shipping.

## Updating a library

Change its `GIT_TAG` in `cmake/Dependencies.cmake`, rebuild from scratch, run the tests and the sandbox.
For glad: see `third_party/glad/README.md`.

## Why these choices

- **SDL3 over GLFW:** one library for window, input and (later) audio and gamepads.
- **glad over GLEW:** generated for exactly OpenGL 4.5 core, compiled into our program, no DLL to ship.
- **stb_image over SDL_image:** one header file, nothing to link.
- **GLM only in tests:** we are writing our own math to learn it; GLM tells us if we got it right.
