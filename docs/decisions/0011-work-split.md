# D-0011 Work split: about 70% AI, 30% Dren, no `learn/` folder
Status: Accepted
Date: 2027-01-02

## Context
The separate `learn/` folder in D-0007 was never created; exercises sat as TODOs in `engine/`.

## Decision
The AI writes structure, tests, docs and plumbing. Dren fills marked TODOs in `engine/`, mainly mesh generation,
transforms, lighting shaders and collision maths. Rules are in the module standard.

## Alternatives
A separate `learn/` folder: duplicated code and a graduation step nobody performed.

## Consequences
One copy of the code. Open TODOs must not block the build or the rest of the tests.
