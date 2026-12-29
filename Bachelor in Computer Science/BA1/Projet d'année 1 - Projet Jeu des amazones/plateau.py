"""
Nom : Azmar
Prénom : Samir
Matricule : 503446
Section : INFO
"""

from constantes import *

class Plateau:
    def __init__(self):

        self.plateau = []
        self.plateau_position = []
        self.ligne_str2 = ""
        self.case = None

    def reset(self):
        fichier = [6,["b6","e6"],["b1","e1"],[]]
        self.plateau = []
        self.plateau_position = []
        self.ligne_str2 = ""
        return fichier

    def get_taille(self):
        return len(self.plateau)

    def get_plateau(self):
        return self.plateau

    def set_case(self, move):
        self.case = move

    def get_case(self):
        return self.case


    def construire(self, contenu_fichier):
        """Construit la liste de listes qui constitue le plateau de taille n × n avec les caractères JOUEUR_BLANC
        aux positions de la liste positions_blanc et les caractères JOUEUR_NOIR aux positions
        de la liste positions_noirs"""

        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        for ligne in range(contenu_fichier[0]):  # crée le plateau (liste de sous listes)
            sous_liste = []
            for colonne in range(contenu_fichier[0]):
                sous_liste.append(lettres[colonne] + str(ligne + 1))
            self.plateau.append(sous_liste)

        for ligne in range(contenu_fichier[0]):  # parcours le plateau pour placer les reines, fleches et les cases libre
            for colonne in range(contenu_fichier[0]):
                if self.plateau[colonne][ligne] in contenu_fichier[1]:
                    self.plateau[colonne][ligne] = JOUEUR_NOIR

                elif self.plateau[colonne][ligne] in contenu_fichier[2]:
                    self.plateau[colonne][ligne] = JOUEUR_BLANC

                elif self.plateau[colonne][ligne] in contenu_fichier[3]:
                    self.plateau[colonne][ligne] = FLECHE

                else:
                    self.plateau[colonne][ligne] = LIBRE

        return self.plateau


    def afficher(self):
        """Crée le string pour imprimer le plateau"""

        taille_plateau = len(self.plateau)
        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        for ligne in self.plateau[::-1]:  # parcours le plateau inverse pour afficher chaque ligne du plateau
            ligne_str = ""
            for element in ligne:
                ligne_str += element + " "

            ligne_str = ligne_str.strip()
            print('{:<3}'.format(str(taille_plateau)) + ligne_str)
            self.ligne_str2 += '{:<3}'.format(str(taille_plateau)) + ligne_str + "\n"
            taille_plateau -= 1

        ligne_str = ""

        for lettre in range(len(self.plateau)):  # affiche la ligne des lettres
            ligne_str += lettres[lettre] + " "

        ligne_str = ligne_str.strip()
        self.ligne_str2 += '{:<3}'.format("   " + ligne_str)
        print('{:<3}'.format("   " + ligne_str))

        return self.ligne_str2
    def lire_fichier(self, nom):
        """Cette fonction lit le fichier contenant les informations pour le
    plateau, tel que décrit dans la section 2.1. La fonction renvoie un tuple contenant dans
    l’ordre : la taille du plateau, les positions des reines noires, les positions des reines
    blanches et les positions des flèches. La dernière ligne du fichier peut être vide, donc il
    est possible que vous deviez renvoyer une liste vide pour les positions des flèches."""

        f = open(str(nom))
        ligne = 0
        contenu_fichier = []

        while ligne < 4:
            if ligne == 0:
                contenu_fichier.append(int(f.readline()))  # taille du plateau

            elif ligne == 1 or ligne == 2:  # les positions des reines (blanc et noir)
                string = f.readline()
                string = string[0:-1]
                contenu_fichier.append(string.split(","))

            else:
                contenu_fichier.append(f.readline().split(","))  # positions des fleches

            ligne += 1

        return tuple(contenu_fichier)

