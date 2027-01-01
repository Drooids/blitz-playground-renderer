# D-0009 Module layers are checked by a script
Status: Accepted
Date: 2026-12-31

## Context
Rules written only in a document get broken one convenient `#include` at a time, and then nothing can be tested or replaced alone.

## Decision
`tools/module_deps.txt` lists which modules each module may include. `tools/check_deps.py` scans `engine/` and fails the `dependency_rules` test on any violation, and on any new folder not listed in the table.

## Alternatives
- **Separate include directories per module:** enforces it in CMake but makes every include path longer and error messages cryptic.
- **Review only:** does not scale.

## Consequences
Adding a module means adding a line to the table on purpose. The check only looks at `#include "module/..."` lines, which is how all engine headers are included. It needs Python; without it the test is simply not registered.
