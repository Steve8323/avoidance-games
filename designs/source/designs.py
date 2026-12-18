"""Small direct checks of the two pairing proofs. Run python3 -BS designs.py."""
from collections import Counter
from itertools import combinations, product
from math import comb


def check(v, t, k, lam, blocks, reply, opening):
    """Verify incidence, involution, replies and the anchor condition."""
    points = set(range(v))
    assert set(map(reply, points)) == points
    assert all(reply(reply(x)) == x for x in points)
    assert {x for x in points if reply(x) == x} == opening
    incidence = Counter()
    for block in blocks:
        assert len(block) == k and block <= points
        incidence.update(combinations(sorted(block), t))
        assert frozenset(map(reply, block)) in blocks
        if opening <= block and opening:
            assert any(reply(x) in block for x in block - opening)
    assert len(incidence) == comb(v, t)
    assert set(incidence.values()) == {lam}
    print(f"{t}-({v},{k},{lam})   {len(blocks)} blocks   "
          f"{'Alice' if opening else 'Bob'} pairing verified")


def ternary_or_prime(q, dimension, double=False):
    # Small prime fields only. Enumerate each line many ways to check uniqueness.
    vectors = list(product(range(q), repeat=dimension))
    index = {row: i for i, row in enumerate(vectors)}
    v = len(index)
    def negate(i):
        return index[tuple(-a % q for a in vectors[i])]
    lines = set()
    for x, y in combinations(vectors, 2):
        line = frozenset(index[tuple((a + t*(b-a)) % q for a, b in zip(x, y))]
                         for t in range(q))
        lines.add(line)
    assert len(lines)*q*(q-1) == v*(v-1)
    if double:
        assert q == 3
        blocks = {a | b for a, b in combinations(lines, 2) if a & b}
        assert len(blocks) == v * comb((v-1)//2, 2)
        assert (v-1)*(v-3) > 8*v
        check(v, 2, 5, 5*(v-3)//2, blocks, negate, {0})
    else:
        k = (q+3)//2
        blocks = {frozenset(b) for a in lines for b in combinations(a, k)}
        assert len(lines) * (k-2)*(k-1) > v*v//4
        check(v, 2, k, comb(q-2, k-2), blocks, negate, {0})


def binary(dimension):
    v = 2**dimension
    blocks = {frozenset((a, b, c, d)) for a, b, c, d in combinations(range(v), 4)
              if a ^ b ^ c ^ d == 0}
    assert comb(v//2, 2) > v-1
    check(v, 3, 4, 1, blocks, lambda x: x ^ 1, set())


if __name__ == "__main__":
    assert __debug__, "keep Python assertions on"
    ternary_or_prime(5, 2)
    ternary_or_prime(7, 2)
    ternary_or_prime(3, 3, double=True)
    binary(4)
    binary(5)
