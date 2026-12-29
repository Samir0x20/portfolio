"""
Nom : Azmar
Prénom : Samir
Matricule : 503446
Section : INFO
"""

from PyQt5.QtWidgets import *
from PyQt5.QtGui import *
from PyQt5.QtCore import *
from sys import argv

from plateau import Plateau
from player import Humain, AI
from dectetion_de_fin_de_partie import Dectetion
from constantes import *


class App(QMainWindow):

    def __init__(self):

        super().__init__()
        self.init_vars()
        self.current_player = None
        self.waiting_player = None
        self.TITLE = 'INFOF-106 Jeu des amazones'
        self.initUI()


    def initUI(self):
        """
        Inisialisation de l'interface
        :return: None
        """
        self.setWindowTitle(self.TITLE)
        self.central_widget = QWidget(self)
        self.setCentralWidget(self.central_widget)
        self.main_vbox = QVBoxLayout()

        self.settings_groupbox = QGroupBox('Paramètre')
        self.settings_grid = QGridLayout()
        self.settings_groupbox.setLayout(self.settings_grid)

        label = QLabel('Joueur 1:')
        self.settings_grid.addWidget(label, 0, 0, alignment=Qt.AlignRight)
        self.cb_player1 = QComboBox()
        self.cb_player1.addItems(['AI', 'Humain'])
        self.settings_grid.addWidget(self.cb_player1, 0, 1)

        label = QLabel('Joueur 2:')
        self.settings_grid.addWidget(label, 1, 0, alignment=Qt.AlignRight)
        self.cb_player2 = QComboBox()
        self.cb_player2.addItems(['AI', 'Humain'])
        self.settings_grid.addWidget(self.cb_player2, 1, 1)

        label = QLabel("Delai de L'AI:")
        self.settings_grid.addWidget(label, 2, 0, alignment=Qt.AlignRight)
        self.time_slider = QSlider(Qt.Horizontal)
        self.time_slider.setTickPosition(QSlider.TicksBelow)
        self.time_slider.sliderReleased.connect(self.release_slider)
        self.time_slider.setTickInterval(10)
        self.time_slider.setValue(1)
        self.settings_grid.addWidget(self.time_slider, 2, 1)
        self.main_vbox.addWidget(self.settings_groupbox)

        label = QPushButton("Charger")
        self.plateau_charger = QLabel("aucun plateau chargé")
        self.settings_grid.addWidget(self.plateau_charger, 3, 1, alignment=Qt.AlignLeft)
        label.clicked.connect(self.charger)
        self.settings_grid.addWidget(label,3,0, alignment=Qt.AlignRight)

        self.hbox = QHBoxLayout()
        self.canvas = Canvas(self.plateau, parent=self.central_widget)
        self.canvas.mousePressEvent = self.handle_click_event
        self.hbox.addWidget(self.canvas)
        self.main_vbox.addLayout(self.hbox)


        self.main_vbox.addWidget(self.settings_groupbox)

        self.start_button = QPushButton('Commencer')
        self.start_button.clicked.connect(self.start_game)
        self.main_vbox.addWidget(self.start_button)

        self.central_widget.setLayout(self.main_vbox)
        self.show()

    def handle_click_event(self, event):
        '''
        Fonction qui joue le coup pour l'humain apres un click sur l'interface.
        :param event: contient le (x,y) du click event
        :return: None
        '''

        if not isinstance(self.current_player, Humain):
            return

        else:
            self.current_player.play(event)
            self.canvas.update()
            if self.current_player.coup == 3: #verifie si le current player a jouer 3 coups
                self.current_player.coup = 0
                self.swap_player()


    def release_slider(self):

        self.time_interval = self.time_slider.value() * 100

    def init_vars(self):

        self.plateau = Plateau()
        self.dectetion = Dectetion()
        self.time_interval = 10
        self.fichier = [[],[],[],[]]

    def charger(self):
        if self.plateau_charger.text() == "aucun plateau chargé":
            self.fichier = self.lire_fichier("plateau_1.txt")
            self.plateau.construire(self.fichier)
            self.plateau_charger.setText("plateau_1 chargé")
            self.canvas.update()



    @staticmethod
    def creer_joueur(texte, joueur_id, plateau, position_player_1, position_player_2):

        if joueur_id == 1:
            if texte == "AI":
                return AI(joueur_id, plateau, position_player_1, position_player_2)
            elif texte == "Humain":
                return Humain(joueur_id, plateau, position_player_1)

        elif joueur_id == 2:
            if texte == "AI":
                return AI(joueur_id, plateau, position_player_2, position_player_1)
            elif texte == "Humain":
                return Humain(joueur_id, plateau, position_player_2)


    def start_game(self):

        if self.start_button.text() == "Recommencer":
            self.fichier = self.plateau.reset()
            self.plateau.construire(self.fichier)
            self.canvas.update()

        self.start_button.setText("Recommencer")
        self.player_1 = App.creer_joueur(self.cb_player1.currentText(), 1, self.plateau, self.fichier[2], self.fichier[1])
        self.player_2 = App.creer_joueur(self.cb_player2.currentText(), 2, self.plateau, self.fichier[2], self.fichier[1])
        self.current_player = self.player_2
        self.waiting_player = self.player_1
        self.canvas.update()
        self.swap_player()


    def swap_player(self):

        self.canvas.update()
        if self.dectetion.decteter(self.plateau.get_plateau(), self.fichier[2], self.fichier[1])[0]\
                and self.dectetion.verify_first_move(self.plateau.get_plateau()):
            truth = self.dectetion.decteter(self.plateau.plateau, self.fichier[2], self.fichier[1])

            if truth[1] > truth[2]:
                self.show_fin_partie(1)
                return

            elif truth[1] < truth[2]:
                self.show_fin_partie(2)

                return
            elif truth[1] == truth[2] and truth[1] != 0:
                self.show_fin_partie(self.waiting_player.getPlayer())
                return

        if self.current_player.fin(self.plateau.get_plateau(), self.fichier[1], self.fichier[2], self.current_player.getPlayer()) != (0, 0, 0):
            self.show_fin_partie(self.current_player.fin(self.plateau.get_plateau(), self.fichier[1], self.fichier[2], self.current_player.getPlayer())[0])
            return

        self.current_player, self.waiting_player = self.waiting_player, self.current_player

        if isinstance(self.current_player, AI):
            self.current_player.jouer()
            QTimer.singleShot(self.time_interval, self.swap_player)

    def show_fin_partie(self,joueur):

        fenetre = PopupGagnant(joueur, self)
        fenetre.exec_()
        self.start_button.setText("Commencer")
        self.fichier = self.plateau.reset()
        self.plateau.construire(self.fichier)
        self.canvas.update()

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


