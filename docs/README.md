# Blitz docs

Everything here is written to be read by someone learning. If a page uses a word you do not
know, that is a bug in the page: write it in `learning-notes/` and fix the page.

## Reading order

1. [getting-started.md](getting-started.md) - build it and run it.
2. [engine-plan.md](engine-plan.md) - the plan: decisions, stages, what is parked for later.
3. Module pages, in the order data flows through the engine:
   - [modules/core.md](modules/core.md) - the window, the OpenGL context, the frame loop.
   - [modules/math.md](modules/math.md) - vectors and matrices (you write this).
   - [modules/gui.md](modules/gui.md) - the debug panel.
   - [modules/renderer.md](modules/renderer.md) - shapes, shaders, cameras (stage 1, not written yet).
4. [third-party.md](third-party.md) - every library we use, and why.
5. [learning-notes/](learning-notes/) - your own notes (move the old `notes*.txt` files here).

## Rule for every module

When you add or change a module, in the same commit:
1. Comment the code in plain language (say *why*, not only *what*).
2. Update its page in `docs/modules/`.
