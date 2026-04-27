from math import inf

class Line:
    """Classe pour les lignes de la matrice"""
    def __init__(self,G,n):
        """constructeur: on garde le noeud pour gérer les arrête de poids 0 de n vers n"""
        self.dict = dict()
        self.src = n
        self.G = G

    def __getitem__(self,n):
        """accès au poids, inf si pas d'arrête"""
        if n == self.src: return 0.0
        if self.G.unoriented  and self.G.optimized and n < self.src: return self.G[n][self.src]
        if n in self.dict: return self.dict[n]
        else: return inf

    def __setitem__(self,n,w):
        """changement de poids: enlève du dictionnaire si `w == inf`"""
        if n == self.src: return
        if self.G.unoriented and self.G.optimized and n < self.src:
            if w < inf: self.G[n].dict[self.src] = w
            else: self.G[n].dict.pop(self.src, None)
        elif w < inf:
            self.dict[n] = w
            if self.G.unoriented and not self.G.optimized:
                self.G[n].dict[self.src] = w
        else:
            self.dict.pop(n,None)
            if self.G.unoriented and not self.G.optimized:
                self.G[n].dict.pop(self.src, None)

    def __repr__(self): return str(self.dict)
    def __str__(self): return str(self.dict)
    def __iter__(self):
        """On ne peut pas itérer sur un dictionnaire et lui ajouter des clefs
           dans la même boucle. En copiant les clefs, on s'assure que l'on va
           itérer uniquement sur les clefs présentes dans le dictionnaire au
           début de la boucle."""
        return iter(self.dict.items())

class Graph:
    """Constructeur des graphes, on peut passer juste les arrêtes, sauf si il
       y a des noeuds sans arrête.
       param nodes: la liste des noeuds
       param edges: la liste des arrêtes sous le forme
         - (n1,n2,w)  pour une arrête de n1 vers n2 de poids w
         - (n1,n2)    pour une arrête de poids 1.0
         - unoriented False pour un graphe orienté. False par défaut.
         - optimized  Quand le graphe est non orienté, on stocke
           uniquement l'arrête (n1,n2,w) avec n1 < n2.
           Attention: 'for n2 in G[n1]:' va parcourir uniquement
           les arrêtes avec 'n1 < n2' si optimized = True.
           False par défaut."""
    def add_node(self,n):
        """ajoute un noeud dans le graphe"""
        if n not in self.dict: self.dict[n] = Line(self,n)

    def __getitem__(self,n):
        """Accès au poids: G[n1][n2] suffit"""
        return self.dict[n]

    def __contains__(self,n):
        return n in self.dict

    def add_edge(self,n1,n2,weight=1.0):
        """ajoute une arrête dans le graphe"""
        self.add_node(n1)
        self.add_node(n2)
        self[n1][n2] = weight

    def nodes(self):
        """renvoie tous les noeuds du graphe"""
        return iter(self.dict.keys())

    def __eq__(G1, G2):
        """test d'égalité des graphes. Renvoie faux pour deux graphes avec
           G.optimized différent, même si en fait se sont les mêmes graphes.
        """
        if G1.unoriented != G2.unoriented or G1.optimized != G2.optimized:
            return False
        for n in G2:
            if not n in G1: return False
        for n in G1:
            if not n in G2: return False
            if G1[n].dict != G2[n].dict: return False
        return True

    def __repr__(self): return str(self.dict)
    def __str__(self): return str(self.dict)

    def __iter__(self): return iter(self.dict)
    def __next__(self): return next(self.dict)

    def __len__(self):
        """la 'len' d'un dictionnaire est le nombre de noeud"""
        return len(self.dict)

    def __init__(self, nodes=[], edges=[], unoriented=False, optimized=False):
        self.dict = {}
        self.unoriented = unoriented
        self.optimized  = optimized
        for n in nodes: self.add_node(n)
        for e in edges: self.add_edge(*e)

    def draw(self):
        """méthode pour générer un dessin avec graphviz (si installé)"""
        import graphviz

        dot = graphviz.Graph() if self.unoriented else graphviz.Digraph()

        for node in self:
            dot.node(str(node), str(node))

        for src in self:
            for (dst, w) in self[src]:
                if dst != src and (src < dst or not self.unoriented):
                    assert w < inf
                    dot.edge(str(src),str(dst),
                             label=str(w) if w != 1.0 else None)
        return dot

def RandomGraph(nb_nodes,nb_edges,max_w=1,unoriented=False):
    """Construit un graphe aléatoire.
       - nb_nodes: le nombre de noeuds
       - nb_edges: le nombre d'arêtes approximatif (il y en a moins)
       - max_w: le poids maxi sur une arête. Le poids est un entier entre 1
         et max_w. (default: 1)
       - unoriented: graphe non orienté si True (default False)
    """
    from random import randint, uniform
    G = Graph(unoriented=unoriented)
    for i in range(0,nb_nodes):
        G.add_node(i)
    for i in range(0,nb_edges):
        w = randint(1, max_w)
        n1 = randint(0,nb_nodes-1)
        n2 = randint(0,nb_nodes-2)
        if n2 >= n1: n2 += 1
        G.add_edge(n1,n2,w)
    return G
