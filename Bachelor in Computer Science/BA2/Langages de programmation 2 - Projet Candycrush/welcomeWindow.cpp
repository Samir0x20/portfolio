#include "welcomeWindow.hpp"


void welcomeWindow::draw(){
    drawBackGround();
    drawName();
    time(&current_time);
    if(abs(current_time - time_0) > 6){//dessiner pendant 5s
        notifyObservers(1, 0);
    }
}

//Dessine le fond de la fenetre d'accueille
void welcomeWindow::drawBackGround() {
    backGround.draw(0, 0, 700, 700);
}

//Dessine le nom des participants à la création du jeu
void welcomeWindow::drawName(){
    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA, 20); // 20 est la taille
    string name = "Azmar Samir";
    string name1 = "Fernades Do Rosario Tiago" ;
    int width {0}, height {0};
    fl_measure(name.c_str() , width , height , false);
    fl_draw(name.c_str(), 200, 30);
    fl_measure(name1.c_str () , width , height , false);
    fl_draw(name1.c_str (), 200, 60);
}