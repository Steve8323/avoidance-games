# Avoidance games

On six dots with a particular pair of forbidden shapes the first player wins on move 14. Alice and Bob each win a family of design games. First wins a symmetric game on every odd circle of at least 15 points.

Steven Hou · December 18, 2026 · [Game Theory Suite](https://stevehou.com/work/game-theory/2026-12-18) · [All repositories](https://github.com/Steve8323/game-theory-suite) · [Research process](https://github.com/Steve8323/game-theory-suite/blob/main/method.md)

### [A second forbidden shape lets the first player win on six dots](sim/paper.md)

On six dots, forbid triangles and three spokes plus the line joining the other two dots, and exhaustive search shows the first player wins on move 14.

[Web paper](https://stevehou.com/work/game-theory/2026-12-18/sim) · [PDF](sim/paper.pdf) · [Source](sim/source/)

From the repository root, run the following in a POSIX shell.

```sh
(cd sim && cd source/patterns && python3 -BS ../graphs/small.py && node logic.js && cc -std=c11 -O2 small.c -o pairs && ./pairs && cc -std=c11 -O2 direct.c -o labeled && ./labeled)
```

### [How reflection forces a win in a design avoidance game](designs/paper.md)

Alice wins the block avoidance game on affine d-space over the field of odd prime-power order q = 2h + 1 ≥ 5, d ≥ 2, when the blocks are all (h + 2)-subsets of lines.

[Web paper](https://stevehou.com/work/game-theory/2026-12-18/designs) · [PDF](designs/paper.pdf) · [Source](designs/source/)

From the repository root, run the following in a POSIX shell.

```sh
(cd designs && cd source && python3 -BS designs.py)
```

### [How First forces an avoidance win on every large odd circle](avoid/paper.md)

For integer b ≥ 1 and odd n ≥ 14b + 1, First forces a win in a rotation- and reflection-invariant avoidance game on n points with all losing lines of size (n + 1)/2 − b.

[Web paper](https://stevehou.com/work/game-theory/2026-12-18/avoid) · [PDF](avoid/paper.pdf) · [Source](avoid/source/)

From the repository root, run the following in a POSIX shell.

```sh
(cd avoid && cd source && python3 -BS check.py)
```

## Status

These are AI-assisted research preprints with internal checks. Each paper identifies earlier work and states the scope of its contribution. Neither publication priority nor external peer review is claimed.

## Reproduction

Use Python 3.12 with assertions enabled. Some checks use a C11 or C++17 compiler with Clang or GCC extensions and Node.js 22 or later. Each paper gives its exact requirements. The commands given for each paper test the main certificates. Larger table rebuilds, optional solvers and independent comparisons are documented separately where applicable. Checks on sample inputs do not certify the infinite induction steps. Those require the proofs.

To check the files on macOS, run `shasum -a 256 -c SHA256SUMS` from this repository. On Linux use `sha256sum -c SHA256SUMS`.

## Reuse

See [LICENSE](LICENSE) for the MIT software license and CC BY 4.0 terms for the text and original data. Please cite the specific paper and revision you used.
