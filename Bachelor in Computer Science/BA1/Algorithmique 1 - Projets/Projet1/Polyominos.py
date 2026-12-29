import sys

class Ma_matrice:
    """Classe contenant une matrice sous forme de liste de listes et des méthodes qui performent
    des opérations sur la matrice."""

    def __init__(self, liste):
        """Input: liste de listes contenant la matrice 
        Doit contenir la variable self.matrice = liste
        La matrice doit être recentrée lors de l'initialisation de l'objet en utilisant translation_haut_gauche(self)"""

        self.matrice = liste
        self.translation_haut_gauche()
 


    def colonne(self, col_index):
        """ Input: col_index est un int
        Output = colonne col_index de self.matrice sous forme de liste"""

        list_colonne = []

        for i in range(len(self.matrice)):
            list_colonne.append(self.matrice[i][col_index])

        return list_colonne

    def rotation_horaire(self):
        """Output = objet de la classe Ma_matrice dont la matrice est la rotation horaire de 
        90 degrés de self.matrice. La nouvelle matrice doit également être translatée en haut à 
        gauche en utilisant translation_haut_gauche(self).
        Attention, self.matrice reste inchangée."""

        n_colonne = len(self.matrice)
        self.matrice_final = []
        m = self.matrice[::-1]
        matrice_inter = Ma_matrice(m)
        for i in range(n_colonne):
            self.matrice_final.append(matrice_inter.colonne(i))


        self.matrice_rot = Ma_matrice(self.matrice_final)
        self.matrice_rot.translation_haut_gauche()
        return self.matrice_rot


    def reflexion_axe_horizontal(self):
        """Output = objet de la classe Ma_matrice dont la matrice est la réflexion sur l'axe horiontal  
        de self.matrice. La nouvelle matrice doit également être translatée en haut à 
        gauche en utilisant translation_haut_gauche(self).
        Attention, self.matrice reste inchangée."""

        matrice = self.matrice[::-1]
        m = Ma_matrice(matrice)
        return m

    def translation_haut(self, n):
        """Fonction interne qui translate circulairement vers le haut self.matrice par n lignes
        Pas de output"""

        x = 0
        while x < n:
            if 1 not in self.matrice[0]: #verifie si un 1 se trouve dans la premiere sous liste.
                for i in range(len(self.matrice) - 1): #permute chaque sous liste d'indice [i] de self.matrice.
                    self.matrice[i], self.matrice[i + 1] = self.matrice[i + 1], self.matrice[i]
                x += 1
            else :
                x = n

    def translation_gauche(self, n):
        """Fonction interne qui translate circulairement vers la gauche self.matrice par n colonnes
        Pas de output"""

        x = 0
        while x < n:
            if 1 not in self.colonne(0): #verifie si un 1 se trouve dans la premiere colonne.
                for i in range(len(self.matrice[0]) - 1):
                    for u in range(len(self.matrice[0])): #permute chaque element d'une sous liste d'indice [u][i] de n colonne.
                        self.matrice[u][i], self.matrice[u][i + 1] = self.matrice[u][i + 1], self.matrice[u][i]

                x += 1
            else :
                x = n




    def translation_haut_gauche(self):
        """Fonction interne qui recentre self.matrice de telle manière que ni la première colonne
        ni la première ligne ne contiennent que des 0. 
        Cette opération est nécessaire pour ne pas avoir en double certaines variantes d'une pièce 
        après rotations/réflexions dans la classe Piece.
        Pas de output"""

        self.translation_haut(len(self.matrice))
        self.translation_gauche(len(self.matrice))



class Piece:
    """Classe définissant un polyomino, contenant son nom et la liste de matrices pour 
    toutes ses variantes dues à des rotations et réflexions."""

    def __init__(self, nom, variante):
        """ Input: nom = 1 caractère ASCII sous forme de string
                   variante = objet de classe Ma_matrice.
        Toutes ses rotations/réflexions différentes doivent être ajoutées dans la
        liste self.liste_variantes"""

        self.nom = nom
        self.liste_variantes = []
        self.ajout_variante(variante.matrice)
        for i in range(4):
            rotation = variante.rotation_horaire() #fait la rotation horaire de la piece.
            reflexe = variante.reflexion_axe_horizontal() #fait la reflexion de la piece.
            if rotation not in self.liste_variantes:
                self.ajout_variante(rotation.matrice) #ajoute cette piece si pas dans liste_variantes.

            if reflexe not in self.liste_variantes:
                self.ajout_variante(rotation.reflexion_axe_horizontal().matrice) #ajoute cette piece si pas dans liste_variantes.

            variante = rotation


    def ajout_variante(self, nouvelle_variante):
        """Ajoute l'objet nouvelle_variante de la classe Ma_matrice à la liste self.liste_variantes
        si elle n'y est pas encore.
        Pas de output"""

        if nouvelle_variante not in self.liste_variantes:
            self.liste_variantes.append(nouvelle_variante)


