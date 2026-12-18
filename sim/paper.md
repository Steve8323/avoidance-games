# A second forbidden shape lets the first player win on six dots

On six dots, if a player loses by completing either a triangle or three spokes plus the line joining the two leftover dots in their own color, the player who starts wins on move 14 under optimal play. This answers yes to [Question 3 of Johnson, Leader and Walters](https://arxiv.org/pdf/1607.02945#page=25), which asks whether any Sim-like game is a win for the player who starts. [Beker repeated it in 2020 as Question 3.3](https://ajc.maths.uq.edu.au/pdf/77/ajc_v77_p398.pdf#page=8). The proof is an exhaustive computer evaluation of the game.

## The game

Draw six dots A to F. All 15 possible lines start unclaimed. Red starts, and each player in turn takes one unused line in their own color. A player loses immediately on completing either shape below using only their own lines.

1. A triangle.
2. Three spokes from one center to three other dots, together with the line between the two remaining dots.

Lines may cross. Additional lines do not erase a pattern. A full board with no loss would be a draw.

With triangles alone forbidden, Blue wins on move 15. Adding the second shape reverses the outcome. Red wins on move 14, counting both players' moves.

## One game with best play

Any first line works for Red. Rename it AB. Up to relabeling, Blue has two kinds of reply.

| Blue reply | All winning Red continuations |
|---|---|
| AC, touching the opener | BC, DE, DF, EF |
| CD, separate from it | CE, CF, DE, DF |

Here is one line with best play by both sides. Blue's last move completes the triangle B–E–F.

```
Red    AB   BC   AE   BD   CE   CF   DF
Blue   AC   AD   AF   BF   DE   EF   BE
```

One game proves nothing about Blue's other choices, so the proof scores every position backward from the end of the game.

## Proof by exhaustive evaluation

A position is a pair (x, y) of disjoint sets of lines, with x belonging to the player to move, and with neither set containing a forbidden shape. Let m be the number of claimed lines.

**Scores.** A full position has score 0. Otherwise, each free line e gets a score.

- If x plus e contains a forbidden shape, the score of e is m−15.
- Otherwise it is the negative of the score of the position (y, x plus e).

The score of the position is the largest score among its free lines.

**What the scores mean.** We claim that under optimal play a score of 0 is a draw, a score of m′−15 < 0 means the mover loses by making move m′+1, and a score of 15−m′ > 0 means the opponent loses by making move m′+1. Optimal means the winner forces the loss as early as possible and the loser delays it as long as possible.

The proof is by induction on the number of free lines. A full position is a draw and scores 0. Otherwise, a line that completes a shape loses at move m+1 and scores m−15, as claimed. Any other line leads to a position with one fewer free line, where the claim holds for the opponent, and the negation restates that outcome from the mover's side. Higher scores are better for the mover in every case. Earlier wins beat later wins, wins beat draws, draws beat losses, and later losses beat earlier ones. The maximum runs over every free line, so it is the mover's best outcome against the opponent's best replies. A loss on the final move scores −1, so it is never confused with a draw.

**The computation.** [direct.c](source/patterns/direct.c) applies this recurrence to every reachable safe labeled position, storing each as 15 ternary digits. It uses no symmetry reductions. For this rule it visits 982,342 positions. The empty board has score +2. By the claim, Blue loses by making move 14, and Blue can delay the loss until then. ∎

**Checks.** The program builds the losing patterns from every vertex permutation and closes the family upward under adding lines. It compares all 32,768 one-color masks with a separate geometric test. It also runs a negative control. The [interactive explorer](source/patterns/explore.html) shows the strategy after any legal history.

## Other winning pairs and smaller boards

These are search results, with the same computational status as the main result.

Number the lines AB, AC, AD, AE, AF, BC, BD, BE, BF, CD, CE, CF, DE, DF, EF, starting at bit zero. Isolated dots are implicit.

| Label | Representative lines | Mask |
|---|---|---:|
| T | DE DF EF | 28672 |
| P | CF DE DF EF | 30720 |
| S | AF BF CF DE | 6416 |
| H | AF BF CE DE DF | 13584 |
| J | BF CE DE DF EF | 29952 |

The game above is T+S. Exactly five unordered pairs of minimal forbidden shapes give a first-player win on six dots. They are T+S, T+H, P+S, P+H and S+J. In P+S both shapes have four lines. No single shape works.

**Scope of the search.** Blue plays at most seven lines, so a larger shape cannot make Blue lose, and after move 14 a surviving Blue can never lose. For the existence question it therefore suffices to check nonempty shapes with at most seven lines. There are 77 up to relabeling. A pair in which one shape contains the other is equivalent to forbidding just the smaller one, so it is discarded. That leaves 1,802 pairs.

**Method.** [small.c](source/patterns/small.c) uses the board enumeration of [search.c](source/graphs/search.c). It sorts vertices by their pair of colored degrees, then tries all permutations within each tied group to minimize the labeled edge masks. This is exact, since a color-preserving isomorphism maps each such group to itself in the degree-sorted representation. Before filtering by rules, this gives 5,879 distinct safe-or-terminal board representatives. For each graph, the program forms all subgraph types by deleting one line and taking the union recursively, so a forbidden copy is detected even with extra lines among its vertices.

One bit per candidate rule computes the first-player win predicate for all rules at once. A Red node takes the union over children and a Blue node takes the intersection. A loss by the previous mover overrides that result. At ply 14 Red succeeds only if Blue just lost. The five positive results were recomputed with [direct.c](source/patterns/direct.c).

**Six is the minimum.** The independent [small-board calculation](source/graphs/small.py) eliminates all complete boards through five vertices, even allowing forbidden families of arbitrary size.

## Limitation

The definition of a Sim-like game allows a family of forbidden graphs, and this result uses that freedom. It does not settle the single-forbidden-graph question on all larger boards.

## Replay

Work from `source/patterns/` with Python 3.10 or later, Node.js and a C11 compiler with 128-bit integer support. The [pair search log](source/patterns/pairs.log) and the [labeled log](source/patterns/direct.log) give comparison targets.

```sh
python3 -BS ../graphs/small.py
node logic.js
cc -std=c11 -O2 small.c -o pair_search
./pair_search
cc -std=c11 -O2 direct.c -o labeled
./labeled
```
