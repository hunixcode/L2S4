class Drawing:
    def __init__(self,L,H):
        """Creation d'une aire de dessin de taille LxH"""
        import matplotlib.pyplot as plt

        plt.clf()
        plt.axis('off')
        plt.subplots_adjust(left=0, right=1, top=1, bottom=0)
        plt.margins(1/L, 1/H)
        self.plt = plt

    def line(self,*args,style="k",**kargs):
        """line(x1,y1,x2,y2,...) relie les points avec une ligne noire.
        Paramètres optionnels: le style de la méthode plot de matplotlib
        ('k' pour noir, 'b' pour bleu, etc. et tous les paramètres de plot,
        comme linewidth"""
        xs = [ args[2*i] for i in range(0,len(args) // 2)]
        ys = [ args[2*i+1] for i in range(0,len(args) // 2)]
        self.plt.plot(xs,ys,style,**kargs)

    def point(self,p,color="black",r=1/3):
        """point((x,y), color="black", r=1/3) dessine un point rond avec
           la couleur et le rayon indiqué"""
        from matplotlib.patches import Circle
        (x,y) = p
        self.plt.gca().add_patch(Circle((x,y),
                                        radius=r,
                                        facecolor=color))
    def show(self):
        """affiche le dessin"""
        self.plt.show()

# example
if __name__ == "__main__":
    d = Drawing(10,10)
    d.line(0,0,10,10,linewidth=4)
    d.line(0,10,10,0,linewidth=4)
    d.point((5,5),color="green")
    d.show()
