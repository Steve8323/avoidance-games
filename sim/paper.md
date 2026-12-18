# Six dots suffice for a first-player win

**Abstract.** The answer to Johnson, Leader and Walters' Question 3 is yes. Six is the minimum number of dots, and on six dots two forbidden shapes suffice. Exactly five unordered pairs of minimal forbidden shapes work on the six-dot board. One of the five uses two four-edge shapes.

The [question in Transitive Avoidance Games](https://arxiv.org/pdf/1607.02945#page=25) asks whether any Sim-like game is a win for the player who starts. [Beker asks it again in 2020, Question 3.3](https://ajc.maths.uq.edu.au/pdf/77/ajc_v77_p398.pdf#page=8). The definition allows a family of forbidden graphs. This result uses that freedom. It does not settle the single-forbidden-graph question on all larger boards.

## The simplest example

Draw six dots A to F. The 15 possible lines start unclaimed. Red starts and each player takes one unused line per turn in their own color. A player immediately loses by making either of the following, using only their own lines.

1. A triangle.
2. Three spokes from one center to three other dots, together with the line between the two remaining dots.

The lines may cross. Additional lines do not erase a pattern. A completely filled board without a loss would be a draw. Under optimal play Red wins on **move 14**, counting both players' moves. In ordinary triangle-only play Blue wins on move 15. The extra shape reverses the outcome.

Any first edge works. Rename it AB. There are only two different forms of reply after relabeling.

| Blue reply | All winning Red continuations |
|---|---|
| AC, touching the opener | BC, DE, DF, EF |
| CD, separate from it | CE, CF, DE, DF |

An example line with best play by both sides follows. At the final move Blue makes the triangle B–E–F.

```
Red    AB   BC   AE   BD   CE   CF   DF
Blue   AC   AD   AF   BF   DE   EF   BE
```

The example illustrates the result. The proof covers all other lines too.

## Proof from the empty board

Let x and y be the two disjoint sets of edges, listed with the player to move first. Store the pair as 15 ternary digits. For a legal choice e on a board with m claimed lines, assign the score m−15 if x plus e completes a forbidden pattern. Otherwise assign the negative of the opponent's optimal score at (y, x plus e). A full safe board has score 0. The optimal score is the largest available score. A score of +2 means that the winner forces the opponent's loss by move 14, and the defender can delay the loss until that move.

Every transition either ends play or claims one more edge. Backward induction therefore proves exactly what the scores mean. A maximum includes every free line, and taking a negative at each step accounts for the opponent's best possible reply. The final move can score −1, so the scoring rule distinguishes even a last-move loss from a draw.

[direct.c](source/patterns/direct.c) applies this recurrence to all reachable safe labeled states. For the simple rule it visits **982,342** of them. It builds losing patterns from every vertex permutation, closes the family upward under adding edges, and compares all 32,768 one-color masks to a separate geometric test. The root has score +2. It also verifies the other four pairs and a negative control. Use the [interactive explorer](source/patterns/explore.html) to follow the strategy after any legal history.

## Exhaustion of small forbidden families

Number edges AB, AC, AD, AE, AF, BC, BD, BE, BF, CD, CE, CF, DE, DF, EF, starting with bit zero. Isolated dots are implicit. This is the entire list of shapes that occur in winning pairs.

| Label | Representative lines | Mask |
|---|---|---:|
| T | DE DF EF | 28672 |
| P | CF DE DF EF | 30720 |
| S | AF BF CF DE | 6416 |
| H | AF BF CE DE DF | 13584 |
| J | BF CE DE DF EF | 29952 |

The five pairs are **T+S, T+H, P+S, P+H, S+J**. P+S is uniform with four lines per shape.

Second can play at most seven edges, so larger patterns cannot cause a Second loss. After move 14 a surviving Second can never lose. For this existence question it is enough to check all nonempty shapes through seven edges. There are 77 up to relabeling. No single one works. For pairs, discard any pair where one contains the other, since it is equivalent to forbidding just the smaller shape. This leaves 1,802 pairs.

[small.c](source/patterns/small.c) uses the board enumeration of [search.c](source/graphs/search.c). It sorts vertices by the pair of colored degrees, then tries all permutations within each tied group to minimize the labeled edge masks. This is exact since a color-preserving isomorphism maps each such group to itself in the degree-sorted representation. Edges lead to 5,879 distinct safe-or-terminal board representatives before filtering by rules. For each graph it forms the set of all subgraph types by deleting one edge and taking the union recursively. A forbidden copy is detected even when it has extra lines among its vertices.

One bit per candidate rule computes the first-player win predicate simultaneously. At a Red node take the union over children, and at a Blue node take the intersection. A loss by the previous mover overrides that result. At ply 14 Red succeeds only if Blue just lost. Recomputing the five positive results with [direct.c](source/patterns/direct.c) uses no symmetry reductions. The independent [small-board calculation](source/graphs/small.py) eliminates all complete boards through five vertices, even allowing families of arbitrary size.

## Replay

From `source/patterns/`, use Python 3.10 or later, Node.js and a C11 compiler with 128-bit integer support. The [pair search log](source/patterns/pairs.log) and the [labeled log](source/patterns/direct.log) give comparison targets.

```sh
python3 -BS ../graphs/small.py
node logic.js
cc -std=c11 -O2 small.c -o pair_search
./pair_search
cc -std=c11 -O2 direct.c -o labeled
./labeled
```
