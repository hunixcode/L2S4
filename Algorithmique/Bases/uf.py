class Point:
    def __init__(self, data):
        self.data = data; self.next = None; self.rank = 0

    def find(self):
        if self.next:
            n = self.next.find()
            if n != self.next: self.next = n
            return n
        return self

    def union(self,other):
        a = self.find(); assert a.next == None
        b = other.find(); assert b.next == None
        if a == b: return False
        if a.rank < b.rank: a.next = b
        else: b.next = a
        if a.rank == b.rank: a.rank += 1
        return True

    def __lt__(self, other):
        return self.data < other.data

    def __le__(self, other):
        return self.data <= other.data

    def __gt__(self, other):
        return self.data > other.data

    def __ge__(self, other):
        return self.data >= other.data

    def __eq__(self, other):
        return self.data == other.data

    def __ne__(self, other):
        return self.data != other.data

    def __hash__(self):
        return hash(self.data)

    def __str__(self):
        return str(self.data)

    def __repr__(self):
        return repr(self.data)
