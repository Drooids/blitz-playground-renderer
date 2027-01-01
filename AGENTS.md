# Blitz: guide for people and LLMs

A small 3D engine in C-style C++17 (SDL3, OpenGL 4.5, Dear ImGui). Goal: themed, renderable scenes first, then
Silent Hill-like games. This file is the entry point. Keep it short.

## Read only what the task needs

| Task | Read |
| --- | --- |
| Anything | this file, `docs/plan/README.md`, the current stage file |
| Change a module | `docs/modules/<name>.md`, its headers, the headers it includes, its tests |
| Add a module | `docs/architecture.md`, `docs/module-standard.md` |
| Ask why something is so | `docs/decisions/README.md` |

## Rules

* Plain structs and free functions (`module_verb`). No exceptions, RTTI, singletons or global state.
* Dependencies point down only (`tools/module_deps.txt`, checked by `ctest`).
* Headers are the contract: ownership, preconditions, failure behaviour.
* Tests and docs change in the same commit as the code.
* Do one stage task at a time. Do not build ahead of the current stage.
* Never commit build output, archives or editor swap files.

## Who writes what

About 70% is written by the AI and 30% by Dren. Tasks marked **Dren** in a stage file are left as
`TODO(dren, <task id>)` with a test and a visible placeholder. **The AI must not fill them in unless asked.**
See `docs/module-standard.md`.

## Build and test

Windows (Visual Studio):

    cmake --preset windows-debug
    cmake --build --preset windows-debug
    ctest --preset windows-debug --output-on-failure

Linux without a display (cloud sessions):

    pip install cmake ninja
    cmake -S . -B build -G Ninja -DBLITZ_SANITIZE=ON -DSDL_X11=OFF -DSDL_WAYLAND=OFF -DSDL_UNIX_CONSOLE_BUILD=ON
    cmake --build build
    ctest --test-dir build --output-on-failure

GL tests need Mesa there. A headless run does not prove that anything looks right: say so, and ask Dren to check.

## Finishing a task

Update the task status in the stage file, and the table in `docs/plan/README.md` if a stage changes state.
Report what is done, what is left, and what was not verified.
