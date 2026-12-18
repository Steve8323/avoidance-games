"""Adversarial examples and finite consistency tests for the circular construction. Python 3.10+."""
from itertools import combinations, product
from random import Random


def intervals(n):
    return [frozenset((i+j) % n for j in range(4)) for i in range(n)]


def qualifies(A, reserves, blocks):
    # Test the defining property directly, with no reference to anchors or pairs.
    U = set().union(*reserves)
    assert not A & U and len(U) == 4*len(reserves)
    return all(not (T-A <= U) or any(len(T & B) >= 2 for B in reserves)
               for T in blocks)


def family_check(n, b):
    # Tiny boards outside the strategy range also obey the intersection lemma.
    r = (n+1)//2-b
    W = set()
    board = set(range(n))
    blocks = intervals(n)
    for witness in combinations(blocks, b):
        U = set().union(*witness)
        if len(U) != 4*b:
            continue
        for points in combinations(board-U, r):
            A = frozenset(points)
            if qualifies(A, witness, blocks):
                W.add(A)
    assert W
    for A in W:
        for C in combinations(board-A, r):
            assert frozenset(C) not in W
    print("intersection", n, b, len(W), "qualifying sets")


def play(n, b, mode, rng, events, trace=False, opening=()):
    assert n % 2 == 1 and b >= 1 and n >= 14*b+1
    if trace: print("First takes 0")
    r = (n+1)//2-b
    board = set(range(n))
    first, second = {0}, set()
    tops = [0]
    separate, tiles = [], []

    def take(pos):
        assert pos in board-first-second
        first.add(pos)
        if trace: print("First takes",pos)
        assert len(first) == len(second)+1

    def oppose(priorities=()):
        free = board-first-second
        for pref in priorities:
            if mode and pref & free:
                free = pref & free
                break
        if len(second) < len(opening):
            pos = opening[len(second)]
            assert pos in free
        else:
            pos = rng.choice(sorted(free))
        second.add(pos)
        if trace: print("Second takes",pos)
        assert len(second) == len(first)
        return pos

    def tile(lo, hi):
        assert (hi-lo) % 4 == 0
        tiles.extend(frozenset(range(i,i+4)) for i in range(lo,hi,4))

    while len(tops) < 2*b+1:
        x = tops[-1]
        impatient = set().union(*separate)
        hard = {x+1}
        preferences = {
            1: [hard], 2: [impatient], 3: [{x+5}, hard], 4: [{x+3}],
            5: [set().union(*tiles)], 6: [{x+1, x+5, x+9}]
        }
        y = oppose(preferences.get(mode, ()))
        same = next((P for P in separate if y in P), None)
        if same:
            events.add("opening pair")
            take(next(iter(same-{y})))
            continue
        if not (set(range(x+1,x+4)) & second):
            z = x+3
            separate.append(frozenset((x+1,x+2)))
        else:
            z = x+5
            while z in second:
                events.add("skip")
                z += 4
            tile(x+1,z)
        assert z <= 7*len(tops) and z <= n-3
        take(z)
        tops.append(z)

    lo = tops[-1]+1
    if (n-lo)%4:
        events.add("closing pair")
        i = next(i for i in range(lo,n-1,4) if not {i,i+1} & second)
        separate.append(frozenset((i,i+1)))
        tile(lo,i)
        tile(i+2,n)
    else:
        tile(lo,n)
    pairs = separate[:]
    for T in tiles:
        a = min(T)
        pairs += [frozenset((a,a+1)),frozenset((a+2,a+3))]
    assert len(tops)+2*len(pairs) == n
    assert set(tops).union(*pairs) == board
    assert len(tiles) >= 2*b and sum(len(T & second) for T in tiles) == 2*b
    reserved = set(sorted(tiles, key=lambda T:-len(T & second))[:b])

    if trace:
        print("Anchors", tops)
        print("Separate pairs", [sorted(p) for p in separate])
        print("Tiles", [sorted(t) for t in tiles])
        print("Initial reserves", sorted(sorted(t) for t in reserved))

    def mate(y):
        return next(iter(next(P for P in pairs if y in P)-{y}))

    while True:
        U = set().union(*reserved)
        light = [T for T in reserved if len(T & second) == 1]
        loose = [T for T in tiles if T not in reserved and not T & first and len(T & second) == 1]
        risks = set().union(*loose)
        assert len(reserved) == b and not first & U
        assert len(light) >= len(loose)
        for P in pairs:
            assert len(first & P) <= 1
            if not first & P and not P & U and P & second:
                assert P <= risks and len(P & second) == 1
        if len(first) == r:
            break
        priorities = {1:[risks], 2:[U], 3:[set().union(*light)], 4:[board-U-risks], 6:[risks,U]}
        before = board-first-second
        y = oppose(priorities.get(mode, ()))
        if y in risks:
            events.add("swap")
            T = next(T for T in loose if y in T)
            D = min(light,key=min)
            reserved.remove(D)
            reserved.add(T)
            take(mate(next(iter(D & second))))
        elif y not in U and mate(y) in before:
            events.add("mirror")
            take(mate(y))
        elif loose:
            events.add("resolve")
            take(mate(next(iter(min(loose,key=min) & second))))
        else:
            events.add("fallback")
            take(min(next(P for P in pairs if not P & (first|second|U))))
    assert qualifies(first, reserved, intervals(n))
    if trace:
        print("Final reserves",sorted(sorted(t) for t in reserved))
        print("Safe set",sorted(first))
    oppose()
    assert len(first) == len(second) == r
    assert not first & second
    return tops


if __name__ == "__main__":
    if not __debug__:
        raise ValueError("enable assertions")
    family_check(11,1)
    family_check(19,2)
    rng = Random(2381)
    events = set()
    count = 0
    for b, extra, mode, _ in product(range(1,8),range(0,12,2),range(7),range(5)):
        play(14*b+1+extra, b, mode, rng, events)
        count += 1
    print(count, "deterministic sample plays", sorted(events))

    for b in range(1, 13):
        n = 14*b+1
        # Final jump is maximal, the earlier ones are all short.
        x = 3*(2*b-1)
        opening = list(range(x+5,x+8*b,4)) + [x+1]
        assert len(opening)==2*b
        assert play(n,b,0,Random(b),events,opening=opening)[-1] == n-3
        # All short. At the minimum n the entire closing gap tiles.
        opening = list(range(6*b+1,n,4))
        assert play(n,b,0,Random(b),events,opening=opening)[-1] == 6*b
        # Two more points. Only the last candidate closing pair is free.
        assert play(n+2,b,0,Random(b),events,opening=opening)[-1] == 6*b
    print("36 prescribed boundary openings passed")
    print("Example on 29 points")
    play(29,2,1,Random(100),set(),trace=True)
