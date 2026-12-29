"""
Nom : Azmar
Prénom : Samir
Matricule : 503446
Section : INFO
"""

from PyQt5.QtWidgets import QApplication
from sys import argv
from gui import App

def main():
    app = QApplication(argv)
    if not app:
        app = QApplication(argv)
    ex = App()
    return app.exec_()

if __name__ == '__main__':
    exit(main())



