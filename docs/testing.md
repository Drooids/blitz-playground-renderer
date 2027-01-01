# Testing

Tests are how we know a module works today and still works after the next change. As the engine grows,
a failing test points at the broken module in seconds; without tests the same bug takes an evening.

## Three kinds of test

| Kind | Needs | Speed | Used for | Run with |
| --- | --- | --- | --- | --- |
| **Unit** | nothing | milliseconds | maths, file reading, parsing, later collision | `ctest -L unit` |
| **GL** | an OpenGL 4.5 context (hidden window) | well under a second | shaders, meshes, anything that draws | `ctest -L gl` |
| **Manual** | a person | minutes | window behaviour, the GUI | the checklist below |

Prefer the first, then the second. Manual checks are the last resort and must stay short.

**Design tip:** keep logic out of OpenGL calls. A camera that *computes* a matrix is a unit test; the code
that *uploads* the matrix is a GL test. Separate them and most of the engine can be tested without a GPU.

## Running tests

    ctest --preset windows-debug --output-on-failure      # everything (use your preset)
    ctest --preset windows-debug -L unit                  # only the fast ones
    ctest --preset windows-debug -R math                  # only tests whose name contains "math"
    build\windows-debug\tests\test_math.exe               # run one test program directly, see every PASS/FAIL line

In Visual Studio, *Test > Test Explorer* lists the same tests. A test that cannot run on this machine
(for example no OpenGL) shows as **skipped**, not failed.

## What exists

| Test program | Kind | What it proves |
| --- | --- | --- |
| `test_math` | unit | every `math.h` function matches **GLM** on sample inputs |
| `test_math_properties` | unit | the maths is *true*: rotations keep lengths, the near plane maps to depth -1, the camera moves the eye to the origin, ... |
| `test_camera` | unit | orbit and fly movement, mode switching keeps the view, pitch clamp, projections, the 2D view, never NaN |
| `test_file` | unit | `file_read_text` reads exactly the bytes, handles empty and missing files |
| `test_renderer_gl` | GL | shaders compile/link and report errors; a mesh draws the right pixels; a failed reload keeps the old shader; old programs are deleted |
| `dependency_rules` | unit | no module includes a module above it (`tools/check_deps.py`) |

## Writing a test

A test is a small program. Copy this shape:

    #include "blitz_test.h"
    #include "math/math.h"

    int main() {
        blitz_check(vec3_dot(Vec3{1,0,0}, Vec3{0,1,0}) == 0.0f, "perpendicular vectors have dot 0");
        blitz_near(vec3_length(Vec3{3,4,0}), 5.0f, "length of (3,4,0) is 5");
        return blitz_finish();     // prints "x / y passed" and returns the exit code
    }

Register it in `tests/CMakeLists.txt`, one line:

    blitz_add_test(test_vectors SOURCES test_vectors.cpp LIBS blitz_math)

Rules of thumb:

- **Name each check as a sentence of what must be true.** The failing line should explain itself.
- **One fact per check.** "normalize gives length 1" and "normalize keeps direction" are two checks.
- **Test facts, not implementation.** Prefer "the near plane maps to -1" over "element 10 equals ...".
- **Compare floats with a tolerance** (`blitz_near`), never with `==`.
- **A bug fix starts with a test that fails.** Then fix. Then the test stays forever.
- **Tests must not depend on each other** or on leftover files. Create what you need, delete it after.

## GL tests

`tests/gl_test.h` gives a test a real OpenGL context without opening a visible window:

    GlTest gl;
    if (!gl_test_begin(&gl, 64, 64)) return blitz_skip("no OpenGL 4.5 here");
    gl_test_clear(&gl, 0, 0, 1);                       // blue background
    /* ... draw something ... */
    unsigned char px[4];
    gl_test_read_pixel(&gl, 32, 32, px);               // read the middle pixel back
    blitz_check(gl_test_pixel_is(px, 255, 128, 51), "the triangle is orange");
    blitz_check(gl_test_error_count() == 0, "no OpenGL errors");
    gl_test_end(&gl);

- Reading pixels proves the *whole* chain worked, not only that functions returned.
- The harness counts real OpenGL errors reported by the driver. It ignores performance warnings and
  shader-compiler messages (a test that breaks a shader on purpose checks the info log instead).
- On Windows it uses your GPU with a hidden window. On a Linux machine without a desktop it uses SDL's offscreen
  driver with Mesa's software renderer, so the same tests run on a server or in CI.
- Pixel colours are compared with a tolerance of a few levels, because drivers round differently.
- OpenGL postpones deleting an object that is still bound, so unbind (`glUseProgram(0)`) before testing "was it deleted".

## Testing that the tests work

A test that cannot fail is worthless. When you write an important test, break the code on purpose once
(remove the draw call, flip a sign) and check the test goes red, then undo. This was done for the first tests:
removing `glDrawArrays`, making a failed reload destroy the old program, flipping a rotation sign, and adding an
upward `#include` were each caught by exactly the tests meant to catch them.

## Sanitizers

Debug builds can run under AddressSanitizer (memory errors, leaks) and UBSan (undefined behaviour):

    cmake --preset windows-debug-asan        (MSVC: ASan only; use Clang or Linux for UBSan)
    cmake --build --preset windows-debug-asan
    ctest --preset windows-debug-asan --output-on-failure

On Linux, LeakSanitizer ignores two known third-party start-up allocations (SDL's offscreen EGL driver and Mesa's
LLVM), listed in `tests/lsan.supp`. Only third-party items may ever be added there, never engine code.
(We checked it still catches a leak planted in engine code.)

## Manual checklist (what cannot be automated yet)

Run the sandbox and tick these after changing `core` or `gui`:

- [ ] The window opens, titled "Blitz sandbox", with the panel visible
- [ ] Resizing the window keeps the picture undistorted and the panel usable
- [ ] Closing the window exits cleanly (no error in the console)
- [ ] Right mouse drag turns the camera; dragging right turns the view right; the mouse wheel zooms
- [ ] Fly mode: W/A/S/D/Q/E move, Left Shift is faster; in orbit mode those keys do nothing
- [ ] Switching Orbit <-> Fly in the panel does not make the picture jump
- [ ] Dragging a GUI slider does not move the camera
- [ ] The *Wireframe* checkbox switches the triangle between filled and outline
- [ ] Reload button: a typo shows a red message and the old picture stays; fixing it and reloading updates the picture

## Not covered yet (honest list)

- `sandbox/camera_controls.cpp` (key and mouse mapping): manual checklist only.
- `window.cpp` itself: the sandbox is its test. The GL harness repeats its settings; keep them in step.
- The `gui` module has no logic of its own, so it only has the manual checklist.
- No image comparison ("golden images") yet. Pixel probes are enough until scenes get complex.
- No performance tests.