class Tableau:
    """Classe définissant un tableau"""

    def __init__(self, dimensions, liste_pieces):
        """Input: dimensions = tuple de 2 integers contenant la hauteur = dimensions[0] et la largeur du tableau = dimensions[1]
                  liste_pieces = liste d'objets de la classe piece
            Les variables suivantes doivent être contenues dans la classe:
            - liste_pieces
            - hauteur = hauteur du tableau
            - largeur = largeur du tableau
            - tableau = matrice sous forme de liste de listes de strings de longueur 1.
            Lorsque le tableau est initialisé, il est vide et ne contient que des espaces. 
            - Pos_pieces = liste de même longueur que liste_pieces. 
            Si pièce i n'est pas placée sur le tableau, Pos_pieces[i] = []
            Si pièce i est placée sur le tableau, Pos_pieces[i] = [x,y] où x et y sont les coordonnées 
            sur le tableau du coin en haut à gauche de la sous matrice de la variante ajoutée de la pièce
            """
        self.hauteur = dimensions[0]
        self.largeur = dimensions[1]
        self.liste_pieces = liste_pieces
        self.tableau = []
        self.Pos_pieces = [[]]*len(liste_pieces)

        for i in range(self.hauteur): #crée un tableau de hauteur x largeur.
            self.tableau.append([' ']*self.largeur)




    def ajouter_piece(self, index_piece, num_var, pos):
        """Ajoute si possible le polyomino self.liste_pieces[index_piece] à variante liste_variante[num_var]
        dont le coin en haut à gauche de la matrice se trouve à la position pos (= liste de 2 integers) du tableau.
        Tenez en compte le fait que certaines matrices de pièces peuvent contenir des lignes ou colonnes vides en bas ou à droite. 
        Si l'ajout est possible, cette méthode modifie les variables:
        - self.Pos_pieces[index_piece] = pos
        - self.tableau[i][j] = nom_piece là où la pièce est placée sur le tableau 
        Output = True si la pièce a été ajoutée, False si l'ajout n'était pas possible"""

        x = self.liste_pieces[index_piece].liste_variantes[num_var] #c'est une piece.


        places_piece = [] #liste des positions des 1 dans la matrice de la piece.
        for i in range(len(x)):
            for a in range(len(x[i])):
                if x[i][a] == 1:
                    places_piece.append([a, i])
        counter = 0


        for b in range(len(places_piece)): #verifie si la piece sera dans le self.tableau.
            if pos[0] + places_piece[b][1] < len(self.tableau) and pos[1] + places_piece[b][0] < len(
                    self.tableau[0]):
                if self.tableau[pos[0] + places_piece[b][1]][pos[1] + places_piece[b][0]] == ' ':
                    counter += 1

        if counter == len(places_piece):
            for c in range(len(places_piece)): # place la peice dans le self.tableau.
                self.tableau[pos[0] + places_piece[c][1]][pos[1] + places_piece[c][0]] = self.liste_pieces[
                    index_piece].nom
            self.Pos_pieces[index_piece] = pos



            return True

        return False



    def enlever_piece(self, index_piece):
        """Enlève la pièce à la position index_piece dans self.liste_piece du tableau. 
        Cette méthode modifie les variables:
        - self.Pos_pieces[index_piece] = [] 
        - self.tableau[i][j] = " " là où était la pièce
        Si la pièce n'est pas sur le tableau, cette fonction ne fait rien.
        Pas de output"""

        loca = self.liste_pieces[index_piece].nom

        if loca != []:
            for i in range(self.hauteur): #verifie si le nom de la piece se trouve dans self.tableau.
                for t in range(self.largeur):
                    if self.tableau[i][t] == loca:
                        self.tableau[i][t] = ' '

        self.Pos_pieces[index_piece] = []



    def imprimer(self):
        """Imprime le tableau
        Pas de output"""
        print(" " + "-" * self.largeur + " ")
        for i in range(self.hauteur):
            content = ''
            for j in range(self.largeur):
                content += self.tableau[i][j]
            print("|" + content + "|")
        print(" " + "-" * self.largeur + " ")

    def backtracking(self, profondeur):
        """Fonction de backtracking qui essaie de placer les pièces sur le tableau.
        Profondeur est un integer qui indique la profondeur dans le backtracking, qui dans ce, cas
        correspond à l'index de la pièce à ajouter à ce niveau du backtracking
        Output = True si une solution trouvée"""

        if profondeur >= len(self.liste_pieces):
            return True

        else:
            for i in position(self.tableau): #parcoure toutes les positions de self.tableau.
                for num_var in range(len(self.liste_pieces[profondeur].liste_variantes)):
                    if self.ajouter_piece(profondeur, num_var, i): #place toutes les pieces dans self.tableau.
                        if self.backtracking(profondeur + 1):
                            return True
                        self.enlever_piece(profondeur)

            return False


