#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Created on Wed Mar 18 15:10:55 2026

@author: raffalli
"""

class Arbre:
    def __init__(self,v=None,g=None,d=None):
        if v is None and (g is not None or d is not None):
            raise ValueError("empty tree with son")
        self.is_empty = (v==None)
        if v != None:
            self.val = v
            # ATTENTION il faut self.__class__ pour créer dans la bonne class.
            self.g = g if g else self.__class__(v = None)
            self.d = d if d else self.__class__(v = None)
        self.update()
        self.balance()

    def  cherche(self,x):
        if self.is_empty: return None
        c = self.clef()
        if x < c: return self.g.cherche(x)
        elif x > c: return self.d.cherche(x)
        else: return self.ret()

    def clef(self):
        """donne la clef pour comparaison"""
        return self.val
    def ret(self):
        """donne la valeur à retourner"""
        return True
    def group(self,v,args):
        assert len(args) == 0
        return v

    def weight():
        """donne la taille ou la hauteur suivent le type d'arbre"""
        pass
    def update():
        """mise à jour de la taiile ou la hauteur"""
        pass

    def insert(self,v,*args):
        """insert la clef v dans l'arbre, avec une valeur associée dans
           le cas des map"""
        if self.is_empty:
            return self.__class__(v=self.group(v,args))
        c = self.clef()
        if v < c:
            new_g = self.g.insert(v, *args)
            return self.__class__(v=self.val, g=new_g, d=self.d)
        elif v > c:
            new_d = self.d.insert(v, *args)
            return self.__class__(v=self.val, g=self.g, d=new_d)
        else:
            return self.__class__(v=self.group(v, args), g=self.g, d=self.d)

    def join(self,other):
        """self.join(other) renvoie la réunion des deux arbres, si toutes
           les clefs de self sont < aux clefs de other"""
        if self.is_empty: return other
        if other.is_empty: return self
        if self.weight() >= other.weight():
            return self.__class__(v=self.val, g=self.g, d=self.d.join(other))
        else:
            return self.__class__(v=other.val, g=self.join(other.g), d=other.d)

    def supprime(self,v):
        """supprime la clef v de l'arbre (ne fait rien si la clef n'est pas
        présente"""
        if self.is_empty: return self
        c = self.clef()
        if v < c:
            new_g = self.g.supprime(v)
            return self.__class__(v=self.val, g=new_g, d=self.d)
        elif v > c:
            new_d = self.d.supprime(v)
            return self.__class__(v=self.val, g=self.g, d=new_d)
        else:
            return self.g.join(self.d)

    def checkOrder(self, mini = None, maxi= None):
        """vérifie que l'arbre est bien ordonné pour debug"""
        if self.is_empty: return
        if mini and self.clef() <= mini: assert False
        if maxi and self.clef() >= maxi: assert False
        self.g.checkOrder(mini = mini, maxi = self.clef())
        self.d.checkOrder(mini = self.clef(), maxi = maxi)

    def balance(self):
        """blance un arbre, méthode virtuelle"""
        pass

    def rotD(self):
        """rotation droite en place"""
        B = self.g
        self.val, B.val = B.val, self.val
        D = B.g
        E = B.d
        C = self.d
        B.g = E
        B.d = C
        B.update()
        B.balance()
        self.g = D
        self.d = B
        self.update()

    def rotG(self):
        """rotation gauche en place"""
        C = self.d
        self.val, C.val = C.val, self.val
        E = C.g
        F = C.d
        B = self.g
        C.g = B
        C.d = E
        C.update()
        C.balance()
        self.g = C
        self.d = F
        self.update()

    def dblRotD(self):
        """double rotation droite"""
        self.g.rotG(); self.rotD()

    def dblRotG(self):
        """double rotation gauche"""
        self.d.rotD(); self.rotG()

    def __repr__(self):
        if self.is_empty: return ""
        return f"[{repr(self.g)}|{repr(self.val)}|{repr(self.d)}]"

