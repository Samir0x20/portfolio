#include "MainWindow.hpp"


//Main draw
void MainWindow::draw(){
    Fl_Window::draw();
    windows[current_window]->draw();
}

//Change le sujet
void MainWindow::subjectChanged(int window, int level){
    current_window = window;
    switch(window){
        case menuwindow:{// crée un nouveau sujet quand on change celui-ci
            windows[menuwindow] = make_shared<menuWindow>();
            break;
        }
        case gamewindow:{
            windows[gamewindow] = make_shared<gameWindow>(level);
            windows[gamewindow]->startGame();
            break;
        }
    }
    register_observer(window);
}

//Enregistre l'observer
void MainWindow::register_observer(int index){
    windows[index]->registerObserver(this);  
}

//Appelle la methode controll du sujet current
int MainWindow::handle(int event){
    windows[current_window]->controll(event);
    return 0;
}



