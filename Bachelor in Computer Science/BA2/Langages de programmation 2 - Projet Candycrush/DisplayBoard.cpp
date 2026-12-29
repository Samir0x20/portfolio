#include "DisplayBoard.hpp"

//Main Draw
void DisplayBoard::draw() const{
    numberOfDraw++;

    if(board->getWin() == 0){
        drawBoard();
    }
    else if(board->getWin() == 1){
        drawWin();
    }
    else if(board->getWin() == -1){
        drawLose();
    }
    
    if(!board->getImpossible()){
        drawImpossible();
    }
    board->increaseTimeToSuggestion();
    drawSuggestion();
    drawScore();
    drawBestScore();
    drawObjective();
    quit.draw();
}

//Dessine le plateau
void DisplayBoard::drawBoard() const {
    array<array<shared_ptr<Case>, 9>, 9> board1 = board->getBoard();
    for(int i = 0; i < board->getSize(); i++){//row
        for(int j = 0; j < board->getSize(); j++){//column
            fl_draw_box(FL_FLAT_BOX, 70*j, 70*i, 60, 60,FL_WHITE);
            fl_draw_box(FL_BORDER_FRAME, 70*j, 70*i, 60, 60,FL_BLACK);
            if(board1[i][j]->getCaseType() != Case::empty){
                if(board1[i][j]->getCaseType() == Case::candy || board1[i][j]->getCaseType() == Case::specialCandy 
                || board1[i][j]->getCaseType() == Case::ingredient){
                    dragPoint = board->getDragPoint();
                    pushPoint = board->getPushPoint();
                    if(((dragPoint.y == i && dragPoint.x == j) || (pushPoint.y == i && pushPoint.x == j)) 
                    && (dragPoint.y != -1 && dragPoint.x != -1) && (pushPoint.y != -1 && pushPoint.x != -1)){
                        // verifie que la case appuyée et la case lachée respecte les règles pour les coups
                        if((board1[dragPoint.y][dragPoint.x]->getCaseType() == Case::candy 
                        || board1[dragPoint.y][dragPoint.x]->getCaseType() == Case::specialCandy
                        || board1[dragPoint.y][dragPoint.x]->getCaseType() == Case::ingredient) 
                        && (board1[pushPoint.y][pushPoint.x]->getCaseType() == Case::candy 
                        || board1[pushPoint.y][pushPoint.x]->getCaseType() == Case::specialCandy
                        || board1[pushPoint.y][pushPoint.x]->getCaseType() == Case::ingredient)){// vérifie que les cases peuvent être échangées
                            int candyDrag = board1[dragPoint.y][dragPoint.x]->get(); 
                            int candyPush = board1[pushPoint.y][pushPoint.x]->get();
                            //Montre l'échange qui sera fait dans un coup
                            drawCandybytype(pushPoint.y, pushPoint.x, board1[dragPoint.y][dragPoint.x]->getCaseType() ,candyDrag, board1[dragPoint.y][dragPoint.x]->getSpecialCandy(), board1[dragPoint.y][dragPoint.x]->getType());
                            drawCandybytype(dragPoint.y, dragPoint.x, board1[pushPoint.y][pushPoint.x]->getCaseType() ,candyPush, board1[pushPoint.y][pushPoint.x]->getSpecialCandy(), board1[pushPoint.y][pushPoint.x]->getType());
                        }
                        else{
                            drawCandybytype(i, j, board1[i][j]->getCaseType(), board1[i][j]->get(), board1[i][j]->getSpecialCandy(), board1[i][j]->getType());
                        }                    
                    }
                    else {
                        drawCandybytype(i, j, board1[i][j]->getCaseType(), board1[i][j]->get(), board1[i][j]->getSpecialCandy(), board1[i][j]->getType());
                    } 
                }
                else if(board1[i][j]->getCaseType() == Case::wall){
                    drawWall(i, j);
                } 
                else if(board1[i][j]->getCaseType() == Case::ice){
                    drawIce(i, j, board1[i][j]->get());
                }else if(board1[i][j]->getCaseType() == Case::ingredient){
                    drawIngredient(i, j, board1[i][j]->get());
                }
            }
        }
    }
}

