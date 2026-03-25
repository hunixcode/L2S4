def parProf(G, A, action):
    """Fonction du parcours en Profondeur"""
    """Principe est de parcourir tout les noeuds fils à partir de A"""
    """Traiter les fils, puis leurs fils... jusqu'à passer au voisin le plus haut"""
    visites = set([A]) # On ajoute A, première élément de la liste  traiter
    pile = [A] # on le met dans la pile de traitement
    while pile: # Tant qu'il y a des noeuds (sommets) à traiter
        traitement = pile.pop() # la variable définis du sommet à traiter
        action(traitement) # action effectué sur le noeud
        for (noeuds, aretes) in G[traitement]: # on récupère les fils du noeud traiter ( avec info des aretes non utilisés )
            if noeuds not in visites: # si le neoud n'a pas été visité alors
                visites.add(noeuds) # les considéré comme visités vu qu'on va les traiter
                pile.append(noeuds) # les ajouter comme noeuds à traiter dans la pile.


def parLarg(G, A, action):
    """Fonction du parcours en largeur"""
    from collections import deque
    visites = set([A])
    file = deque([A])
    while file:
        traitement = file.popleft()
        action(traitement)
        for (noeuds, aretes) in G[traitement]: # useless var aretes ( weight )
            if noeuds not in visites:
                visites.add(noeuds)
                file.append(noeuds)


def djikstra(G, A):
    """Concept de djikstra : """
    """Le principe est de comparé des couples de valeur, d'évaluer la distance"""
    """Entre celles-ci"""
    """L'évaluation se fait en examinant tout les voisins d'un même noeud et de rentrer celui dont le poids est moindre"""
    from heapq import heappush as push, heappop as pop
    tas = (0, A, None)
    dict = {}
    while tas:
        (distance, sommet, origine) = tas.pop()P(G,
        if sommet in dict: continue
        dict[sommet] = (distance, origine)
        for (voisin, poids) in G[sommet]:
            if voisin not in dict:
                tas.push((distance + poids), voisin, sommet)
    return dict


def plusCourtDjikstra(G, A, B):
    dict = djikstra(G, A)
    
    if B not in dict:
        return None
    (d, _) = dict[B]
    res = [B]
    while B != A:
        (_, B) = dict[B]
        res.append(B)
    res.reverse()
    return res


def plusCourtsWarshall(G):
    from copy import deepcopy as copy
    D = copy(G)
    for K in D:
        for I in D:
            for J in D:
                D[I][J] = min(D[I][J], D[I][K] + D[K][J])
    return D