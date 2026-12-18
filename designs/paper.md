# How reflection forces a win in a design avoidance game

Alice wins the avoidance game on affine d-space over the field of odd order q = 2h + 1 ≥ 5, with every (h + 2)-subset of every line as a block, whenever d ≥ 2. For q = 5 these are 2-(5^d, 4, 3) designs. Together with a family won by Bob (see the corollaries), this gives both outcomes requested in [Matsumoto, Momihara and Nakamura (2022), Problem 11, p. 201](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=6).

## The game

The rules follow [Definition 1, p. 197](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=2). Alice starts. Players alternate taking one unclaimed point in their own color. The first to take every point of a block loses immediately. If the board is exhausted safely, the game is drawn.

A simple t-(v, k, λ) design has v points and distinct blocks of k points such that every t-set belongs to λ blocks.

## A five-by-five puzzle

On a five-by-five grid, draw the lines of the affine plane modulo five, including those that wrap around the boundary. Forbid any four points of one color on a line. Alice opens at the origin and answers each move x with its reflection −x.

A reply rule alone might only secure a draw. The challenge is to prove that it forces a win.

## Why reflection rules out a loss and counting rules out a draw

Two facts combine.

The first is the pairing idea of [Theorem 5, p. 199](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=4). Reflection maps blocks to blocks, so a block Alice completed away from the origin would mirror one Bob had completed earlier. Every block through the origin contains a whole pair, which Alice cannot own. Alice therefore cannot lose first.

The second is a count that rules out a draw. A safely filled line must split its q points as h against h + 1, which puts many opposite-colored pairs on every line. Summed over all lines, this demands more opposite-colored pairs than any coloring of v points can have. On the grid, 30 lines would need 6 such pairs each, 180 in total, while 25 points allow at most 156.

## The theorem

**Theorem.** Let q = 2h + 1 ≥ 5 be an odd prime power and d ≥ 2. Take the v = q^d points of affine d-space over the field of order q, and let the blocks be all (h + 2)-subsets of all affine lines. This is a simple 2-design with k = h + 2 and λ = C(q − 2, k − 2), and Alice wins the avoidance game on it.

### It is a design

Any two distinct points determine exactly one line. Hence each block lies on a single line, blocks are distinct, and each pair of points lies in C(q − 2, k − 2) blocks, all on its line. The affine group acts transitively on ordered pairs of different points.

### Alice never loses first

Let σ(x) = −x. It preserves the block family, satisfies σ² = id, and fixes only the origin. Pair each other point x with −x. Alice opens at the origin and then replies to x with −x.

Before each move by Bob, every pair is either untouched or split between the colors. Bob must therefore take a point x of an untouched pair, so −x is free and the reply is legal. Alice never holds both points of a pair.

Suppose Alice completes a block B.

* If B avoids the origin, each point of B has its partner in Bob's color. Then σ(B) is a block that Bob had already completed, so he lost earlier.
* If B contains the origin, it lies on a line through the origin, which consists of the origin and h pairs. The other h + 1 points of B include a whole pair, which Alice cannot hold.

Both cases are impossible.

### No draw is possible

Suppose a full coloring avoids monochromatic blocks. No line has h + 2 points of one color, so each line has h points of one color and h + 1 of the other. Count the unordered pairs with opposite colors. Each lies on a unique line, and there are v(v − 1)/(q(q − 1)) lines, so the count is

    [v(v − 1) / (q(q − 1))] h(h + 1) = v(v − 1)(q + 1) / (4q).

Since v is odd, a coloring has at most (v² − 1)/4 such pairs. The count exceeds this by (v − 1)(v − q)/(4q), which is positive because d ≥ 2. So someone completes a block, and it must be Bob. ∎

The dimension cutoff is sharp for this construction. For d = 1, neither player can collect h + 2 points.

## Corollaries

| Family | Design | Condition | Outcome |
|---|---|---|---|
| Line subsets, q = 5 | 2-(5^d, 4, 3) | d ≥ 2 | Alice wins |
| Binary affine planes | 3-(2^d, 4, 1) | d ≥ 4 | Bob wins |
| Binary affine planes | 3-(8, 4, 1) | d = 3 | Draw |
| Intersecting ternary line pairs | 2-(3^d, 5, 5(v − 3)/2) | d ≥ 3 | Alice wins |

### Bob wins on affine Steiner quadruple systems

On the v = 2^d points of a binary vector space, take as blocks the sets of four distinct points summing to zero. Each triple x, y, z is completed uniquely by x + y + z, which differs from all three. These blocks are precisely the affine planes, and they form a simple 3-(v, 4, 1) design. On sixteen binary strings of length four, the rule forbids four distinct strings with bitwise XOR zero.

Translation by a fixed nonzero vector is a block-preserving involution with no fixed point. Bob replies to x with its translate, for instance by flipping the first bit. The pairing argument applies with the roles exchanged and no opening move, so Bob never loses first.

No safe m-set has two different pairs with the same sum. Pairs sharing an element could only coincide, and disjoint pairs would make a block. Only v − 1 nonzero sums exist. Thus Bob wins no later than Alice's first move number m with C(m, 2) > v − 1. For d ≥ 4 this m is at most v/2.

At d = 3 the game is drawn under optimal play, consistent with [the paper, p. 201](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=6). Bob can still pair. Alice can prevent her own loss by choosing between two remaining points on her fourth move, at most one of which completes her triple. At d = 2 neither player can collect four points.

### An Alice family with odd block size

Take the v = 3^d points of ternary affine space, d ≥ 3. A block is the union of two distinct intersecting affine lines, which has five points. After translating the intersection to 0, the block is 0, ±u, ±w with u and w independent.

The two original lines are the only lines within the block. A triple containing 0 must use opposites to sum to zero. A triple avoiding 0 contains an opposite pair and has nonzero sum. Consequently the intersection point is unique and there are v C((v − 1)/2, 2) distinct blocks. Affine symmetry is transitive on pairs, so double counting gives a simple 2-(v, 5, 5(v − 3)/2) design.

Alice opens at 0 and again negates. Each block through 0 contains a line through 0, hence a pair, so she never loses first.

In a full coloring there are at most (v² − 1)/4 opposite-colored pairs. Each lies on one line, and each nonmonochromatic line accounts for exactly two of them. The number of monochromatic lines is therefore at least

    v(v − 1)/6 − (v² − 1)/8 = (v − 1)(v − 3)/24 > v/3.

Two of these lines intersect, and their common point gives them the same color. Their union is a losing block, so no draw exists.

## Scope and checks

The parameters describe the specific designs constructed here. They do not classify every design with those parameters. The constructions prove existence for the disjunctive wording of Problem 11. The Alice examples have k > 3 and λ > 1, and the Bob example has t > 2 and k > 3. These are infinite families of finite boards.

The pairing method is known. The contribution is the choice of block families and the counting arguments that rule out safe colorings.

Run `python3 -BS designs.py` in `source/`. It enumerates actual blocks for (q, d) = (5, 2), (7, 2), ternary dimension 3 and binary dimensions 4 and 5. It checks t-set multiplicities, the permutation, fixed points, block images, the opening condition and the numerical contradictions. The general proofs do not depend on these samples.
