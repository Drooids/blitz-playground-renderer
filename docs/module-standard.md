# Module standard

The rules every engine module follows, so any module can be understood, tested and changed without
reading the rest of the engine. The checklist at the end is how we decide a module is *done*.

## In one line

> A module has a small public header that says what it promises, tests that prove it, and a docs page that
> says why it is built that way and what to look at when changing it.

## 1. The header is the contract

The `.h` file is all another module is allowed to rely on. For every function it states:

- **What it does**, in one or two plain sentences.
- **Ownership:** who frees memory or GPU objects. ("The caller owns the returned buffer; free it with `X`.")
- **Preconditions:** what must be true before calling ("the OpenGL context must exist").
- **Failure behaviour:** what you get when it goes wrong (`nullptr`, `false`, an error buffer). Never silent.

Everything not needed by callers stays `static` in the `.cpp`. Compare `shader.h` and `file.h`: they are the model.

## 2. Style (C-style C++)

- Plain `struct`s for data, free functions named `module_verb` (`mesh_create`, `file_read_text`).
- No exceptions, no RTTI, no singletons, no global state. State lives in a struct the caller owns and passes in.
- Functions that can fail return `bool` / `nullptr` / an ID of 0, and say why through a log or an error buffer.
- Whoever creates something destroys it, with a matching function (`create`/`destroy`, `load`/`free`).
- Warnings on, none left unexplained. Debug builds run under sanitizers regularly.

## 3. Dependencies point down

See [architecture.md](architecture.md). A new `#include` of a module in a higher layer fails the
`dependency_rules` test. Fix the design, not the table.

## 4. Every module has tests

Rule: **no public function without a test, and no bug fix without a test that failed before the fix.**

For each public function, write at least:

| Kind | Example |
| --- | --- |
| a normal case | `mat4_translate` moves a point |
| an edge case | `vec3_normalize` of the zero vector |
| a failure case | `file_read_text` on a missing file returns `nullptr` |

Which kind of test depends on what the code touches (details in [testing.md](testing.md)):

- **Pure logic** (no GPU, no window): a unit test. Keep logic out of GPU code so it can be tested this way.
- **Calls OpenGL:** a GL test using `gl_test.h`: draw into a hidden framebuffer and check pixels and error counts.
- **Needs a person to look** (window behaviour, GUI): a short entry in the manual checklist. This is the last resort.

## 5. A docs page, with fixed headings

Copy `docs/modules/_template.md`. The headings are always the same, so you always know where to look:
**Purpose**, **How it works**, **API**, **Design decisions**, **Known limits**, **Changing this module**, **Tests**.
"Changing this module" matters most: it lists what else is affected and where to look first.

## 6. Decisions are written down

When there was a real choice (library A or B, approach X or Y), add a short note to `docs/decisions/`.
Future you will ask "why on earth is it like this?" and the answer will be there.

## 7. No hidden shortcuts

Anything temporary is marked `TEMP:` in the code and listed in the plan's TEMP list. Anything not handled
yet is listed under **Known limits** on the module's page, not left as a surprise.

## Definition of done (copy into the change description)

- [ ] Public header states purpose, ownership, preconditions and failure behaviour for each function
- [ ] Only includes allowed by `tools/module_deps.txt` (`dependency_rules` passes)
- [ ] Tests: normal, edge and failure case for each public function; regression test for each bug fixed
- [ ] `ctest` is green (and `ctest -L gl` where the module uses OpenGL)
- [ ] Builds without warnings; sanitizer build is clean (`ctest --preset ...-asan`)
- [ ] Docs page follows the template and matches the code
- [ ] Decision record added for any real choice
- [ ] Every shortcut marked `TEMP:` and listed in the plan
