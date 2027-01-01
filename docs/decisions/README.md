# Decision records

A short note for every real choice: what we chose, what we rejected, and why. When code looks odd, the
answer should be here. Number them in order and never delete one: if a decision changes, add a new record
and mark the old one *Superseded by D-00NN*.

Template (keep each record under one screen):

    # D-00NN Title
    Status: Accepted | Superseded by D-00NN
    Date: YYYY-MM-DD

    ## Context      what problem or question
    ## Decision     what we chose
    ## Alternatives what we rejected, and why
    ## Consequences what gets easier, what gets harder, what to watch

## Index

| ID | Decision |
| --- | --- |
| [D-0001](0001-sdl3-over-glfw.md) | SDL3 for window and input |
| [D-0002](0002-glad-over-glew.md) | glad as the OpenGL loader |
| [D-0003](0003-own-math-checked-twice.md) | Our own math, checked against GLM and against known facts |
| [D-0004](0004-failed-reload-keeps-old-shader.md) | A failed shader reload keeps the old program |
| [D-0005](0005-opengl-45-windows-first.md) | OpenGL 4.5 core, Windows first |
| [D-0006](0006-normalize-zero-vector.md) | `vec3_normalize` of the zero vector returns zero |
| [D-0007](0007-learn-and-engine-tracks.md) | Two tracks: `learn/` and `engine/` |
| [D-0008](0008-tests-for-every-module.md) | Every module has tests; GPU code is tested headless |
| [D-0009](0009-layered-dependencies-checked-by-script.md) | Module layers are checked by a script |
| [D-0010](0010-camera-conventions.md) | Camera: yaw/pitch, one struct with two modes, no input inside |
| [D-0011](0011-work-split.md) | Work split between AI and Dren |
| [D-0012](0012-materials-are-data-themes.md) | Materials are data; themes change the look |
| [D-0013](0013-generators-as-libraries.md) | Generators are libraries in one workbench |
