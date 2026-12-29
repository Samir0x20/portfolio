#ifndef ABSTRACTWINDOW_H
#define ABSTRACTWINDOW_H

#include "observer.hpp"
#include <FL/Fl_Window.H>

//Concept pris du projet d'année
class AbstractWindow : public Subject {
    public:
        AbstractWindow() = default;
        virtual ~AbstractWindow() = default;
        virtual void draw()=0;
        virtual bool controll(const int event)=0;
        virtual void startGame(){return;};
        
};
#endif