//Dessine le coup suggéré
void DisplayBoard::drawSuggestion() const {
    if(board->getTimeToSuggestion() >= 300){
        array<Point, 2> suggestionCase = board->getSuggestion();
        Point case1 = suggestionCase[0];
        Point case2 = suggestionCase[1];
        fl_draw_box(FL_BORDER_FRAME, 70*case1.y, 70*case1.x, 60, 60,FL_RED);
        fl_draw_box(FL_BORDER_FRAME, 70*case2.y, 70*case2.x, 60, 60,FL_RED);
    }
}

//Dessine les murs
//int i : position en y
//int j : position en x
void DisplayBoard::drawWall(int i, int j) const {
    fl_draw_box(FL_FLAT_BOX,70*j, 70*i, 60, 60,FL_BLACK);
}

//Dessine les glaçages 
//int i : position en y
//int j : position en x
//int hp : vie restance du glaçage avant qu'il disparaît
void DisplayBoard::drawIce(int i, int j, int hp) const {
    if(hp == 1){
        fl_draw_box(FL_FLAT_BOX,70*j, 70*i, 60, 60,FL_CYAN);
    }
    else if(hp == 2){
        fl_draw_box(FL_FLAT_BOX,70*j, 70*i, 60, 60,FL_BLUE);
    }
}

//Dessine  dépendant du type de la case
//int i : position en y
//int j : position en x
//int candyType : type de la case
//int candyForm : forme du bonbon à dessiner
//int spcécialCandy : type de bonbon spécial
//int typeOfSpecial : indique si les rayures sont verticales ou horizontales (seulement applicable aux bonbons rayés)
void DisplayBoard::drawCandybytype(int i, int j, int candyType, int candyForm, int specialCandy, int typeOfSpecial) const{
    if(candyType == Case::candy){
        drawCandy(i, j, candyForm);             
    }
    else if(candyType == Case::specialCandy){
        if(specialCandy == striped){
            drawStripedCandy(i, j, candyForm, typeOfSpecial);
        }
        else if(specialCandy == wrapped){
            drawWrappedCandy(i, j, candyForm);
        }
        else if(specialCandy == bomb){
            bomb_multi.draw((70*j)+5, (70*i)+5, 58, 58);
        }
    }
    else if(candyType == Case::ingredient){
        drawIngredient(i, j, candyForm);
    }
}

//Dessine les bonbons normaux
//int i : position en y
//int j : position en x
//int candy : forme du bonbon
void DisplayBoard::drawCandy(int i, int j, int candy) const {
    switch (candy) {
        case lollipop:{ 
            blue.draw((70*j)+1, (70*i)+1, 58, 58);
            break;
        }
        case gumSquare:{
            green.draw((70*j)+6, (70*i)+1, 58, 58);
            break;
        }
        case lozenge:{
            orange.draw((70*j)+10, (70*i)+1, 58, 58);
            break;
        }
        case jujubeCluster:{
            purple.draw((70*j)+1, (70*i)+1, 58, 58);
            break;
        }
        case lemonDrop:{ 
            yellow.draw((70*j)+8, (70*i)+1, 58, 58);
            break;
        }
        case jellyBean:{
            red.draw((70*j)+1, (70*i)+1, 58, 58);
            break;
        }
    }
}

