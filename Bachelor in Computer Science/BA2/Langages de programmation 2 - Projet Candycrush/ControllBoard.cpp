#include "ControllBoard.hpp"

//Verifie si la case appuyée et la case lachée sont voisin
// int x0 : position en x de la case appuyée
// int y0 : position en y de la case appuyée
// int x1 : position en x de la case lachée
// int y1 : position en x de la case lachée
bool ControllBoard::IsNeighbour(int x0, int y0, int x1, int y1){
    if( x0 == x1 && (abs(y0 - y1) == 1)){
        return true;
    }
    else if( y0 == y1 && (abs(x0 - x1) == 1)){
        return true;
    }
    return false;
}

//Gére les cliques events
//const int event : type de mouse event
bool ControllBoard::processEvent(const int event){
    if(!(board->getAnimationOn())){
        switch (event) {
            case FL_PUSH: {   
                int x1 = Fl::event_x();
                int y1 = Fl::event_y();
                if((x1/70 >= 0 && x1/70 < Board::x) && (y1/70 >= 0 && y1/70 < Board::y)) {
                    x_push = x1/70;
                    y_push = y1/70;
                    board->setPushPoint({x1/70, y1/70});
                }
                else if((x1 >= 600 && x1 < 700) && (y1 >= 650 && y1 < 700)){//Button quitter la partie
                    board->setWin(-2);
                }
                return true;
            }
            case FL_DRAG:{
                hasDrag = true;
                int x2 = Fl::event_x()/70;
                int y2 = Fl::event_y()/70;
                if((x2 >= 0 && x2 < Board::x) && (y2 >= 0 && y2 < Board::y)){
                    if(IsNeighbour(x_push, y_push, x2, y2)){
                        board->setDragPoint({x2, y2}); 
                    }
                    else{
                        board->setDragPoint({-1, -1});
                    }
                }
                return true;
            }
            case FL_RELEASE:{
                if(hasDrag){
                    int x = Fl::event_x()/70;
                    int y = Fl::event_y()/70;
                    if((x >= 0 && x < Board::x) && (y >= 0 && y < Board::y)) {
                        x_release = x;
                        y_release = y;
                    }

                    if(IsNeighbour(x_push, y_push, x_release, y_release)){
                        board->CheckMove(x_push, y_push, x_release, y_release);
                    }
                    board->setPushPoint({-1, -1});
                    board->setDragPoint({-1, -1});
                    hasDrag = false;
                    return true;
                }
            }
        }
    }
    return false;
}