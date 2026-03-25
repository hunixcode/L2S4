from math import inf

class Line:
    def __init__(self,G,n):
        self.dict = dict()
        self.src = n
        self.G = G

    def __getitem__(self,n):
        if n == self.src: return 0.0
        if self.G.unoriented  and self.G.optimized and n < self.src: return self.G[n][self.src]
        if n in self.dict: return self.dict[n]
        else: return inf

    def __setitem__(self,n,w):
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
        return iter(self.dict.items())

class Graph:
    def add_node(self,n):
        if n not in self.dict: self.dict[n] = Line(self,n)

    def __getitem__(self,n):
        return self.dict[n]

    def __contains__(self,n):
        return n in self.dict

    def add_edge(self,n1,n2,weight=1.0):
        self.add_node(n1)
        self.add_node(n2)
        self[n1][n2] = weight

    def nodes(self):
        return iter(self.dict.keys())

    def __eq__(G1, G2):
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
        return len(self.dict)

    def __init__(self, nodes=[], edges=[], unoriented=False, optimized=False):
        self.dict = {}
        self.unoriented = unoriented
        self.optimized  = optimized
        for n in nodes: self.add_node(n)
        for e in edges: self.add_edge(*e)

    def draw(self):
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

    def bfs(self, start):
        from collections import deque
        visited = []
        seen = {start}
        queue = deque([start])
        while queue:
            n = queue.popleft()
            visited.append(n)
            for (neighbor, _) in self[n]:
                if neighbor not in seen:
                    seen.add(neighbor)
                    queue.append(neighbor)
        return visited

    def dfs(self, start):
        visited = []
        seen = set()
        def _dfs(n):
            seen.add(n)
            visited.append(n)
            for (neighbor, _) in self[n]:
                if neighbor not in seen:
                    _dfs(neighbor)
        _dfs(start)
        return visited

    def dijkstra(self, src, dst=None):
        import heapq
        dist = {n: inf for n in self}
        prev = {n: None for n in self}
        dist[src] = 0
        heap = [(0, src)]
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]: continue
            if u == dst: break
            for (v, w) in self[u]:
                nd = d + w
                if nd < dist[v]:
                    dist[v] = nd
                    prev[v] = u
                    heapq.heappush(heap, (nd, v))
        return dist, prev

    def shortest_path(self, src, dst):
        dist, prev = self.dijkstra(src, dst)
        if dist[dst] == inf: return None
        path = []
        n = dst
        while n is not None:
            path.append(n)
            n = prev[n]
        path.reverse()
        return path

    def floyd_warshall(self):
        nodes = list(self.nodes())
        idx = {n: i for i, n in enumerate(nodes)}
        size = len(nodes)
        dist = [[inf] * size for _ in range(size)]
        next_node = [[None] * size for _ in range(size)]
        for i in range(size):
            dist[i][i] = 0
        for u in self:
            for (v, w) in self[u]:
                i, j = idx[u], idx[v]
                if w < dist[i][j]:
                    dist[i][j] = w
                    next_node[i][j] = v
        for k in range(size):
            for i in range(size):
                for j in range(size):
                    if dist[i][k] + dist[k][j] < dist[i][j]:
                        dist[i][j] = dist[i][k] + dist[k][j]
                        next_node[i][j] = next_node[i][k]
        return dist, next_node, nodes

    def shortest_path_fw(self, src, dst):
        dist, next_node, nodes = self.floyd_warshall()
        idx = {n: i for i, n in enumerate(nodes)}
        i, j = idx[src], idx[dst]
        if dist[i][j] == inf: return None
        path = [src]
        while path[-1] != dst:
            path.append(next_node[idx[path[-1]]][j])
        return path

    def kruskal(self):
        from uf import Point
        edges = []
        seen = set()
        for u in self:
            for (v, w) in self[u]:
                key = (min(u, v), max(u, v)) if self.unoriented else (u, v)
                if key not in seen:
                    seen.add(key)
                    edges.append((w, u, v))
        edges.sort()
        points = {n: Point(n) for n in self}
        mst = Graph(unoriented=True)
        for n in self:
            mst.add_node(n)
        for (w, u, v) in edges:
            if points[u].union(points[v]):
                mst.add_edge(u, v, w)
        return mst

def RandomGraph(nb_nodes,nb_edges,max_w=1,unoriented=False):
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

def Maze(rows, cols):
    from random import random
    from Drawing import Drawing

    G = Graph(unoriented=True)
    for i in range(rows):
        for j in range(cols):
            G.add_node((i, j))
            if j + 1 < cols:
                G.add_edge((i, j), (i, j + 1), random())
            if i + 1 < rows:
                G.add_edge((i, j), (i + 1, j), random())

    mst = G.kruskal()

    tree = Graph(unoriented=True)
    for n in mst:
        tree.add_node(n)
    for u in mst:
        for (v, _) in mst[u]:
            tree.add_edge(u, v, 1)

    dist1, _ = tree.dijkstra((0, 0))
    start = max(dist1, key=dist1.get)
    dist2, _ = tree.dijkstra(start)
    end = max(dist2, key=dist2.get)

    mst_edges = set()
    for u in mst:
        for (v, _) in mst[u]:
            mst_edges.add((min(u, v), max(u, v)))

    d = Drawing(cols, rows)
    d.line(0, 0, cols, 0)
    d.line(0, rows, cols, rows)
    d.line(0, 0, 0, rows)
    d.line(cols, 0, cols, rows)

    for i in range(rows):
        for j in range(cols):
            if i + 1 < rows:
                e = (min((i, j), (i + 1, j)), max((i, j), (i + 1, j)))
                if e not in mst_edges:
                    d.line(j, i + 1, j + 1, i + 1)
            if j + 1 < cols:
                e = (min((i, j), (i, j + 1)), max((i, j), (i, j + 1)))
                if e not in mst_edges:
                    d.line(j + 1, i, j + 1, i + 1)

    si, sj = start
    ei, ej = end
    d.point((sj + 0.5, si + 0.5), color="green", r=0.3)
    d.point((ej + 0.5, ei + 0.5), color="red", r=0.3)
    d.show()

    return mst, start, end

if __name__ == '__main__':
    G = Graph(edges=[(0,1),(0,2),(1,3),(1,4),(2,5),(2,6)])
    print("BFS:", G.bfs(0))
    print("DFS:", G.dfs(0))

    G2 = Graph(edges=[(0,1,2),(0,2,4),(1,2,1),(1,3,7),(2,4,3),(3,5,1),(4,3,2),(4,5,6)])
    print("Dijkstra 0->5:", G2.shortest_path(0, 5))
    print("Floyd-Warshall 0->5:", G2.shortest_path_fw(0, 5))

    G3 = Graph(unoriented=True, edges=[(0,1,4),(0,2,3),(1,2,1),(1,3,2),(2,3,4),(3,4,2),(4,5,6)])
    mst = G3.kruskal()
    print("Kruskal MST edges:", [(u, v, w) for u in mst for (v, w) in mst[u] if u < v])

    Maze(10, 15)
