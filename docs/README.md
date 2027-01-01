# Blitz docs

Everything here is written to be read by someone learning. If a page uses a word you do not
know, that is a bug in the page: write it in `learning-notes/` and fix the page.

## Reading order

1. [getting-started.md](getting-started.md) - build it and run it.
2. [engine-plan.md](engine-plan.md) - direction and lasting decisions. [plan/](plan/README.md) - stages and status.
3. [architecture.md](architecture.md) - layers, who may include whom, how to add a module.
4. [module-standard.md](module-standard.md) - the rules every module follows, and the definition of done.
5. [testing.md](testing.md) - how we test, how to run tests, how to write one, what is not covered.
6. [decisions/](decisions/) - short notes on WHY: every real choice we made.
7. Module pages, in the order data flows through the engine:
   - [modules/core.md](modules/core.md) - the window, the OpenGL context, the frame loop.
   - [modules/math.md](modules/math.md) - vectors and matrices.
   - [modules/gui.md](modules/gui.md) - the debug panel.
   - [modules/camera.md](modules/camera.md) - orbit and fly cameras, view and projection matrices.
   - [modules/renderer.md](modules/renderer.md) - shaders and meshes (cameras and shapes follow in stage 1).
8. [third-party.md](third-party.md) - every library we use, and why.
9. [learning-notes/](learning-notes/) - your own notes (move the old `notes*.txt` files here).

## Rule for every module

When you add or change a module, in the same commit:
1. Comment the code in plain language (say *why*, not only *what*).
2. Write or update its tests.
3. Update its page in `docs/modules/` (template: `modules/_template.md`).
4. Add a decision record if you made a real choice.

The full checklist is the *definition of done* in [module-standard.md](module-standard.md).
