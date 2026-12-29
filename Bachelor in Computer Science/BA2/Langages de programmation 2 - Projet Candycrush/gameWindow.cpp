#include "gameWindow.hpp"


void gameWindow::draw(){
    displayBoard.draw();
    if(board->getWin() != 0){
        wait = true;
    }
    if(board->getWin() == -2){
        notifyObservers(1, 0);//passer au menu car on a quitté le level
        return;
    }
    if(wait){
        count++;
    }
    if(count >= 120){//faire attendre 2s
        if(board->getWin() == 1){
            if(lvl+1 < maxLvl+1){
                notifyObservers(2, lvl+1);//passer au level suivant car on a gagné
                return;
            }
            else{
                notifyObservers(1, 0);//passer au menu car on a gagné le dernier level
            } 
        }
        else if(board->getWin() == -1){
            notifyObservers(2, lvl);//passer au meme level car on a perdu
            return;
        }  
    }
};
