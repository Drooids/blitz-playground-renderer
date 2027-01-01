# D-0013 Generators are libraries in one workbench
Status: Accepted
Date: 2027-01-02

## Context
Shapes, doors, trees and later generators should be separate but share code.

## Decision
Each generator is a CPU-only library that returns mesh data, depending on `math` and `geom`.
One `workbench` app hosts them. Thin standalone tools only if needed.

## Alternatives
One app per generator: duplicated viewport, camera and export UI.

## Consequences
Generators are testable without a GPU.
