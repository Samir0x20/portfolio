#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include "gameWindow.hpp"
#include "welcomeWindow.hpp"
#include "menuWindow.hpp"
#include "observer.hpp"
using namespace std;

//Pris des laboratoires de INFO-F-202 Langages de programmation 2 
class MainWindow : public Fl_Window, public Observer  {
    time_t time_0;
    std::array<shared_ptr<AbstractWindow>, 3> windows;
    enum {welcomewindow, menuwindow, gamewindow};
    int current_window = 0;
   
    public: 
        MainWindow() : Fl_Window(500, 500, 700, 700, "Candy Crush"){
            windows[0] = make_shared<welcomeWindow>();
            time(&time_0);
            Fl::add_timeout(1.0/60, Timer_CB, this);
            resizable(this);
            register_observer(0);
        };
        void draw() override ;
        int handle(int event) override;
        static void Timer_CB(void *userdata) {
            MainWindow *o = (MainWindow*) userdata;
            o->redraw();
            Fl::repeat_timeout(1.0/60, Timer_CB, userdata);
        }
        void subjectChanged(int window, int level);
        void register_observer(int index);
};

#endif