//Dessine les bonbons à rayés
//int i : position en y
//int j : position en x
//int candy : forme du bonbon
//int type : indique si les rayures sont verticales ou horizontales
void DisplayBoard::drawStripedCandy(int i, int j, int candy, int type) const {
    switch (candy) {
        case lollipop:{ 
            if(type == 1){
                striped_blue_h.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            else if(type == 2){
                striped_blue_v.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            break;
        }
        case gumSquare:{
            if(type == 1){
                striped_green_h.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            else if(type == 2){
                striped_green_v.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            break;
        }
        case lozenge:{
            if(type == 1){
                striped_orange_h.draw((70*j)+12, (70*i)+5, 58, 58);
            }
            else if(type == 2){
                striped_orange_v.draw((70*j)+12, (70*i)+5, 58, 58);
            }
            break;
        }
        case jujubeCluster:{
            if(type == 1){
                striped_purple_h.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            else if(type == 2){
                striped_purple_v.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            break;
        }
        case lemonDrop:{ 
            if(type == 1){
                striped_yellow_h.draw((70*j)+10, (70*i)+5, 58, 58);
            }
            else if(type == 2){
                striped_yellow_v.draw((70*j)+10, (70*i)+5, 58, 58);
            }
            break;
        }
        case jellyBean:{
            if(type == 1){
                striped_red_h.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            else if(type == 2){
                striped_red_v.draw((70*j)+5, (70*i)+5, 58, 58);
            }
            break;
        }
    }
}

//Dessine les bonbons emballés
//int i : position en y
//int j : position en x
//int candy : forme du bonbon
void DisplayBoard::drawWrappedCandy(int i, int j, int candy) const{
    bool iswrapped = (board->getBoard())[i][j]->isWrapped();
    int shake_time = 20;
    shake = numberOfDraw % shake_time;
    int middle = shake_time/2;
    switch (candy) {
        case lollipop:{ 
            if(iswrapped){
                wrapped_blue.draw((70*j)+5, (70*i)+10, 58, 58);
            }
            else {
                if(shake <=middle){
                    shaking_blue1.draw((70*j)+1, (70*i)+1, 58, 58);
                
                }else if(shake > middle){
                    shaking_blue3.draw((70*j)+1, (70*i)+1, 58, 58);
                }
                
            }
            break;
        }
        case gumSquare:{
            if(iswrapped){
                wrapped_green.draw((70*j)+5, (70*i)+10, 58, 58);
            }
            else{
                if(shake <=middle){
                    shaking_green1.draw((70*j)+6, (70*i)+1, 58, 58);
                
                }else if(shake > middle){
                    shaking_green3.draw((70*j)+6, (70*i)+1, 58, 58);
                }
                
            }
            break;
        }
        case lozenge:{
            if(iswrapped){
                wrapped_orange.draw((70*j)+5, (70*i)+10, 58, 58);
            }
            else{
                if(shake <=middle){
                    shaking_orange1.draw((70*j)+10, (70*i)+1, 58, 58);
                
                }else if(shake > middle){
                    shaking_orange3.draw((70*j)+10, (70*i)+1, 58, 58);
                }
                
            }
            break;
        }
        case jujubeCluster:{
            if(iswrapped){
                wrapped_purple.draw((70*j)+5, (70*i)+10, 58, 58);
            }
            else{
                if(shake <=middle){
                    shaking_purple1.draw((70*j)+1, (70*i)+1, 58, 58);
                
                }else if(shake > middle){
                    shaking_purple3.draw((70*j)+1, (70*i)+1, 58, 58);
                }
                
            }
            break;
        }
        case lemonDrop:{ 
            if(iswrapped){
                wrapped_yellow.draw((70*j)+5, (70*i)+10, 58, 58);
            }
            else{
                if(shake <=middle){
                    shaking_yellow1.draw((70*j)+10, (70*i)+5, 58, 58);
                
                }else if(shake > middle){
                    shaking_yellow3.draw((70*j)+10, (70*i)+5, 58, 58);
                }
                
            }
            break;
        }
        case jellyBean:{
            if(iswrapped){
                wrapped_red.draw((70*j)+5, (70*i)+10, 58, 58);
            }
            else{
                if(shake <=middle){
                    shaking_red1.draw((70*j)+5, (70*i)+5, 58, 58);
                
                }else if(shake > middle){
                    shaking_red3.draw((70*j)+5, (70*i)+5, 58, 58);
                }
                
            }
            break;
        }
    }
}

//Dessine les bonbons emballés
//int i : position en y
//int j : position en x
//int ingredient : indique si c'est une cerise ou une noisette
void DisplayBoard::drawIngredient(int i, int j, int ingredient) const{
    if(ingredient == 0){
        cherry.draw((70*j)+5, (70*i)+5, 58, 58);
    }else if(ingredient == 1){
        hazelnut.draw((70*j)+5, (70*i)+5, 58, 58);
    }

};

//Affiche un message quand il n'y as plus de coups possibles
void DisplayBoard::drawImpossible() const {
    fl_color(FL_RED);
    fl_font(FL_HELVETICA, 40); // 40 est la taille
    string message = "Pas de coup possible!!";
    int width {0}, height {0};
    fl_measure(message.c_str() , width , height , false );
    fl_draw(message.c_str(), 150, 200);
}

//Affiche le score
void DisplayBoard::drawScore() const {
    fl_color(FL_BLACK);
    fl_font(FL_HELVETICA, 30); // 30 est la taille
    int scoreInt = board->getScore();
    string score = "Score : " + to_string(scoreInt);
    int width {0}, height {0};
    fl_measure(score.c_str(), width , height , false);
    fl_draw(score.c_str(), 0, 650);

}

//Affiche le meilleur score
void DisplayBoard::drawBestScore() const {
    fl_color(FL_BLACK);
    fl_font(FL_HELVETICA, 30); // 30 est la taille
    int scoreInt = board->getBestScore();
    string score = "Best Score : " + to_string(scoreInt);
    int width {0}, height {0};
    fl_measure(score.c_str(), width, height, false);
    fl_draw(score.c_str(), 0, 690);
}

//Affiche la victoire
void DisplayBoard::drawWin() const {
    fl_color(FL_BLACK);
    fl_font(FL_HELVETICA, 100); // 100 est la taille
    string score = "YOU WIN !!" ;
    int width {0}, height {0};
    fl_measure(score.c_str(), width, height, false);
    fl_draw(score.c_str(), 25, 250);
}

//Affiche la perte
void DisplayBoard::drawLose() const {
    fl_color(FL_BLACK);
    fl_font(FL_HELVETICA, 100); // 100 est la taille
    string score = "YOU LOSE !!" ;
    int width {0}, height {0};
    fl_measure(score.c_str(), width, height, false); 
    fl_draw(score.c_str(), 25, 250);

}
//Affiche le nombre de coups, le nombre de glaçages et le nombre de ingredients qui restent
void DisplayBoard::drawObjective() const {
    fl_color(FL_BLACK);
    fl_font(FL_HELVETICA, 30); // 30 est la taille
    int numberMoves = board->getMoves();
    int numberOfIce = board->getNumberOfIce();
    int numberOfCherry = board->getNumberOfCherry();
    int numberOfHazelnut = board->getNumberOfHazelnut();
    string moves = "Moves : " + to_string(numberMoves);
    string ice = ": " + to_string(numberOfIce);
    string cherry1 = ": " + to_string(numberOfCherry);
    string hazelnut1 = ": " + to_string(numberOfHazelnut);
    int width {0}, height {0};
    fl_measure(moves.c_str(), width, height, false);
    fl_draw(moves.c_str(), 300, 650);
    fl_measure(ice.c_str(), width, height, false);
    fl_draw(ice.c_str(), 350, 690);
    fl_measure(cherry1.c_str(), width, height, false);
    fl_draw(cherry1.c_str(), 550, 690);
    fl_measure(hazelnut1.c_str(), width, height, false);
    fl_draw(hazelnut1.c_str(), 550, 650);
    fl_draw_box(FL_FLAT_BOX, 300, 660, 45, 45,FL_BLUE);
    Ocherry.draw(500, 665, 58, 58);
    Ohazelnut.draw(500, 625, 58, 58);
}