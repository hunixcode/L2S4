from math import inf
from graph import Graph, RandomGraph


def signature(G, n):
    """Signature d'un noeud: multi-ensembles triés des poids entrants/sortants.
       Deux noeuds de graphes isomorphes ont forcément la même signature."""
    out = tuple(sorted(G[n][m] for m in G.nodes() if m != n and G[n][m] < inf))
    inc = tuple(sorted(G[m][n] for m in G.nodes() if m != n and G[m][n] < inf))
    if G.unoriented:
        return (out,)
    return (out, inc)


def isomorphism(G1, G2):
    """Teste si G1 et G2 sont isomorphes.
       Renvoie un dict {noeud de G1: noeud de G2} en cas de succès, sinon None."""
    if G1.unoriented != G2.unoriented: return None
    if len(G1) != len(G2): return None

    nodes1 = list(G1.nodes())
    nodes2 = list(G2.nodes())

    sig1 = {n: signature(G1, n) for n in nodes1}
    sig2 = {n: signature(G2, n) for n in nodes2}

    if sorted(sig1.values()) != sorted(sig2.values()): return None

    # On commence par les noeuds dont la signature est la plus rare: moins de
    # candidats à tester, l'élagage est plus efficace.
    from collections import Counter
    freq = Counter(sig2.values())
    nodes1.sort(key=lambda n: freq[sig1[n]])

    mapping = {}
    used = set()

    def compatible(n1, n2):
        if sig1[n1] != sig2[n2]: return False
        for m1, m2 in mapping.items():
            if G1[n1][m1] != G2[n2][m2]: return False
            if G1[m1][n1] != G2[m2][n2]: return False
        return True

    def backtrack(i):
        if i == len(nodes1): return True
        n1 = nodes1[i]
        for n2 in nodes2:
            if n2 in used: continue
            if not compatible(n1, n2): continue
            mapping[n1] = n2
            used.add(n2)
            if backtrack(i + 1): return True
            del mapping[n1]
            used.remove(n2)
        return False

    return mapping if backtrack(0) else None


if __name__ == "__main__":
    G1 = Graph(
        edges=[('a','b'), ('b','c'), ('c','d'), ('d','a'), ('a','c')],
        unoriented=True,
    )
    G2 = Graph(
        edges=[(1,2), (2,3), (3,4), (4,1), (2,4)],
        unoriented=True,
    )
    print("G1 ~ G2 ?", isomorphism(G1, G2))

    G3 = Graph(edges=[('a','b'), ('b','c'), ('c','a')], unoriented=True)
    G4 = Graph(edges=[(1,2), (2,3)], unoriented=True)
    print("G3 ~ G4 ?", isomorphism(G3, G4))

    from random import seed
    seed(0)
    G5 = RandomGraph(8, 12, unoriented=True)
    relabel = {n: chr(ord('a') + n) for n in G5.nodes()}
    G6 = Graph(unoriented=True)
    for n in G5.nodes(): G6.add_node(relabel[n])
    for n1 in G5.nodes():
        for (n2, w) in G5[n1]:
            G6.add_edge(relabel[n1], relabel[n2], w)
    print("G5 ~ G6 ?", isomorphism(G5, G6))
