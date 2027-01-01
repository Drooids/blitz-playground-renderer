# Module standard

> A module has a small public header that says what it promises, tests that prove it, and a page that
> explains the idea and the design.

## Code

* The header is the contract: for each function, what it does, who owns the result, preconditions, failure behaviour.
* Plain structs and free functions (`module_verb`). No exceptions, RTTI, singletons or global state.
* Whoever creates something destroys it (`create`/`destroy`).
* Includes only point down the layers ([architecture.md](architecture.md)).

## Page: `docs/modules/<name>.md`

Two sections, copied from [_template.md](modules/_template.md):

* **Concept:** plain language. What it is for and the ideas behind it.
* **Technical:** files, data layouts, ownership, invariants, decisions, known limits, what else a change affects, tests.

Do not copy function tables from the header. They drift.

## Core changes

A change that affects several modules (a data format, a convention, the frame loop, layering) gets a decision
record and an update to `architecture.md`.

## Tests

Every public function has a normal, an edge and a failure case where they exist. A bug fix starts with a failing test.
See [testing.md](testing.md).

## Tasks left for Dren

* Mark the gap `TODO(dren, <task id>)` with a short explanation of the idea, not the solution.
* The build still succeeds and shows a visible placeholder (for example magenta, or an empty mesh).
* Its tests fail until it is filled in and carry the `todo` label (added in task 1.5), so `ctest -LE todo` stays green.
* Remove the label and the comment when done.

## Definition of done

- [ ] Header matches behaviour
- [ ] Tests written; `ctest -LE todo` green, GL tests included
- [ ] No new warnings; sanitizer build clean
- [ ] Module page updated, both sections
- [ ] Decision record for any real choice
- [ ] Shortcuts marked `TEMP:` and listed in the plan
- [ ] Stage file status updated
- [ ] Anything not verified (visuals, Windows) is stated
