#include "menuWindow.hpp"

//Gére les cliques events du menu
//const int event : type de mouse event
bool menuWindow::controll(const int event){
    switch(event){
        case FL_PUSH: {
            int x1 = Fl::event_x();
            int y1 = Fl::event_y();
            for(int i = 1; i < numberOfbutton; i++){
                if(x1 > 250 && x1 < 450 && y1 > 100*i && y1 < ((100*i)+50)){
                    notifyObservers(2, i);
                }
            }
            return true;
        }   
    }
    return false;
}

//Crée les buttons
void menuWindow::makeButtons(){
    for(int i = 1; i < numberOfbutton; i++){
        buttons.push_back(make_shared<Button>(250, 100*i, 200, 50, ""));
        (buttons.back())->color(FL_RED);
    }
}

//Dessine les buttons
void menuWindow::drawButtonLabel(){
    for(int i = 1; i < numberOfbutton; i++){
        buttons[i-1]->draw();
        fl_color(FL_BLACK);
        fl_font(FL_HELVETICA, 30); // 20 est la taille
        string score = "Level " + to_string(i) ;
        int width {0}, height {0};
        fl_measure(score.c_str(), width, height, false); 
        fl_draw(score.c_str(), 300, (100*i)+40);
    }
}