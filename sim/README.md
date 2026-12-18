# Sim-like games

Steven Hou · December 18, 2026 · Exhaustive classification

Forbid a triangle and one more shape. First can force Second to lose by move 14. Five dots never suffice, even with an arbitrary list of forbidden shapes.

[Paper](paper.md) · [PDF](paper.pdf) · [Website](https://stevehou.com/work/game-theory/2026-12-18/sim) · [Code and data](source/) · [Suite index](https://github.com/Steve8323/game-theory-suite)

Run the following from this directory. See the paper for dependencies, optional checks and any additional proof steps.

```sh
cd source/patterns &&
python3 -BS ../graphs/small.py &&
node logic.js &&
cc -std=c11 -O2 small.c -o pairs &&
./pairs &&
cc -std=c11 -O2 direct.c -o labeled &&
./labeled
```

AI-assisted research preprint. Internal verification only. See the repository license for reuse.
