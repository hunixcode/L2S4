class Tree:
    
    def __init__(self, value, left: any = None, right: any = None):
        self.is_empty = (value == None)
        if value != None:
            self.value = value
            if left:
                self.left = left
            else:
                self.left = None
            if right:
                self.right = right
            else:
                self.right = None

    def search(self, x):
        c = self.key()
        if x < c:
            if self.left:
                return self.left.search(x)
            else:
                return None
        elif x > c:
            if self.right:
                return self.right.search(x)
            else:
                return None
        else:
            return self.ret()

    def balance(self, maxHeight: int = 2):
        difference = heightAVLH(self.left) - heightAVLH(self.right)
        if difference > maxHeight:
            ...
        elif difference < maxHeight:
            ...

    def checkOrder(self, mini=None, maxi=None):
        if self.is_empty:
            return
        c = self.key()
        if mini and c <= mini:
            assert False
        if maxi and c >= maxi:
            assert False
        if self.left:
            self.left.checkOrder(mini, c)
        if self.right:
            self.right.checkOrder(c, maxi)

def heightAVLH(tree):
    if tree:
        return tree.height
    return 0 

def widthAVLS(tree):
    if tree:
        return tree.size
    return 0

class Map(Tree):
    def key(self):
        return self.value[0]
    def ret(self):
        return self.value[1]

class AVLH(Tree):
    def __init__(self, value, left: any = None, right: any = None):
        Tree.__init__(self, value, left, right)
        self.height = 1 + max(heightAVLH(left), heightAVLH(right))
    def check(self):
        self.checkOrder()

class AVLS(Tree):
    def __init__(self, value, left: any = None, right: any = None):
        Tree.__init__(self, value, left, right)
        self.size = 1 + widthAVLS(left) + widthAVLS(right)