"""
Nom : Azmar
Prénom : Samir
Matricule : 503446
Section : INFO
"""
from PyQt5.QtGui import QMouseEvent

from random import choice, random
from constantes import *
from plateau import Plateau



class Humain:
    def __init__(self, joueur, plateau, position):
        self.joueur = joueur
        self.plateau = plateau.get_plateau()
        self.plateau_item = plateau
        self.position = position
        self.coup = 0

    def getPlayer(self):
        return self.joueur

    def tuple_to_coup(self, coup, taille):
        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        if 0 <= coup[1] <= taille and 0 <= coup[0] <= taille:
            return str(lettres[coup[1]] + str(coup[0]+1))

    def position_click(self, y, x):

        x_1 = 0
        y_1 = 0
        while True:
            if x <= x_1 + 350 and y <= y_1 :
                return 6 - (y_1 // 50), (x_1 // 50)-1
            if x > x_1 + 350:
                x_1 += 50
            if y > y_1:
                 y_1 += 50

    def play(self, event):
        self.jouer(event)

    def coup_to_tuple(self, coup, taille):
        """Traduit le coup en format string en tuple (ligne, colonne). La fonction renvoie None si le coup n’est
    pas valide. Le paramètre taille correspond à la taille du plateau et le paramètre coup
    représente une case du plateau sous forme de string, tel que a8 ou e10."""

        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        if lettres.index(coup[0]) <= taille and 0 < int(coup[1:]) <= taille:
            return (int(coup[1:]) - 1), lettres.index(coup[0])

    def mouvements_possibles(self, source, plateau):
        """Donne les mouvements possibles depuis la case source, les mouvements
    en question étant toutes les cases en ligne droite (directions cardinales N, S, E, O, NE,
    NO, SE, SO) jusqu’à la rencontre d’un obstacle (reine ou flèche), sous la forme de string.
    Le paramètre source représente une case du plateau sous forme de string. La liste
    renvoyée doit être triée dans l’ordre croissant (alphabétique)."""

        position_reine = self.coup_to_tuple(source, len(plateau))
        positions = self.tableau_position(len(plateau))
        pos = [(1, -1), (-1, 1), (1, 0), (1, 1), (0, -1), (0, 1), (-1, -1), (-1, 0)]
        positions_possible = []

        for n in pos:  # parcours les positions autour de la reine ou fleche

            distance_source = 1
            if (0 <= (position_reine[0] + n[0] * distance_source) < len(plateau)) and \
                    (0 <= (position_reine[1] + n[1] * distance_source) < len(plateau)):
                # verifie si les positions(horizontale, diagonale et vertical) ne sont pas endehors du plateau

                while plateau[position_reine[0] + n[0] * distance_source][position_reine[1] + n[1] * distance_source] == LIBRE:
                    # tant que la position est libre. On avance d'une case
                    positions_possible.append(positions[position_reine[0] + n[0] * distance_source][position_reine[1] + n[1] * distance_source])
                    # si la position est libre alors on ajoute cette position dans la liste. la position est un coup, qu on traduit avec la fonction tableau_position
                    distance_source += 1

                    if not ((0 <= (position_reine[0] + n[0] * distance_source) < len(plateau)) and
                            (0 <= (position_reine[1] + n[1] * distance_source) < len(plateau))):
                        # si la prochaine case n'est pas dans le plateau, on break

                        break

        positions_possible.sort()
        return positions_possible

    def tableau_position(self, taille):
        """Fonction qui return le plateau en forme de liste de listes contenant les coups a leurs positions en forme de string"""

        plateau_position = []
        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        for ligne in range(taille):  # parcours le plateau pour placer les coups en forme de string ex : [["a1", "b1"]["a2", "b2"]]
            sous_liste = []
            for colonne in range(taille):
                sous_liste.append(lettres[colonne] + str(ligne + 1))
            plateau_position.append(sous_liste)

        return plateau_position

    def fin(self, plateau, positions_noir, positions_blanc, joueur):
        """Fonction qui détermine si le jeu est terminé et qui renvoie un tuple qui correspond au
    (gagnant, score du joueur blanc, score du joueur noir). Le gagnant est 1 si
    joueur blanc gagne, 2 si joueur noir gagne, 0 si pas de gagnant. Les scores sont à 0
    par défaut. Si un joueur gagne, son score est mis à 1. Les paramètres positions_noir
    et positions_blanc correspondent aux positions des reines des deux joueurs et le
    paramètre joueur correspond au joueur qui vient de joueur (1 pour blanc, 2 pour noir).
    Le jeu s’arrête lorsqu’un des deux joueurs ne sait plus se déplacer. Le dernier joueur à
    avoir pu se déplacer gagne (même si les deux joueurs sont bloqués)."""

        positions = [0, positions_noir, positions_blanc]
        pos = [(1, -1), (1, 0), (1, 1), (0, -1), (0, 1), (-1, -1), (-1, 0), (-1, 1)]
        x = True

        for reines in positions[
            joueur]:  # verifie si les reine adverse sont libre. Si, ce n'est pas le cas le joueur a gagné.
            reine = self.coup_to_tuple(reines, len( plateau))
            for case in pos:  # verifie si les reines peut encore se deplacer
                if (0 <= reine[0] + case[0] < len( plateau)) and \
                        (0 <= reine[1] + case[1] < len(plateau)):
                    if  plateau[reine[0] + case[0]][reine[1] + case[1]] == LIBRE:
                        x = False

        if x:
            if joueur == 1:
                return 1, 1, 0
            else:
                return 2, 0, 1

        else:
            x = True
            joueur = (joueur + joueur) % 3

            for reines in positions[
                joueur]:  # verifie si ses propres reines sont libre. Si, ce n'est pas le cas le joueur adverse a gagné.
                reine = self.coup_to_tuple(reines, len( plateau))
                for case in pos:  # verifie si les reines peut encore se deplacer
                    if (0 <= reine[0] + case[0] < len( plateau)) and \
                            (0 <= reine[1] + case[1] < len( plateau)):
                        if  plateau[reine[0] + case[0]][reine[1] + case[1]] == LIBRE:
                            x = False
            if x:
                if joueur == 1:
                    return 1, 1, 0
                else:
                    return 2, 0, 1
            else:
                return 0, 0, 0


    def jouer(self, event):

        x = event.x()
        y = event.y()

        if 350 <= x <= 700 and 0 <= y <= 350:
            coor_y, coor_x = self.position_click(y, x)
            move = self.tuple_to_coup((coor_y, coor_x), len(self.plateau))

            if self.coup == 0:
                if move in self.position:
                    self.coup += 1
                    self.reine = move
                    self.plateau_item.set_case((coor_y, coor_x))

            elif self.coup == 1:
                if move in self.mouvements_possibles(self.reine, self.plateau):
                    self.coup += 1
                    self.coup1 = move
                    position_x_y = self.coup_to_tuple(self.reine, len(self.plateau))
                    self.plateau[coor_y][coor_x], self.plateau[position_x_y[0]][position_x_y[1]] \
                        = self.plateau[position_x_y[0]][position_x_y[1]], self.plateau[coor_y][coor_x]
                    self.position.remove(self.reine)
                    self.position.append(self.coup1)
                    self.plateau_item.set_case(None)


            elif self.coup == 2:
                if move in self.mouvements_possibles(self.coup1, self.plateau):
                    self.coup += 1
                    self.plateau[coor_y][coor_x] = FLECHE

            else:
                return


class AI:

    def __init__(self, joueur, plateau, position_blanc, position_noir):
        self.coup_final = None
        self.coup = None
        self.joueur = joueur
        self.plateau = plateau
        self.grid = plateau.plateau
        self.position_player_1 = position_blanc #himself
        self.position_player_2 = position_noir #enemy

    def getcoup(self):
        return self.coup

    def getPlayer(self):
        return self.joueur

    def minimax(self, plateau, positions_blanc, positions_noir, profondeur=2, maxi=True):
        """ Cette fonction implémente l’algorithme de minimax décrit
    un peu plus haut. On commence toujours par une profondeur valant 2, ce qui signifie que
    l’on va étudier un coup de l’AI, suivant d’une simulation d’un coup humain, et renvoyer
    le coup et le score attaché au plateau obtenu après ces deux coups. La fonction renvoie
    un tuple contenant en premier le string du meilleur coup pour le joueur (ou None) et le
    score de type entier rattaché à ce coup (ou au dernier coup joué). C’est un algorithme
    récursif, ce qui signifie que la fonction s’appelle elle-même en modifiant les paramètres."""

        if profondeur == 0 or self.fin(plateau, positions_noir, positions_blanc, 1 if maxi else 2)[0] != 0:
            if self.fin(plateau, positions_noir, positions_blanc, 1 if maxi else 2)[0] == 1:
                return None, -1
            elif self.fin(plateau, positions_noir, positions_blanc, 1 if maxi else 2)[0] == 2:
                return None, 1
            else:
                return None, 0

        if maxi:  # si, cest vrai minimax simule l'AI
            meilleurscore = -1000
            meilleurcoup = []

            for reine in positions_noir:  # parcours les reines de l'AI
                positions_noir_copie = positions_noir[:]
                for mouvement_reine in self.mouvements_possibles(reine, plateau):  # parcours les positions possibles (où elle peut se deplacer) de chaque reine
                    reine_in = self.coup_to_tuple(mouvement_reine, len(plateau))
                    reine_out = self.coup_to_tuple(reine, len(plateau))
                    if self.joueur == 1 :
                        plateau[reine_in[0]][reine_in[1]] = JOUEUR_BLANC
                    else:
                        plateau[reine_in[0]][reine_in[1]] = JOUEUR_NOIR
                    plateau[reine_out[0]][reine_out[1]] = LIBRE
                    positions_noir_copie.remove(reine)
                    positions_noir_copie.append(mouvement_reine)

                    for mouvement_fleche in self.mouvements_possibles(mouvement_reine, plateau):  # parcours les fleches des positions possibles de chaque reine
                        fleche_in = self.coup_to_tuple(mouvement_fleche, len(plateau))
                        plateau[fleche_in[0]][fleche_in[1]] = FLECHE
                        score = self.minimax(plateau, positions_blanc, positions_noir_copie, profondeur - 1, False)[1]
                        coup = reine + ">" + mouvement_reine + ">" + mouvement_fleche


                        if meilleurscore < score:
                            meilleurscore = score
                            meilleurcoup = [(coup, score)]

                        elif meilleurscore == score:
                            meilleurcoup.append((coup, score))

                        plateau[fleche_in[0]][fleche_in[1]] = LIBRE

                    plateau[reine_in[0]][reine_in[1]] = LIBRE
                    if self.joueur == 1:
                        plateau[reine_out[0]][reine_out[1]] = JOUEUR_BLANC
                    else:
                        plateau[reine_out[0]][reine_out[1]] = JOUEUR_NOIR
                    positions_noir_copie.remove(mouvement_reine)
                    positions_noir_copie.append(reine)

        else:  # si, cest faux minimax simule le joueur
            meilleurscore = 1000
            meilleurcoup = []

            for reine in positions_blanc:  # parcours les reines du joueur
                positions_blanc_copie = positions_blanc[:]
                for mouvement_reine in self.mouvements_possibles(reine, plateau):  # parcours les positions possibles (où elle peut se deplacer) de chaque reine
                    reine_in = self.coup_to_tuple(mouvement_reine, len(plateau))
                    reine_out = self.coup_to_tuple(reine, len(plateau))
                    if self.joueur == 1:
                        plateau[reine_in[0]][reine_in[1]] = JOUEUR_NOIR
                    else:
                        plateau[reine_in[0]][reine_in[1]] = JOUEUR_BLANC
                    plateau[reine_out[0]][reine_out[1]] = LIBRE
                    positions_blanc_copie.remove(reine)
                    positions_blanc_copie.append(mouvement_reine)

                    for mouvement_fleche in self.mouvements_possibles(mouvement_reine, plateau):  # parcours les fleches des positions possibles de chaque reine
                        fleche_in = self.coup_to_tuple(mouvement_fleche, len(plateau))
                        plateau[fleche_in[0]][fleche_in[1]] = FLECHE
                        score = self.minimax(plateau, positions_blanc_copie, positions_noir, profondeur - 1, True)[1]
                        coup = reine + ">" + mouvement_reine + ">" + mouvement_fleche

                        if meilleurscore > score:
                            meilleurscore = score
                            meilleurcoup = [(coup, score)]

                        elif meilleurscore == score:
                            meilleurcoup.append((coup, score))

                        plateau[fleche_in[0]][fleche_in[1]] = LIBRE

                    plateau[reine_in[0]][reine_in[1]] = LIBRE
                    if self.joueur == 1:
                        plateau[reine_out[0]][reine_out[1]] = JOUEUR_NOIR
                    else:
                        plateau[reine_out[0]][reine_out[1]] = JOUEUR_BLANC
                    positions_blanc_copie.remove(mouvement_reine)
                    positions_blanc_copie.append(reine)

        return choice(meilleurcoup)

    def jouer(self):
        """
        Fonction qui joue le coup de l'AI dans le tableau

        :param plateau: le plateau
        :param positions_joueur2: cest son adversaire
        :param positions_joueur1: c'est le joueur qui doit jouer
        :return: renvoie le coup du joueur positions_joueur1
        """

        self.coup = self.minimax(self.grid, self.position_player_2, self.position_player_1, 2, True)[0]  # random coup jouer par l'AI
        coup_IA = self.coup.split(">")


        coup_reine_apres = self.coup_to_tuple(coup_IA[1], self.plateau.get_taille())
        if self.joueur == 1:
            self.grid[coup_reine_apres[0]][coup_reine_apres[1]] = JOUEUR_BLANC
        else:
            self.grid[coup_reine_apres[0]][coup_reine_apres[1]] = JOUEUR_NOIR
        coup_reine_avant = self.coup_to_tuple(coup_IA[0], self.plateau.get_taille())
        self.grid[coup_reine_avant[0]][coup_reine_avant[1]] = LIBRE

        coup_fleche = self.coup_to_tuple(coup_IA[2], self.plateau.get_taille())
        self.grid[coup_fleche[0]][coup_fleche[1]] = FLECHE


        self.position_player_1.remove(coup_IA[0])
        self.position_player_1.append(coup_IA[1])



    def coup_to_tuple(self, coup, taille):
        """Traduit le coup en format string en tuple (ligne, colonne). La fonction renvoie None si le coup n’est
    pas valide. Le paramètre taille correspond à la taille du plateau et le paramètre coup
    représente une case du plateau sous forme de string, tel que a8 ou e10."""

        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        if lettres.index(coup[0]) <= taille and 0 < int(coup[1:]) <= taille:
            return (int(coup[1:]) - 1), lettres.index(coup[0])

    def mouvements_possibles(self, source, plateau):
        """Donne les mouvements possibles depuis la case source, les mouvements
    en question étant toutes les cases en ligne droite (directions cardinales N, S, E, O, NE,
    NO, SE, SO) jusqu’à la rencontre d’un obstacle (reine ou flèche), sous la forme de string.
    Le paramètre source représente une case du plateau sous forme de string. La liste
    renvoyée doit être triée dans l’ordre croissant (alphabétique)."""

        position_reine = self.coup_to_tuple(source, len(plateau))
        positions = self.tableau_position(len(plateau))
        pos = [(1, -1), (-1, 1), (1, 0), (1, 1), (0, -1), (0, 1), (-1, -1), (-1, 0)]
        positions_possible = []

        for n in pos:  # parcours les positions autour de la reine ou fleche

            distance_source = 1
            if (0 <= (position_reine[0] + n[0] * distance_source) < len(plateau)) and \
                    (0 <= (position_reine[1] + n[1] * distance_source) < len(plateau)):
                # verifie si les positions(horizontale, diagonale et vertical) ne sont pas endehors du plateau

                while plateau[position_reine[0] + n[0] * distance_source][
                    position_reine[1] + n[1] * distance_source] == LIBRE:
                    # tant que la position est libre. On avance d'une case
                    positions_possible.append(positions[position_reine[0] + n[0] * distance_source][
                                                  position_reine[1] + n[1] * distance_source])
                    # si la position est libre alors on ajoute cette position dans la liste. la position est un coup, qu on traduit avec la fonction tableau_position
                    distance_source += 1

                    if not ((0 <= (position_reine[0] + n[0] * distance_source) < len(plateau)) and
                            (0 <= (position_reine[1] + n[1] * distance_source) < len(plateau))):
                        # si la prochaine case n'est pas dans le plateau, on break

                        break

        positions_possible.sort()
        return positions_possible

    def tableau_position(self, taille):
        """Fonction qui return le plateau en forme de liste de listes contenant les coups a leurs positions en forme de string"""

        plateau_position = []
        lettres = ["a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o",
                   "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"]

        for ligne in range(taille):  # parcours le plateau pour placer les coups en forme de string ex : [["a1", "b1"]["a2", "b2"]]
            sous_liste = []
            for colonne in range(taille):
                sous_liste.append(lettres[colonne] + str(ligne + 1))
            plateau_position.append(sous_liste)

        return plateau_position

    def fin(self, plateau, positions_noir, positions_blanc, joueur):
        """Fonction qui détermine si le jeu est terminé et qui renvoie un tuple qui correspond au
    (gagnant, score du joueur blanc, score du joueur noir). Le gagnant est 1 si
    joueur blanc gagne, 2 si joueur noir gagne, 0 si pas de gagnant. Les scores sont à 0
    par défaut. Si un joueur gagne, son score est mis à 1. Les paramètres positions_noir
    et positions_blanc correspondent aux positions des reines des deux joueurs et le
    paramètre joueur correspond au joueur qui vient de joueur (1 pour blanc, 2 pour noir).
    Le jeu s’arrête lorsqu’un des deux joueurs ne sait plus se déplacer. Le dernier joueur à
    avoir pu se déplacer gagne (même si les deux joueurs sont bloqués)."""

        positions = [0, positions_noir, positions_blanc]
        pos = [(1, -1), (1, 0), (1, 1), (0, -1), (0, 1), (-1, -1), (-1, 0), (-1, 1)]
        x = True

        for reines in positions[
            joueur]:  # verifie si les reine adverse sont libre. Si, ce n'est pas le cas le joueur a gagné.
            reine = self.coup_to_tuple(reines, len( plateau))
            for case in pos:  # verifie si les reines peut encore se deplacer
                if (0 <= reine[0] + case[0] < len( plateau)) and \
                        (0 <= reine[1] + case[1] < len(plateau)):
                    if  plateau[reine[0] + case[0]][reine[1] + case[1]] == LIBRE:
                        x = False

        if x:
            if joueur == 1:
                return 1, 1, 0
            else:
                return 2, 0, 1

        else:
            x = True
            joueur = (joueur + joueur) % 3

            for reines in positions[
                joueur]:  # verifie si ses propres reines sont libre. Si, ce n'est pas le cas le joueur adverse a gagné.
                reine = self.coup_to_tuple(reines, len( plateau))
                for case in pos:  # verifie si les reines peut encore se deplacer
                    if (0 <= reine[0] + case[0] < len( plateau)) and \
                            (0 <= reine[1] + case[1] < len( plateau)):
                        if  plateau[reine[0] + case[0]][reine[1] + case[1]] == LIBRE:
                            x = False
            if x:
                if joueur == 1:
                    return 1, 1, 0
                else:
                    return 2, 0, 1
            else:
                return 0, 0, 0

