# Both winners in design avoidance

**Abstract.** Alice wins on the specific affine 2-(5^d, 4, 3) designs constructed below for d ≥ 2.
Bob wins on the affine Steiner quadruple systems 3-(2^d, 4, 1), d ≥ 4.
These give both requested outcomes in [Matsumoto, Momihara and Nakamura (2022), Problem 11, p. 201](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=6).
Here parameters describe the specific designs constructed below. They do not classify every design with those parameters.

As in [Definition 1, p. 197](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=2), Alice starts. Players alternate taking one unclaimed point in their own color. The first to take every point of a block loses immediately. If they exhaust the board safely, the game is drawn. A simple t-(v, k, λ) design has v points and distinct blocks of k points such that every t-set belongs to λ blocks.

## Two small examples

On a five-by-five grid, draw the lines of the affine plane modulo five, including those that wrap around the boundary. Forbid any four points of one color on a line. Alice can open at the origin and answer by reflection. On the sixteen binary strings of length four, instead forbid four distinct strings having bitwise XOR zero. Bob can always answer by flipping the first bit of the previous move. The challenge in each example is to prove that such a reply forces a win. A reply rule alone might allow a draw.

## Why the replies are legal

The proofs use the pairing idea of [Theorem 5, p. 199](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=4). Let σ be a permutation preserving the block family and satisfying σ² = id. Pair each nonfixed point x with σ(x).

* With no fixed point, Bob replies to x with σ(x).
* With one fixed point, Alice takes it first, then replies to x with σ(x). This works if each block through the fixed point contains a whole pair.

In both cases, before each opposing move every pair is either untouched or split between the colors. The proposed reply is free. A replying player who completed a block disjoint from the fixed points would have lost only after the opponent already completed its image under σ. Alice's opening cannot create an exception in the second case, because she never gets both points of a pair. It remains to exclude draws.

## Alice wins with four-point blocks and constant multiplicity

More generally fix an odd prime power q = 2h + 1 ≥ 5 and take the v = q^d points of affine d-space over the field of order q, d ≥ 2. On each affine line of q points take **every** (h + 2)-subset as a block. Any two distinct points determine exactly one line. Thus blocks are distinct and we have a 2-design with k = h + 2 and λ = C(q − 2, k − 2). The affine group acts transitively on ordered pairs of different points.

Alice opens at the origin and uses σ(x) = −x. Every line through the origin consists of the origin and h pairs. A block through the origin contains h + 1 other points, including a pair.

Suppose a full coloring avoids monochromatic blocks. Each line must have h points of one color and h + 1 of the other. Count unordered pairs with opposite colors. The unique line of each pair gives the count

    [v(v − 1) / (q(q − 1))] h(h + 1) = v(v − 1)(q + 1) / (4q).

This exceeds the maximum possible (v² − 1)/4 by (v − 1)(v − q)/(4q) > 0. Hence Alice wins. The dimension cutoff is sharp for this construction. For d = 1, neither player can collect h + 2 points.

## Bob wins on affine Steiner quadruple systems

In the v = 2^d points of a binary vector space, take the sets of four distinct points summing to zero. Each triple x, y, z completes uniquely by x + y + z, distinct from each of the three. These blocks are precisely the affine planes. This is a simple 3-(v, 4, 1) design. Translation by any fixed nonzero vector is a fixed-point-free involution preserving blocks. Bob uses this translation.

No safe m-set has two different pairs of the same sum. Pairs sharing an element could only coincide, and disjoint pairs would make a block. Only v − 1 nonzero sums exist. Thus Bob wins no later than Alice's first move number m with C(m, 2) > v − 1. For d ≥ 4 this is at most v/2. At d = 3 the game is drawn under optimal play, consistent with [the paper, p. 201](https://ajc.maths.uq.edu.au/pdf/83/ajc_v83_p196.pdf#page=6). Bob can still pair. Alice can also prevent her own loss by choosing between two remaining points on her fourth move, at most one of which completes her triple. At d = 2 neither player can collect four points.

## Another Alice family with odd block size

Take v = 3^d points of ternary affine space, d ≥ 3. A block consists of two distinct intersecting affine lines. Each has five points. After translation to the intersection, these are 0, ±u, ±w with u and w independent. The two original lines are the only lines within the block. A triple containing 0 must use opposites to sum to zero. A triple avoiding 0 contains an opposite pair and has nonzero sum. Consequently the intersection is unique and there are v C((v − 1)/2, 2) distinct blocks. Affine symmetry is transitive on pairs, giving a simple 2-(v, 5, 5(v − 3)/2) design by double counting.

Alice opens at 0 and again negates. Each block through 0 contains a line through 0, hence a pair. In a full coloring there are at most (v² − 1)/4 opposite-color pairs, each on one line, and each nonmonochromatic line accounts for exactly two such pairs. At least

    v(v − 1)/6 − (v² − 1)/8 = (v − 1)(v − 3)/24 > v/3

lines are monochromatic. Two intersect and their common point makes them the same color. Their union is a losing block.

## Scope and checks

The constructions prove existence for the disjunctive wording of Problem 11. The Alice examples have k > 3 and λ > 1. The Bob example has t > 2 and k > 3. These are infinite families of **finite** boards. The pairing method is known. The contribution is the choice of the block families and the counting arguments that rule out safe colorings.

Run `python3 -BS designs.py` in `source/`. It enumerates actual blocks for (q, d) = (5, 2), (7, 2), ternary dimension 3 and binary dimensions 4 and 5. It checks t-set multiplicities, the permutation, fixed points, block images, the opening condition and the numerical contradictions. The general proofs do not depend on these samples.
