# Uniform avoidance games on odd cycles

**On 29 points arranged in a circle, the first player can force a win in an avoidance game with every losing line of size 13.** The rules respect every rotation and reflection. The same construction gives an interval of line sizes on every odd board of size at least 29, including prime sizes.

[Strategy and checks](source/check.py) · [A complete example on 29 points](source/replay.txt)

## 1. The question and the bound

Two players alternate claiming one unused point. In an avoidance game, whoever first owns an entire designated line loses. A game is transitive if its symmetries can take any point to any other. It is uniform of rank r if every line has r points.

[Johnson, Leader and Walters, §7, Question 2](https://www.combinatorics.org/ojs/index.php/eljc/article/download/v24i1p61/pdf/#page=21) ask which pairs of board size and rank permit a transitive first-player win. They give several constructions and explain how to pass from intersecting families to avoidance games. [Gehnen and Triesch, Theorem 1](https://publications.rwth-aachen.de/record/837626/files/837626.pdf#page=2) settle the odd-board existence question using cyclic blocks of four and losing lines of different sizes. Their pairing argument motivates the construction here.

**Theorem.** Let b ≥ 1 be an integer and n an odd integer with n ≥ 14b + 1. Set r = (n + 1)/2 − b. There exists an intersecting family W of r-element subsets of the n-cycle, invariant under all rotations and reflections, such that First can occupy a member of W in exactly r turns against arbitrary play. Declaring every other r-element subset a losing line gives First a forced win on Second’s rth turn.

For any fixed odd n ≥ 15 this gives all integer ranks in the interval

```text
(n + 1)/2 − floor((n − 1)/14)  ≤  r  ≤  (n − 1)/2.
```

The substantive extension is the simultaneous use of multiple blocks, giving ranks below (n − 1)/2 even when n has no nontrivial factorization. At n = 43 the ranks are 19, 20 and 21. This is a sufficient range. A classification would also have to decide the missing ranks.

## 2. A family whose members must intersect

A block is any four consecutive points on the circle. An r-set A belongs to W if it misses b pairwise disjoint blocks with the following property.

> Even after adding at most one point from each of the chosen blocks, in any combination, A contains no block of four.

The definition treats every rotation and reflection equally. We prove any two members intersect. Suppose A and C are disjoint and choose witnessing blocks for each. Let U and V be the respective unions. Exactly n − 2r = 2b − 1 points belong to neither set. Call them vacant.

In each witness block for A, all points are either vacant or in C. Charge one unit to those vacancies by the following rule.

- If there is a vacant point outside V, charge one such point a full unit.
- Otherwise two vacancies must lie in the same witness block for C. If each witness block for C supplied at most one, adding all these vacancies to C would complete the block for A, violating the definition. Charge those two points half a unit each.

Repeat with the roles reversed. A point outside one union can receive at most one full unit. A point in both unions can receive at most half a unit from each side, because the blocks on each side are disjoint. Thus 2b units have been assigned to 2b − 1 points of capacity one. This contradiction proves the claim.

## 3. Preparing the circle

First opens at 0, the first of 2b + 1 designated **anchors**. These are stones chosen during play. They carry no special status in the rules. The strategy will pair up all the nonanchors and leave b whole blocks untouched by First.

Starting at the latest anchor x, proceed clockwise without wrapping. During this phase some pairs of adjacent points are marked as separate pairs. Whenever Second takes a point in one, First immediately takes its mate. The pair is now split. After any other opposing move add an anchor as follows.

1. If x + 1, x + 2 and x + 3 are free, take x + 3. Mark the two intervening points as a separate pair.
2. Otherwise take the first free candidate in x + 5, x + 9, x + 13, and so on. Divide the intervening gap into consecutive four-point tiles. An opposing move in a tile does not call for an immediate paired response in this phase.

Exactly 2b opposing moves trigger an anchor. At most 2b other moves need an immediate reply because each consumes a different separate pair. First thus finishes this phase by turn 4b + 1, within the available r ≥ 6b + 1 turns.

**Why the anchors fit.** A long jump of 5 + 4k has at least k + 1 opposing stones inside its gap. One blocked the short jump, and k more blocked earlier long candidates. Every such stone was ahead of the latest anchor when played, so its move triggered an anchor. Different jumps charge disjoint stones. Relative to a jump of three, the added distance is 4(k + 1) − 2. Hence after j jumps the anchor is at most 7j − 2 if any jump was long, and exactly 3j otherwise. To avoid circular reasoning one can try the candidates on an infinite ray, declaring points beyond the circle initially free. The bound keeps all anchors at or below n − 3.

Let e count all anchor-triggering opposing stones behind the last anchor. The closing gap has even length L, since every jump has odd length and there were 2b jumps. If a long jump occurred, the last anchor is at most 6b + 4e − 2. Consequently

```text
L ≥ n − 1 − 6b − 4e + 2 ≥ 4(2b − e) + 2.
```

If all jumps were short, L ≥ 8b. In either case L is at least two. If it is divisible by four, tile it. Otherwise the all-short case also has L ≥ 8b + 2 by parity modulo four. Numbering the gap from one, there are (L + 2)/4 disjoint pairs starting at 1, 5, 9, …, L − 1. This exceeds the at most 2b − e opposing stones in the gap. Choose an untouched pair, mark it as separate and tile both sides.

Split every tile into two adjacent pairs. **Every four consecutive points contain a whole pair.** A block avoiding anchors contains a pair by adjacency. A block with one anchor takes at least two consecutive neighbors immediately on one side, which form a pair. With two anchors they must be the endpoints, leaving their intervening pair.

## 4. Moving the reservations

At the end of this preparation the separate pairs are untouched or split. Exactly 2b opposing stones are in tiles. There are at least 2b tiles because there are at most 2b + 1 separate pairs and thus at least n − 3(2b + 1) ≥ 8b − 2 points in tiles, a multiple of four.

Reserve all tiles with two or more opposing stones. Extend the reservations to exactly b tiles, choosing singly occupied tiles before empty ones. Call a reserved tile with one opposing stone **light**. Call an unreserved tile with one opposing stone and no First stone **loose**.

There are at least as many light tiles as loose tiles. Indeed if d tiles have at least two opposing stones, at most 2(b − d) tiles are singly occupied. Either all the latter are reserved, or exactly b − d are light and at most b − d remain loose.

Maintain three conditions after every First move.

1. First occupies no reserved tile and at most one point in each pair.
2. Every unreserved pair without a First stone is completely free, except for the pair holding the opposing stone of a loose tile.
3. There are at least as many light tiles as loose tiles.

Apply the following rules in order through First’s rth turn.

- **Second plays in a loose tile.** Reserve it in place of a light tile. On the released tile claim the mate of its sole opposing stone. Both counts fall by one.
- **Second touches a previously free unreserved pair.** Claim its mate. This includes separate pairs. The counts are unchanged.
- **Any other move.** Resolve a loose tile by taking the mate of its opposing stone. If none exists, take any point in a completely free unreserved pair.

In the third case Second can destroy at most one light tile. Resolving a loose tile offsets that loss if needed. All three cases preserve the conditions.

There are exactly (n − (2b + 1))/2 − 2b = r − (2b + 1) unreserved pairs. Those already split in the opening contain First stones. Each additional First turn fills one more such pair. Even a swap removes only a tile containing no First stone. Thus whenever the fallback is needed before reaching r, there is a pair still to fill and, without a loose tile, it must be free.

The final b reserved tiles witness membership in W. Adding at most one point per reserved tile leaves at most one point in every pair. Since every four consecutive points contain a whole pair, no block of four can be completed.

## 5. From the family to the game

In achievement play with W as the winning lines, First wins on turn r, the earliest possible time. For avoidance use the family of all r-sets outside W as the losing lines. First survives turn r. Since 2r ≤ n, Second has an rth turn. The resulting r-set is disjoint from First’s and must therefore be outside W. Second loses. This proves the theorem.

**Example.** On 29 points with b = 2, the anchor sequence 0, 5, 10, 15, 20 can arise against replies 1, 6, 11, 16. Initially reserve 1–4 and 6–9. If Second plays 19 and then 13, First answers 2 and then 7, moving the reservations to 16–19 and 11–14. The [recorded line](source/replay.txt) ends with the safe 13-set below.

```text
0  2  3  5  7  9  10  15  20  21  23  26  27
```

## 6. Checks

Run the following from the article directory with Python 3.10 or later.

```sh
python3 -BS source/check.py
```

[The program](source/check.py) checks the defining family directly on two small boards, including sizes below the strategy threshold. It also plays 1,470 deterministic sample games and tests 36 prescribed openings at the tight boundary and two points beyond it. The latter include a maximal last jump, a closing gap that tiles exactly and a closing gap with just one free candidate pair. The infinite family follows from the proof above. The sample runs exercise the implementation.
