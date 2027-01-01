# Stage 5: themes

**Goal:** The same scene and assets look different per theme.
**Done when:** see the [stage table](README.md).
**Detail level:** outline. Confirm scope and write the task table (as in stage 1) before starting.

## Scope

* A theme is a data file: lighting model, light colors, fog, color grading, grain, texture filtering, vertex jitter
* A theme can override materials (same mesh, other textures)
* Vertex lit and per-pixel paths, both selectable
* The renderer is a short list of passes: scene, fog, post, UI
* Retro, horror and bright themes

## Out of scope

* Shadows, normal maps, PBR

## Proposed tasks for Dren

* Fog shader
* Spotlight (flashlight) shader

## Open questions

* Theme file format
* Per theme or per object lighting model?
