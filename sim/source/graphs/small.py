"""All forbidden families on K2–K5. Python 3.10+ standard library only."""
from itertools import combinations, permutations
from functools import cache
from array import array


def solve(n):
    edges = list(combinations(range(n),2))
    m = len(edges)
    cap = m//2
    relabel = []
    for p in permutations(range(n)):
        perm = [edges.index(tuple(sorted((p[a],p[b])))) for a,b in edges]
        x = array('H',[0])
        for i in perm:
            x.extend([v | (1<<i) for v in x])
        relabel.append(x)

    # More than cap edges cannot be relevant to a Second loss.
    kind = {g:min(x[g] for x in relabel) for g in range(1,1<<m)
            if g.bit_count()<=cap}
    labels = sorted(set(kind.values()))
    # The children of a type are all one-edge deletions from its representative.
    # Each representative of a child has a smaller integer code.
    child = [[labels.index(kind[g^(1<<j)]) for j in range(m)
              if g.bit_count()>1 and g&(1<<j)] for g in labels]
    graph = []
    @cache
    def state(a,b):
        if b.bit_count()==cap:
            return -1
        first = a.bit_count()==b.bit_count()
        arcs = set()
        for k in range(m):
            e = 1<<k
            if (a|b)&e: continue
            u,v = (a|e,b) if first else (a,b|e)
            future = state(*min((x[u],x[v]) for x in relabel))
            arcs.add((future,labels.index(kind[u if first else v])))
        graph.append((first,arcs))
        return len(graph)-1
    root = state(0,0)
    state.cache_clear()

    # Each bit position represents a distinct assignment of forbidden types.
    # Work through at most 4,096 assignments at a time.
    nvar = min(12,len(labels))
    width = 1<<nvar
    every = (1<<width)-1
    initial = []
    for j in range(nvar):
        w = 1<<j
        stripe = ((1<<w)-1)<<w
        while 2*w<width:
            stripe |= stripe << (2*w)
            w *= 2
        initial.append(stripe)
    wins = 0
    for part in range(1<<(len(labels)-nvar)):
        bad = initial+[every if part&(1<<j) else 0 for j in range(len(labels)-nvar)]
        # Forbid every supergraph, including non-induced copies.
        for h,smaller in enumerate(child):
            for k in smaller:
                bad[h] |= bad[k]
        result = [0]*(len(graph)+1)  # sentinel at -1 means no First win
        for j,(first,arcs) in enumerate(graph):
            value = 0 if first else every
            if first:
                for nxt,h in arcs:
                    value |= result[nxt] & ~bad[h]
            else:
                for nxt,h in arcs:
                    value &= result[nxt] | bad[h]
            result[j] = value
        wins += result[root].bit_count()
    print("K",n,"types",len(labels),"family assignments",1<<len(labels),"first wins",wins)
    if wins:
        raise ValueError("smaller example found")


if __name__=="__main__":
    for n in range(2,6):
        solve(n)