def position(tableau):
    """Fonction de position qui crée une liste de toutes les positions dans le tableau"""

    pos = []
    for i in range(len(tableau)):
        for o in range(len(tableau[0])):
            coor = [i, o]
            pos.append(coor)
    return pos


def lire_fichier(nom_fichier):
    """ Input = string étant le nom du fichier
    Output = liste d'objets de classe Piece représentant les polyominos 
    contenus dans le fichier"""

    f = open(nom_fichier)
    x = f.readlines()
    a = []
    liste_1 = []
    liste_2 = []
    for i in x:
        p = i.split()
        a.append(p)
    first_ligne = a[0]
    del a[0]
    liste = []
    v = 0
    for i in a:
        if v == 0: #crée le nom de la piece.
            nom = i[0]
            v += 1
        elif v != 0 and v != int(first_ligne[1]): # crée la matrice de la piece.
            for l in i:
               num = int(l)
               liste_2.append(num)
            liste.append(liste_2)
            liste_2 = []
            v += 1
        elif v == int(first_ligne[1]):
            for l in i:
               num = int(l)
               liste_2.append(num)
            liste.append(liste_2)
            liste_2 = []
            v = 0
            b = Ma_matrice(liste)
            liste_1.append(Piece(nom, b))
            liste = []

    return liste_1




def taille_totale_pieces(liste_pieces):
    """ Input = liste d'objet de classe Piece
    Output = somme de la taille de chaque pièce"""
    n = 0
    for i in liste_pieces:
        for p in i.liste_variantes[0] :
            for m in p:
                if m == 1:
                    n += 1

    return n



def possibles_factorisations(nb):
    """Input: nb est un int
    Output = liste de tuples de taille 2 contenant toutes les factorisations possibles en 
    2 facteurs de nb. Attention à ne pas les répéter 2 fois."""

    liste99 = []
    for i in range(nb+1): #crée toutes les multiplication de nb.
        for n in range(nb+1):
            if i * n == nb:
                liste99.append((i, n))
    j = len(liste99) - 1
    n = len(liste99) - 1
    while n > j / 2: #delete les tableau avec une hauteur > largeur
        del liste99[n]
        n -= 1

    return liste99



def trouver_liste_solutions(nom_fichier):
    """Fonction principale qui trouve la liste des solutions.
    Output = liste d'objets de la classe Tableau qui contiennent les différentes solutions"""

    k = 0
    solution = []
    liste_des_pieces = lire_fichier(nom_fichier)

    while solution == []:

        nb = taille_totale_pieces(liste_des_pieces) + k
        tableaux = possibles_factorisations(nb)
        for i in tableaux: #mets les pieces dans le tableaux.

            a = Tableau(i, liste_des_pieces)
            if a.backtracking(0) == True: #cherche une solution du tableau.
                solution.append(a)
        k += 1
    return solution


if __name__ == '__main__':

    nom_fichier = sys.argv[1]
    liste_solutions = trouver_liste_solutions(nom_fichier)
    for tableau in liste_solutions:
        tableau.imprimer()
