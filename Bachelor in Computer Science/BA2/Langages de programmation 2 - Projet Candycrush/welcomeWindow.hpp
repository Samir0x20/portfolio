#ifndef WELCOMEWINDOW_HPP
#define WELCOMEWINDOW_HPP


#include <iostream>
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/Fl_Button.H>
#include <string>
#include <time.h>
#include <unistd.h>
#include "AbstractWindow.hpp"
using namespace std;

class welcomeWindow : public AbstractWindow{
    Fl_PNG_Image backGround = ("candyCrush_background.png");
    time_t time_0;
    time_t current_time;
    

    public: 
        welcomeWindow(){
            time(&time_0);
        };
        void draw();
        void drawBackGround() ;
        void drawName();
        bool controll(const int event){return true;};
};



#endif