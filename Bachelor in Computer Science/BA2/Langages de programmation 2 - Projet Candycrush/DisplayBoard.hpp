#ifndef DISPLAYBOARD_HPP
#define DISPLAYBOARD_HPP

#include "Board.hpp"
#include "menuWindow.hpp"
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Single_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_PNG_Image.H>
#include <string>
#include <math.h>
#include <time.h>
#include <chrono>
#include <vector>
#include <iostream>
#include <array>
#include <memory>
using namespace std;

class DisplayBoard {
    public:
    enum Form {lollipop, gumSquare, lozenge, jujubeCluster, lemonDrop, jellyBean};
    enum specialCandy {striped, wrapped, bomb};

    
    private:
    mutable int shake = 0;
    mutable int numberOfDraw = 0;
    mutable int x = board->x;
    mutable int y =  board->y;

    mutable Point dragPoint;
    mutable Point pushPoint;
    const shared_ptr<const Board> board;
    mutable Fl_PNG_Image blue = ("./candies/normal_candy/blue.png");
    mutable Fl_PNG_Image green = ("./candies/normal_candy/green.png");
    mutable Fl_PNG_Image orange = ("./candies/normal_candy/orange.png");
    mutable Fl_PNG_Image purple = ("./candies/normal_candy/purple.png");
    mutable Fl_PNG_Image yellow = ("./candies/normal_candy/yellow.png");
    mutable Fl_PNG_Image red = ("./candies/normal_candy/red.png");

    mutable Fl_PNG_Image striped_blue_v = ("./candies/striped_candy/striped_blue_v.png");
    mutable Fl_PNG_Image striped_blue_h = ("./candies/striped_candy/striped_blue_h.png");
    mutable Fl_PNG_Image striped_green_v = ("./candies/striped_candy/striped_green_v.png");
    mutable Fl_PNG_Image striped_green_h = ("./candies/striped_candy/striped_green_h.png");
    mutable Fl_PNG_Image striped_orange_v = ("./candies/striped_candy/striped_orange_v.png");
    mutable Fl_PNG_Image striped_orange_h = ("./candies/striped_candy/striped_orange_h.png");
    mutable Fl_PNG_Image striped_purple_v = ("./candies/striped_candy/striped_purple_v.png");
    mutable Fl_PNG_Image striped_purple_h = ("./candies/striped_candy/striped_purple_h.png");
    mutable Fl_PNG_Image striped_yellow_v = ("./candies/striped_candy/striped_yellow_v.png");
    mutable Fl_PNG_Image striped_yellow_h = ("./candies/striped_candy/striped_yellow_h.png");
    mutable Fl_PNG_Image striped_red_v = ("./candies/striped_candy/striped_red_v.png");
    mutable Fl_PNG_Image striped_red_h = ("./candies/striped_candy/striped_red_h.png");
    
    mutable Fl_PNG_Image wrapped_blue = ("./candies/wrapped_candy/wrapped_blue.png");
    mutable Fl_PNG_Image wrapped_green= ("./candies/wrapped_candy/wrapped_green.png");
    mutable Fl_PNG_Image wrapped_orange = ("./candies/wrapped_candy/wrapped_orange.png");
    mutable Fl_PNG_Image wrapped_purple = ("./candies/wrapped_candy/wrapped_purple.png");
    mutable Fl_PNG_Image wrapped_yellow = ("./candies/wrapped_candy/wrapped_yellow.png");
    mutable Fl_PNG_Image wrapped_red = ("./candies/wrapped_candy/wrapped_red.png");

    mutable Fl_PNG_Image shaking_blue1 = ("./candies/leaning_candies/left_blue.png");
    mutable Fl_PNG_Image shaking_blue3 = ("./candies/leaning_candies/right_blue.png");
    mutable Fl_PNG_Image shaking_green1 = ("./candies/leaning_candies/left_green.png");   
    mutable Fl_PNG_Image shaking_green3 = ("./candies/leaning_candies/right_green.png");
    mutable Fl_PNG_Image shaking_orange1 = ("./candies/leaning_candies/left_orange.png");   
    mutable Fl_PNG_Image shaking_orange3 = ("./candies/leaning_candies/right_orange.png");
    mutable Fl_PNG_Image shaking_purple1 = ("./candies/leaning_candies/left_purple.png");   
    mutable Fl_PNG_Image shaking_purple3 = ("./candies/leaning_candies/right_purple.png");
    mutable Fl_PNG_Image shaking_yellow1 = ("./candies/leaning_candies/left_yellow.png");   
    mutable Fl_PNG_Image shaking_yellow3 = ("./candies/leaning_candies/right_yellow.png");
    mutable Fl_PNG_Image shaking_red1 = ("./candies/leaning_candies/left_red.png");    
    mutable Fl_PNG_Image shaking_red3 = ("./candies/leaning_candies/right_red.png");
    
    mutable Fl_PNG_Image cherry = ("./candies/Ingredients/cherry.png");
    mutable Fl_PNG_Image hazelnut = ("./candies/Ingredients/hazelnut.png");
    mutable Fl_PNG_Image Ocherry = ("./candies/Ingredients/Objective_cherry.png");
    mutable Fl_PNG_Image Ohazelnut = ("./candies/Ingredients/Objective_hazelnut.png");

    mutable Fl_PNG_Image bomb_multi = ("./candies/bomb.png");
    
    mutable Button quit;

    public:
        DisplayBoard(const shared_ptr<const Board> board): board{board}, quit(600, 650, 100, 50, "Quit") {};
        void drawPolygone(vector<Point> vertexes) const;
        void draw() const ;
        void drawCandy(int i, int j, int candy) const ;
        void drawImpossible() const;
        void drawStripedCandy(int i, int j, int candy, int type) const;
        void drawIngredient(int i, int j, int ingredient) const;
        void drawCandybytype(int i, int j, int candyType, int candyForm, int stripedCandy, int typeOfstriped) const;
        void drawWall(int i, int j) const;
        void drawIce(int i, int j, int hp) const ;
        void drawWrappedCandy(int i, int j, int candy) const ;
        void drawScore() const ;
        void drawBestScore() const ;
        void drawSuggestion() const;
        void drawBoard() const;
        void drawWin() const; 
        void drawLose() const;
        void drawObjective() const;
};

#endif