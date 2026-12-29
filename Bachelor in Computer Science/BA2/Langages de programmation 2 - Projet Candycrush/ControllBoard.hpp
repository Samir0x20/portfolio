#ifndef CONTROLLBOARD_HPP
#define CONTROLLBOARD_HPP

#include "Board.hpp"
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Box.H>

class ControllBoard{
    shared_ptr<Board> board;
    int x_push, y_push, x_release, y_release;
    bool hasDrag = false;

    public:
        ControllBoard(shared_ptr< Board> board): board{board} {};
        bool processEvent(const int event);
        bool IsNeighbour(int x0, int y0, int x1, int y1);
};

#endif