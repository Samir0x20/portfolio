#ifndef MENUWINDOW_HPP
#define MENUWINDOW_HPP

#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/Fl_Button.H>
#include "AbstractWindow.hpp"

using namespace std;

class Button : public Fl_Button {

    public:
        Button(int x, int y, int h, int w,  const char * text):Fl_Button(x, y, h, w, text){

        }
        void draw() override {Fl_Button::draw();};
};

class menuWindow : public AbstractWindow{
    int numberOfbutton = 4;
    vector<shared_ptr<Button>> buttons;

    public:
        menuWindow() { 
            makeButtons();
        }
        void draw(){drawButtonLabel();};
        void drawButtonLabel();
        bool controll(const int event);
        void makeButtons();
};  
#endif