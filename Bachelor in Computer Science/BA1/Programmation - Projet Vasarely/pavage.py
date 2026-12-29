import turtle
from deformation import deformation
from math import pi, sin, cos,fabs

def hexagone(point, longueur, col, centre, rayon):
    """Auteur : Azmar Samir
       Date : 24/10/2019
       But du programme:
       Le programme suivant dessine un hexagone normal ou un hexagone deformé(a l'aide de la fonction deformation)
       Entrées :
         point : coordonnées (x, y) du centre de l'hexagone
         longueur : longueur de tous les sommets vers le centre de l'hexagone
         col : remplit d'une couleur qu'un losange forme dans un hexagone
         Centre : centre de la sphere
         rayon : rayon de la sphere
        """
    angle = 0
    z1 = 0
    angle1 = 2 * (pi / 3)
    b = 0
    centre_x = point[0]
    centre_y = point[1]
    turtle.up()
    #où la tortue va commence a dessiner l'hexagone(son centre):
    turtle.goto(deformation((point[0], point[1] ,z1), centre, rayon)[0], deformation((point[0], point[1], z1), centre, rayon)[1])
    turtle.down()
    for i in range(3):#dessine un hexagone
        turtle.color(col[b])
        turtle.begin_fill()
        for i in range(4): #dessine un losange
            x1 = centre_x + (longueur * cos(angle))
            y1 = centre_y + (longueur * sin(angle))
            turtle.goto(deformation((x1 ,y1, z1), centre, rayon)[0] ,deformation((x1, y1, z1), centre, rayon)[1])
            centre_x += longueur * cos(angle)
            centre_y += longueur * sin(angle)
            angle += angle1
            angle1 = pi - angle1
        angle -= 2 * (pi / 3)
        b += 1
        turtle.end_fill()


def pavage(inf_gauche, sup_droit, longueur, col, centre, rayon):
    """
    Auteur : Azmar Samir
    Date : 24/10/2019
    But du programme:
    Le programme suivant dessine un pavage d'hexagone et une sphere fait d'hexagone
     Entrées :
      inf_gauche : coordonnée de la partie inférieur gauche du pavage
      sup_droit : coordonnée de la partie supérieur droit du pavage
      longueur : longueur de tous les sommets vers le centre de l'hexagone
      col : remplit d'une couleur qu'un losange forme dans un hexagone
      centre : centre de la sphere
      rayon : rayon de la sphere
    Sorties : la distance entre hexagone, le nombre d'hexagone, le nombre de ligne d'hexagone, des points
    """
    ligne = 0
    DISTANCE_ENTRE_HEXAGONE = 3 * longueur
    NOMBRES_HEXAGONES = round((sup_droit[0] - inf_gauche[0]) / (longueur + (longueur * cos(pi / 3))))
    LIGNES = (fabs(inf_gauche[1]) + fabs(sup_droit[1])) / (longueur * cos(pi / 3) * 2)
    y = 0
    turtle.up()
    turtle.goto(inf_gauche[0], inf_gauche[1]) #où la tortue va commencer le pavage
    turtle.down()
    while ligne < fabs(LIGNES):
        x = 0
        for i in range(NOMBRES_HEXAGONES + 1): #dessine la partie inferieur de la x eme ligne d'hexagone
            point = (inf_gauche[0] + x , inf_gauche[1] + y ) #nouveau point apres chaque hexagone
            hexagone(point, longueur, col, centre, rayon) #dessine un hexagone de point different du précédent
            x += DISTANCE_ENTRE_HEXAGONE #augmente x apres chaque hexagone
        x = 0
        for i in range(NOMBRES_HEXAGONES): #dessine la partie superieur de la x eme ligne d'hexagone
            #nouveau point apres chaque hexagone avec un deplacement en y :
            point = (inf_gauche[0] + x + (longueur + (longueur *cos(pi / 3))), y + inf_gauche[1] + (longueur * cos(pi / 6)))
            hexagone(point,longueur,col,centre,rayon) #dessine un hexagone de point different du précédent
            x += DISTANCE_ENTRE_HEXAGONE #augmente x apres chaque hexagone
        y += 2* (longueur*cos(pi/6)) #augmente y apres chaque ligne
        ligne += 1

turtle.speed(0)
x = y = int(input("inf_gauche =" ,))
x1 = y1 = int(input("sup_droit =" ,))
longueur = int(input("longueur =" ,))
col1 = str(input("couleur 1 =" ,))
col3 = str(input("couleur 2 =" ,))
col2 = str(input("couleur 3 =" ,))
xc = int(input("centre_x =" ,))
yc = int(input("centre_y =" ,))
zc = int(input("centre_z =" ,))
rayon = float(input("rayon =" ,))
pavage((x, y), (x1, y1), longueur, (col1, col2, col3), (xc, yc, zc), rayon)
turtle.getcanvas().postscript(file="pavage.eps")
turtle.done()

