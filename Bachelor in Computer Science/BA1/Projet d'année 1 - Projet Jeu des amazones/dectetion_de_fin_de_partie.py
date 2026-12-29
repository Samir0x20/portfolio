"""
Nom : Azmar
Prénom : Samir
Matricule : 503446
Section : INFO
"""

from constantes import *
from math import *


class Dectetion:
    def __init__(self):
        self.labels = []
        self.dict_id = {}
        self.dict_figures = {}

    def coup_to_tuple(self, coup, taille):
        """Traduit le coup en format string en tuple (ligne, colonne). La fonction renvoie None si le coup n’est
    pas valide. Le paramètre taille correspond à la taille du plateau et le paramètre coup
    représente une case du plateau sous forme de string, tel que a8 ou e10."""

        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        if lettres.index(coup[0]) <= taille and 0 < int(coup[1:]) <= taille:
            return (int(coup[1:]) - 1), lettres.index(coup[0])


    def decteter(self, grid, pos_blanc, pos_noir ):
        """
        Fonction qui dectete si la partie peut etre terminé avant que toutes les reines sont bloquées

        :param grid: plateau, liste de sous listes
        :param pos_blanc: liste des positions du joueur blanc en forme de string (ex: a1)
        :param pos_noir: liste des positions du joueur noir en forme de string (ex: a1)
        :return: True ou False, le nombres de coup que le joueur blanc peut jouer, le nombres de coup que le joueur noir peut jouer
        """
        self.label_all_components(grid)
        self.trouver_points()
        blanc_stuck = 0
        noir_stuck = 0
        coup_blanc = 0
        coup_noir = 0

        for i in self.dict_id:  # parcoure toutes les composantes connexes du plateau
            C = self.quickhull(self.dict_id[i])
            self.trouver_composantes(C)  # verifie si la composante connexe est un triangle ou ligne ou rectangle

            for blanc in pos_blanc:  # verifie si reine blanche est dans un triangle ou une ligne ou un rectangle
                if self.coup_to_tuple(blanc, len(grid)) in self.dict_id[i] and self.dict_figures[i] in ("Rectangle", "Ligne", "Triangle"):
                    if self.verify_reine(self.dict_id[i], grid):
                        blanc_stuck += 1
                        coup_blanc += len(self.dict_id[i]) - 1

            for noir in pos_noir:  # verifie si reine noire est dans un triangle ou une ligne ou un rectangle
                if self.coup_to_tuple(noir, len(grid)) in self.dict_id[i] and self.dict_figures[i] in ("Rectangle", "Ligne", "Triangle"):
                    if self.verify_reine(self.dict_id[i], grid):
                        noir_stuck += 1
                        coup_noir += len(self.dict_id[i]) - 1

        if blanc_stuck == len(pos_blanc) and noir_stuck == len(pos_noir):  # si toutes les reines sont isolées et sont dans un triangle ou un rectangle ou une ligne
            self.dict_id = {}
            self.dict_figures = {}

            return True, coup_blanc, coup_noir

        self.dict_id = {}
        self.dict_figures = {}
        return False, coup_blanc, coup_noir

    def verify_reine(self, pos_conexe, grid):
        """
        fonction qui verifie si une seule reine est dans une triangle, rectangle, ligne
        :param pos_conexe: tous les points de la composante
        :param grid: plateau
        :return: bool
        """
        vrai = 0
        for i in pos_conexe:
            if grid[i[0]][i[1]] == JOUEUR_BLANC or grid[i[0]][i[1]] == JOUEUR_NOIR:
                vrai += 1

        if vrai > 1:
            return False
        return True

    def trouver_composantes(self, C):
        """
        Fonction qui determine si la composante connexe est un triangle/rectangle/ligne

        :param C: liste des points des côtés de la composante connexe
        :return: None
        """

        if len(C) == 2 or len(C) == 1:
            self.dict_figures[self.labels[C[0][0]][C[0][1]]] = "Ligne" #utiliser l'id de la composante pour indiquer la forme

        elif len(C) == 4:
            if self.trouver_rectangle(C):
                self.dict_figures[self.labels[C[0][0]][C[0][1]]] = "Rectangle"

        elif len(C) == 3:
            if self.trouver_pentes_triangle(C)[0] and self.trouver_triangle(C):
                self.dict_figures[self.labels[C[0][0]][C[0][1]]] = "Triangle"


    def trouver_triangle(self, points):
        """
        Fonction qui verifie si le triangle est vide

        :param points: liste des points des côtés de la composante connexe
        :return: False or True
        """
        points.sort()

        pente = self.trouver_pentes_triangle(points)[1]
        triangle_vide = False

        if [-1, 0, 1] == pente: #verifie si le triangle est de type 1
            niveau = abs(points[0][0] - points[2][0])+1 #calcule le niveau en fonction des x
            if int(niveau**2) == len(self.dict_id[self.labels[points[0][0]][points[0][1]]]):
                triangle_vide = True

        elif [-1, 1, inf] == pente: #verifie si le triangle est de type 1
            niveau = abs(points[0][1] - points[1][1])+1 #calcule le niveau en fonction des y
            if int(niveau**2) == len(self.dict_id[self.labels[points[0][0]][points[0][1]]]):
                triangle_vide = True

        elif [-1, 0, inf] == pente or [0, 1, inf] == pente: #verifie si le triangle est de type 2
            niveau = abs(points[0][0] - points[2][0])+1
            count = 0

            for i in range(niveau + 1):
                count += i

            if int(count) == len(self.dict_id[self.labels[points[0][0]][points[0][1]]]):
                triangle_vide = True

        return triangle_vide


    def trouver_pentes_triangle(self, points):
        """
        Fonction qui determine le type de triangle et son sens

        :param points: liste des points des côtés de la composante connexe
        :return: Booleen, liste de pentes des côtés du triangle
        """
        pente_triangle = []
        n = 0

        while n <= 2:
            if n != 2: #verifie la pente entre le point AB et BC
                if (points[n + 1][1] - points[n][1]) != 0:
                    pente = (points[n + 1][0] - points[n][0]) / (points[n + 1][1] - points[n][1])

                    if pente == 1 or pente == -1 or pente == 0:
                        pente_triangle.append(int(pente))
                    n += 1

                elif (points[n + 1][1] - points[n][1]) == 0:
                    pente_triangle.append(inf)
                    n += 1

            elif n == 2:  #verifie la pente entre le point CA
                if (points[0][1] - points[n][1]) != 0:
                    pente = (points[0][0] - points[n][0]) / (points[0][1] - points[n][1])

                    if pente == 1 or pente == -1 or pente == 0:
                        pente_triangle.append(int(pente))
                    n += 1

                elif (points[0][1] - points[n][1]) == 0 :
                    pente_triangle.append(inf)
                    n += 1

        figure_triangle = False
        pente_triangle.sort()

        if pente_triangle == [-1, 1, inf] or pente_triangle == [-1, 0, 1] or pente_triangle == [0, 1, inf] or \
                pente_triangle == [-1, 0, inf]:
            figure_triangle = True

        return figure_triangle, pente_triangle

    def trouver_rectangle(self, points):
        """
        Fonction qui verifier si le rectangle est vide, c'est a dire qu'il n'y a pas de FLECHE a l'interiur du rectangle

        :param points:
        :return: booleen
        """
        figure_vide = True

        for x in range(0, abs(points[0][1] - points[1][1]), 1):
            for y in range(0, abs(points[0][0] - points[1][0]), 1):
                if self.labels[points[0][0] + y][points[0][1] + x] != self.labels[points[0][0]][points[0][1]]:
                    figure_vide = False

        return figure_vide

    def label_all_components(self, grid):
        id = 0
        self.labels = self.empty_liste(len(grid))

        for x in range(len(grid)):
            for y in range(len(grid)):

                if grid[y][x] != FLECHE and self.labels[y][x] == 0:
                    id += 1
                    self.label_component(grid, id, self.labels, x, y)

    def label_component(self, grid, id, labels, x, y):
        self.labels[y][x] = id
        pos = [(1, -1), (1, 1), (1, 0), (0, -1), (0, 1), (-1, -1), (-1, 0), (-1, 1)]

        for direction in pos:

            if (0 <= (x + direction[0]) < (len(grid))) and (0 <= (y + direction[1]) < (len(grid))):
                x_2 = x + direction[0]
                y_2 = y + direction[1]

                if grid[y_2][x_2] != FLECHE and self.labels[y_2][x_2] == 0:
                    self.label_component(grid, id, self.labels, x_2, y_2)


    def empty_liste(self, size):
        """
        Fonction qui return une liste de sous liste de taille N x N et la liste de sous liste comporte que des 0

        :param size:
        :return: une liste de sous_liste
        """
        liste = []

        for i in range(size):

            sous_liste = [0] * size
            liste.append(sous_liste)

        return liste

    def verify_first_move(self, plateau):

        for y in range(len(plateau)):
            for x in range(len(plateau)):
                if plateau[y][x] == FLECHE:
                    return True
        return False

    def trouver_points(self):
        """
        Fonction qui crée le dictionnaire, id est la key - valeur de la key = liste de toutes les points de la composante connexe

        :return: None
        """

        for x in range(len(self.labels)):
            for y in range(len(self.labels)):

                if self.labels[y][x] not in self.dict_id and self.labels[y][x] != 0:
                    self.dict_id[self.labels[y][x]] = []
                    self.dict_figures[self.labels[y][x]] = ""

                if self.labels[y][x] != 0 and (y, x) not in self.dict_id[self.labels[y][x]]  :
                    self.dict_id[self.labels[y][x]].append((y, x))

    def trouver_S(self, S, C):
        """
        Fontion qui separe l'ensemble S en deux sous ensembles

        :param S: l'ensemble
        :param C: point A et B de la droite
        :return: liste des points gauche et droit d'une droite
        """
        S_gauche = []
        S_droite = []

        for point in S:
            if point[1] != C[0][1] and C[1][1] != C[0][1]: #verifie si le point est a gauche ou droit de la droite AB

                pente_point_a = (point[0] - C[0][0]) / (point[1] - C[0][1])
                pente_a_b = (C[1][0] - C[0][0]) / (C[1][1] - C[0][1])

                if pente_point_a < pente_a_b:
                    S_gauche.append(point)
                elif pente_point_a > pente_a_b:
                    S_droite.append(point)

            elif point[1] == C[0][1] and point != C[1] and C[0][1] != C[1][1]: #verifie si le point est sur le meme abscisse du point A
                if C[0][0] < point[0]:
                    S_droite.append(point)
                elif C[0][0] > point[0]:
                    S_gauche.append(point)

            elif point[1] == C[1][1] and point != C[0] and C[0][1] != C[1][1]: #verifie si le point est sur le meme abscisse du point B
                if C[1][0] > point[0]:
                    S_droite.append(point)
                elif C[1][0] < point[0]:
                    S_gauche.append(point)

        return S_gauche, S_droite

    def trouver_c(self, S, C):
        """
        Fonction qui trouve le point le plus eloigné de le droite ab

        :param S: ensemble
        :param C: le point a et b de la droite
        :return: le point c le plus eloigne de a et b
        """
        droite_1 = sqrt((C[-1][1] - C[-2][1]) ** 2 + (C[-1][0] - C[-2][0]) ** 2) #longueur de la droite ab
        perimetre = 0
        c = ()

        for i in S:
            droite_2 = sqrt((i[1] - C[-2][1]) ** 2 + (i[0] - C[-2][0]) ** 2) #longueur de la droite ai
            droite_3 = sqrt((i[1] - C[-1][1]) ** 2 + (i[0] - C[-1][0]) ** 2) #longueur de la droite bi

            if (droite_1 + droite_2 + droite_3) > perimetre:
                perimetre = droite_1 + droite_2 + droite_3
                c = i

        return c

    def quickhull(self, S):
        if len(S) > 1:
            C = [S[0], S[-1]]
            S_0, S_1 = self.trouver_S(S, C)
            self.find_hull(S_0, C[0], C[1], C)
            self.find_hull(S_1, C[1], C[0], C)

        else:
            C = S

        return C

    def find_hull(self, S, a, b, C):
        if len(S) == 0:
            return None

        c = self.trouver_c(S, C)
        C.append(c)
        S_1 = self.trouver_S(S, [a, c])[0]
        S_2 = self.trouver_S(S, [b, c])[1]
        self.find_hull(S_1, a, c, C)
        self.find_hull(S_2, c, b, C)

