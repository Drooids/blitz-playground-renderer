# Stage 2: geometry and generators

**Goal:** Make shapes from parameters and inspect them in one tool.
**Done when:** see the [stage table](README.md).
**Detail level:** outline. Confirm scope and write the task table (as in stage 1) before starting.

## Scope

* `geom`: transform, merge, extrude, submeshes with material slots
* `gen_shapes`, `gen_door` (pivot at the hinge, collider boxes)
* `workbench` app: pick a generator, edit parameters, view the result
* Generators depend only on `math` and `geom`; same parameters and seed give the same output

## Out of scope

* Trees and other generators, textures, saving files

## Proposed tasks for Dren

* Door frame and panel geometry
* Hinge pivot maths

## Open questions

* Is a seed needed for the door, or only parameters?
