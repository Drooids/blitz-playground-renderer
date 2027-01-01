# D-0007 Two tracks: `learn/` and `engine/`
Status: Superseded by D-0011
Date: 2026-12-31

## Context
The goals are to learn graphics and engine programming by hand, and to end up with a working engine. One pace cannot serve both: hand-writing everything is slow, and generating everything teaches nothing.

## Decision
- **`learn/`**: exercises written by hand, one folder per topic, with skeletons and tests.
- **`engine/`**: the modular, documented, tested engine. Core concepts are first written by hand in `learn/` and then moved in. Plumbing (GUI controls, file watchers, generators, tooling) is written fast, to the module standard.
- Every plan task is tagged **[L]** (learn) or **[E]** (engine), and can be re-tagged.
- If the engine needs something not yet hand-written, it is marked `TEMP: replace with own` and listed in the plan.

## Alternatives
- **Everything by hand:** a working engine would take years.
- **Everything generated:** an engine you cannot change.

## Consequences
The engine may pull ahead of `learn/`; that is accepted, because every engine module is held to the same standard (header contract, tests, docs page, decision records) so it can be learned later.
