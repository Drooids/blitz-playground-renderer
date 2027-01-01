# Getting started

## What you need

- Windows 10/11, **Visual Studio 2022 or 2026** with the *Desktop development with C++* workload
  (it includes CMake and Ninja), and Git.
- An internet connection the first time: CMake downloads SDL3, Dear ImGui and GLM.

> **Status:** this scaffold was built and tested on Linux (without a display). The Windows
> presets are written but **have not been run on Windows yet**. If something fails on your
> machine, that is the first place to look - and a fix to the presets is welcome.

## Option A - Visual Studio (easiest)

1. `File > Open > Folder...` and select the `blitz` folder.
2. Visual Studio finds `CMakePresets.json` and configures the project (watch the Output window).
3. In the toolbar pick the configuration **Windows MSVC Debug**, and the startup item **sandbox.exe**.
4. Press F5.

## Option B - command line

Open **x64 Native Tools Command Prompt for VS 2022** (so the compiler is on the PATH), then:

    cmake --preset windows-debug
    cmake --build --preset windows-debug
    ctest --preset windows-debug
    build\windows-debug\sandbox\sandbox.exe

## Option C - a normal Visual Studio solution (.sln), from the command line

Pick the preset matching your Visual Studio. The 2026 generator needs a recent CMake
(the standalone CMake 4.5.2 from cmake.org knows it):

    cmake --preset vs2026
    cmake --build --preset vs2026-debug

(use `vs2022` and `vs2022-debug` for Visual Studio 2022), then open `build\vs2026\blitz.sln`.

## Option D - the CMake GUI

Use this if you prefer the CMake window. Presets are meant for the other options, so leave
**Preset** on `<custom>` here.

1. **Where is the source code:** click *Browse Source...* and pick the `blitz` folder, the one that
   directly contains `CMakeLists.txt`. (If this box is empty CMake tries its own install folder and
   fails with *"source directory ... does not appear to contain CMakeLists.txt"*.)
2. **Where to build the binaries:** a *new* folder, for example `blitz\build\vs`. Not the source folder itself.
3. Press **Configure**, choose your Visual Studio version and platform **x64**, then press **Generate**.
4. Press **Open Project**. In Visual Studio right-click `sandbox`, choose *Set as Startup Project*,
   pick *Debug*, then build and run.

## What you should see

- The **first build takes a few minutes**: it compiles SDL3 from source. Later builds are fast.
- `sandbox` opens a dark window with a panel called *Blitz* (frame time, a colour picker, a checkbox
  that opens ImGui's demo window). The console prints the OpenGL version and your graphics card.
- `ctest` reports **`math` Failed, 0 / 18 passed**. This is on purpose: the math library is
  empty stubs and you will write it. See [modules/math.md](modules/math.md).

## Running the tests

    ctest --preset windows-debug --output-on-failure

- `-L unit` runs only the fast tests that need nothing special; `-L gl` runs the ones that need OpenGL (hidden window).
- `-R math` runs tests whose name contains "math".
- The three math/file tests may be red until you write or fix the code they check. Details: [testing.md](testing.md).

## Sanitizers (bug catchers)

`cmake --preset windows-debug-asan` builds with AddressSanitizer, which catches memory mistakes
(reading past the end of an array, using freed memory). MSVC has no UBSan; for UBSan use Clang or Linux.

## Linux (not officially supported yet)

Presets `linux-debug` and `linux-debug-sanitize` exist for development only. SDL3 needs its
Linux build dependencies first: https://wiki.libsdl.org/SDL3/README-linux#build-dependencies

## Troubleshooting

| Problem | Try |
| --- | --- |
| `cl` not found | Use the x64 Native Tools prompt, or open the folder from inside Visual Studio. |
| *source directory ... does not appear to contain CMakeLists.txt* | In the CMake GUI the source box is empty or wrong. Set it to the `blitz` folder (Option D). |
| *Could not create named generator Visual Studio 17 2022* | You have a different Visual Studio. Use `vs2026`, or pick your version in the CMake GUI. |
| Configure fails while downloading | Check your connection/proxy; delete `build/` and retry. |
| Window opens then closes with an error about OpenGL 4.5 | Update your graphics driver. |
