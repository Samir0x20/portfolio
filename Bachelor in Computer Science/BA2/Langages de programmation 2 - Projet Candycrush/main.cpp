#include "MainWindow.hpp"


int main(int argc, char *argv[]){
    srand(time(0));
    MainWindow  window; 
    Fl::visual(FL_RGB);
    window.show();     
    return Fl::run();
}