class AVLH(Arbre):
    """AVL avec hauteur"""
    delta = 2

    def hauteur(self): return self.h
    def weight(self): return self.h

    def update(self):
        """mise à jour de la hauteur"""
        if self.is_empty: self.h = 0
        else: self.h = 1 + max(self.g.hauteur(), self.d.hauteur())

    def check(self):
        """teste toutes les propriétés de l'arbre"""
        self.checkOrder()
        def fn(self):
            if self.is_empty: return 0
            hg = fn(self.g)
            hd = fn(self.d)
            assert abs(hg - hd) <= AVLH.delta
            assert self.h == 1 + max(hg, hd)
            return self.h
        fn(self)

    def balance(self):
        """balance un arbre avec rotation ou oduble rotation"""
        if self.is_empty: return
        hg = self.g.hauteur()
        hd = self.d.hauteur()
        if hg - hd > AVLH.delta:
            if self.g.g.hauteur() >= self.g.d.hauteur():
                self.rotD()
            else:
                self.dblRotD()
        elif hd - hg > AVLH.delta:
            if self.d.d.hauteur() >= self.d.g.hauteur():
                self.rotG()
            else:
                self.dblRotG()

class AVLT(Arbre):
    """AVL avec taiile"""
    from math import sqrt
    alpha = 3
    beta = 2

    def taille(self): return self.t
    def weight(self): return self.t

    def update(self):
        """mise à jour de la traille de l'arbre"""
        if self.is_empty: self.t = 0
        else: self.t = self.g.taille() + self.d.taille() + 1

    def check(self):
        """vérifie toutes les propriétés de l'arbre"""
        self.checkOrder()
        def fn(self):
            if self.is_empty: return 0
            tg = fn(self.g)
            td = fn(self.d)
            assert tg + td <= 1 or (td <= AVLT.alpha*tg and
                                    tg <= AVLT.alpha * td)
            assert self.t == tg + td + 1
            return self.t
        fn(self)

    def balance(self):
        """balance un arbre avec rotation ou double rotation"""
        if self.is_empty: return
        tg = self.g.taille()
        td = self.d.taille()
        if tg + td <= 1: return
        if td > AVLT.alpha * tg:
            if self.d.g.taille() < AVLT.beta * self.d.d.taille():
                self.rotG()
            else:
                self.dblRotG()
        elif tg > AVLT.alpha * td:
            if self.g.d.taille() < AVLT.beta * self.g.g.taille():
                self.rotD()
            else:
                self.dblRotD()

# Les arbres avec la clef et le ret par défaut sont des sets
class SetH(AVLH):
    pass
class SetT(AVLT):
    pass

# pour faire des maps, on change clef et ret
class MapH(AVLH):
    def clef(self): return self.val[0]
    def ret(self): return self.val[1]
    def group(self,v,args):
        assert len(args) == 1
        return (v,args[0])

class MapT(AVLT):
    def clef(self): return self.val[0]
    def ret(self): return self.val[1]
    def group(self,v,args):
        assert len(args) == 1
        return (v,args[0])

T0 = SetH()
for i in range(100): T0=T0.insert(i)
T0.check()
T1 = SetT()
for i in range(100): T1 = T1.insert(i)
T1.check()
T2 = SetH()
for i in range(100,-1,-1): T2=T2.insert(i)
T2.check()
T3 = SetT()
for i in range(100,-1,-1): T3 = T3.insert(i)
T3.check()

NB=100000
MAXI = NB **2
from random import randint

M0 = MapH()
L0 = {}
for i in range(NB):
    k = randint(0,MAXI); v =randint(0,MAXI)
    M0 = M0.insert(k,v)
    L0[k] = v
M0.check()
for k in L0:
    assert M0.cherche(k) == L0[k]
for v in L0:
    if randint(0,1): M0 = M0.supprime(v)
M0.check()

M1 = MapT()
L1 = {}
for i in range(NB):
    k = randint(0,MAXI); v =randint(0,MAXI)
    M1 = M1.insert(k,v)
    L1[k] = v
M1.check()
for k in L1:
    assert M1.cherche(k) == L1[k]
for v in L1:
    if randint(0,1): M1 = M1.supprime(v)
M1.check()