class PopupGagnant(QDialog):

    def __init__(self, winners, parent):


        super().__init__(parent)


        text = f'Player {winners} won!'
        self.setFixedSize(QSize(500, 100))
        self.label = QLabel(text, self)
        self.label.setFont(QFont("Calibri", 20, QFont.Bold))
        label_width = self.label.fontMetrics().boundingRect(self.label.text()).width()
        label_height = self.label.fontMetrics().boundingRect(self.label.text()).height()
        self.label.move((self.width()-label_width)/2, (self.height()-label_height)/2)


class Canvas(QWidget):

    def __init__(self, plateau, parent=None):

        super().__init__(parent=parent)
        self.plateau = plateau
        self.setFixedSize(QSize(TAILLE_X,TAILLE_Y))

    def paintEvent(self, event=None):

        qp = QPainter()
        qp.begin(self)
        self.dessiner(qp)
        qp.end()


    def dessiner(self, qp):

        taille = self.plateau.get_taille()
        coor_y = 0
        coor_x = 0

        for y in range(taille-1, -1, -1):

            for x in range(taille):
                if (x+y) % 2 == 0:
                    qp.setBrush(Qt.gray)
                else:
                    qp.setBrush(Qt.darkGray)

                qp.drawRect(350 + coor_x,  0+coor_y , 50, 50)

                if self.plateau.plateau[y][x] == JOUEUR_BLANC:
                    if self.plateau.get_case() != None and (y,x) == self.plateau.get_case():

                        qp.setBrush(Qt.blue)
                        qp.drawRect(350 + (self.plateau.case[1] * 50), (5 - self.plateau.case[0]) * 50, 50, 50)
                    qp.setBrush(Qt.white)
                    qp.drawEllipse(350 + coor_x+10,  0+coor_y+10 , 30, 30)

                elif self.plateau.plateau[y][x] == JOUEUR_NOIR:
                    if self.plateau.get_case() != None and (y,x) == self.plateau.get_case():

                        qp.setBrush(Qt.blue)
                        qp.drawRect(350 + (self.plateau.case[1] * 50), (5 - self.plateau.case[0]) * 50, 50, 50)
                    qp.setBrush(Qt.black)
                    qp.drawEllipse(350 + coor_x+10, 0 + coor_y+10, 30, 30)

                elif self.plateau.plateau[y][x] == FLECHE:
                    qp.setBrush(Qt.black)
                    qp.drawLine(350 + coor_x+10, 0 + coor_y+10, 350 + coor_x+40, 0 + coor_y+40)
                    qp.drawLine(350 + coor_x+40, 0 + coor_y+10, 350 + coor_x+10, 0 + coor_y+40)

                coor_x +=50

            coor_x = 0
            coor_y += 50

