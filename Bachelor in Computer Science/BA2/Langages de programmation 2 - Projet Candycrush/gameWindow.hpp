#ifndef GAMEWINDOW_HPP
#define GAMEWINDOW_HPP

#include "AbstractWindow.hpp"
#include "Board.hpp"
#include "DisplayBoard.hpp"
#include "ControllBoard.hpp"

class gameWindow : public AbstractWindow{
    shared_ptr<Board> board;
    DisplayBoard displayBoard;
    ControllBoard controllBoard;
    bool wait = false;
    int count = 0;
    int lvl;
    int maxLvl = 3;

    public:
    gameWindow(int level): board{make_shared<Board>()},displayBoard(board),controllBoard(board), lvl{level}{};
    void startGame(){board->startGame("levels/level"+to_string(lvl)+".csv");};
    void draw();
    bool controll(const int event) {return controllBoard.processEvent(event);};
};

#endif