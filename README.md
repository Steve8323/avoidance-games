# Avoidance games

A six-dot first-player win, two families of design games, and uniform avoidance on odd cycles.

Steven Hou · December 18, 2026 · [Game Theory Suite](https://stevehou.com/work/game-theory/2026-12-18) · [All repositories](https://github.com/Steve8323/game-theory-suite) · [Research process](https://github.com/Steve8323/game-theory-suite/blob/main/method.md)

### [Six dots suffice for a first-player win](sim/paper.md)

Forbid a triangle and one more shape. First can force Second to lose by move 14. Five dots never suffice, even with an arbitrary list of forbidden shapes.

[Web paper](https://stevehou.com/work/game-theory/2026-12-18/sim) · [PDF](sim/paper.pdf) · [Source](sim/source/)

From the repository root, run the following in a POSIX shell.

```sh
(cd sim && cd source/patterns && python3 -BS ../graphs/small.py && node logic.js && cc -std=c11 -O2 small.c -o pairs && ./pairs && cc -std=c11 -O2 direct.c -o labeled && ./labeled)
```

### [Both winners in design avoidance](designs/paper.md)

Two infinite families of finite boards give opposite winners. Counting pairs rules out a draw in each family.

[Web paper](https://stevehou.com/work/game-theory/2026-12-18/designs) · [PDF](designs/paper.pdf) · [Source](designs/source/)

From the repository root, run the following in a POSIX shell.

```sh
(cd designs && cd source && python3 -BS designs.py)
```

### [Uniform avoidance games on odd cycles](avoid/paper.md)

On 29 points, First wins under a rotation-invariant rule with every losing line of size 13. The construction gives a range of ranks for all odd sizes from 29 onward.

[Web paper](https://stevehou.com/work/game-theory/2026-12-18/avoid) · [PDF](avoid/paper.pdf) · [Source](avoid/source/)

From the repository root, run the following in a POSIX shell.

```sh
(cd avoid && cd source && python3 -BS check.py)
```

These are AI-assisted research preprints with internal checks. The papers identify earlier work and state the scope of the contributions. Neither publication priority nor external peer review is claimed.

## Reproduction

Use Python 3.12 with assertions enabled. Some checks use a C11 or C++17 compiler with Clang or GCC extensions and Node.js 22 or later. Individual papers give the exact requirements. Commands above test the main certificates. Larger table rebuilds, optional solvers and independent comparisons are documented separately where applicable. Checks on sample inputs do not certify the infinite induction steps. Those require the proofs.

To check the files on macOS, run `shasum -a 256 -c SHA256SUMS` from this repository. On Linux use `sha256sum -c SHA256SUMS`.

## Reuse

See [LICENSE](LICENSE) for the MIT software license and CC BY 4.0 terms for the text and original data. Please cite the specific paper and revision you used.
