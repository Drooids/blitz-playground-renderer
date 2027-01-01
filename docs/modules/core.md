# core: the window and the frame loop

Files: `engine/core/window.h`, `window.cpp`, `log.h`, `file.h`, `file.cpp` - Status: **working** (`file` arrived in stage 1, step 3).

## What it does

It opens a window and gets us ready to draw into it.

## The two things it creates

1. **A window.** The rectangle on your desktop. SDL3 does the operating-system part for us
   (Windows, Linux, ... all look the same to our code).
2. **An OpenGL context.** OpenGL is the language we use to talk to the graphics card (GPU).
   A context is the open "conversation" with it: every OpenGL command only works while one exists.
   We ask for version **4.5, core profile**: modern OpenGL only, without the old 1990s functions.

After that we call `gladLoadGL`. The OpenGL functions live inside your graphics driver, and glad
asks the driver for the address of each one so we can call them (`glClear`, `glDrawArrays`, ...).

## Plain structs, free functions

There is no `Window` class with hidden behaviour. `Window` is a struct holding a few values, and
`window_create(&window, ...)` and friends are ordinary functions. You can see all the data, and
the data is never hidden behind other code. This is the "C style" from the plan.

## One frame, step by step

A game is a loop. Each pass draws one picture (a *frame*):

1. **Input** - ask SDL for events (key pressed, mouse moved, window closed). Hand each one to the GUI
   and to `window_handle_event`.
2. **Time** - measure how long the last frame took.
3. **Draw the scene** - clear the screen, draw shapes.
4. **Draw the GUI** - on top of the scene.
5. **Swap** - we drew into a hidden image; swapping makes it the visible one. Without this you
   would see half-finished frames flicker.

`sandbox/main.cpp` is exactly this loop, with comments.

## Vsync

`SDL_GL_SetSwapInterval(1)` makes the swap wait for the monitor's refresh (e.g. 60 times a second),
so we do not waste power drawing frames nobody sees.

## The OpenGL debug callback

OpenGL normally fails silently: you call something wrong and you get a black screen. In debug
builds we register a function that OpenGL calls whenever it notices a mistake, and it prints the
message. This needs OpenGL 4.3+, which is one reason we ask for 4.5. If your screen is black, look
at the console first.

## Coming in stage 1

Replace the "measure last frame time" step with a **fixed timestep**: the game logic always advances
in equal slices (e.g. 1/60 s), however fast or slow drawing is. See `docs/engine-plan.md`.

## file: reading a text file

`file_read_text(path)` reads a whole file and returns it as one string; `file_free_text` gives the memory back.
We use it for shader source code. Three ideas worth knowing:

- **Ownership.** The function allocates (`malloc`), the caller must free. In C there is no automatic cleanup,
  so every function that returns memory must say who frees it.
- **Binary mode (`"rb"`).** Text mode on Windows rewrites line endings while reading. Reading in binary gives exactly
  the bytes in the file, on every platform.
- **The extra byte.** We allocate one byte more than the file size to hold the `'\0'` that ends a C string.

## Purpose

Everything the other modules need from the outside world: a window with an OpenGL context, reading files, and printing
messages. It knows nothing about shaders, meshes or maths. It does NOT draw anything.

## API

| Function / type | What it does |
| --- | --- |
| `Window`, `window_create`, `window_destroy` | Opens the window and an OpenGL 4.5 core context (debug output in Debug builds); returns `false` and logs on failure |
| `window_handle_event`, `window_update_size`, `window_swap` | Quit handling, the drawable size in pixels, showing the finished frame |
| `file_read_text`, `file_free_text` | Whole file into a NUL-terminated buffer (caller frees); `nullptr` on failure |
| `LOG_INFO`, `LOG_ERROR` | printf-style messages to stdout / stderr |

## Design decisions

[D-0001](../decisions/0001-sdl3-over-glfw.md) SDL3, [D-0002](../decisions/0002-glad-over-glew.md) glad,
[D-0005](../decisions/0005-opengl-45-windows-first.md) OpenGL 4.5 core. `Window` is a plain struct so all state is visible and nothing is hidden in a class.

## Known limits

- One window only; no fullscreen or monitor selection yet.
- `LOG_*` has no levels, timestamps or file output.
- `file_read_text` loads the whole file at once and refuses files over 1 GiB (it returns `nullptr`). A directory path also returns `nullptr`: on Linux `fopen` succeeds on a directory and `ftell` reports an absurd size, which the size limit catches. Fine for shaders.
- The OpenGL context is requested as 4.5 core and creation fails on older drivers (the error is logged).

## Changing this module

- The context settings in `window.cpp` are **repeated** in `tests/gl_test.h`. Change one, change the other.
- `LOG_*` and `file_*` are used by `renderer`; `Window` is used by `gui` and the sandbox. Run the whole test suite.
- If the window opens but the screen is black, check the console first: debug builds print OpenGL errors.

## Tests

- `test_file` (unit): normal file, CRLF preserved, empty file, missing file, freeing `nullptr`, a directory path.
- `gl_test.h` repeats the context setup, so every GL test also proves the settings are valid.
- `window.cpp` itself: [manual checklist](../testing.md#manual-checklist-what-cannot-be-automated-yet) (no automated test yet).
