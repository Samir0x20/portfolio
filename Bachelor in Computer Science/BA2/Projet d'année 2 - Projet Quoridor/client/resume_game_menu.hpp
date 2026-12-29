#ifndef RESUME_GAME_MENU_HPP
#define RESUME_GAME_MENU_HPP

#include "menu.hpp"
#include "../common/common.hpp"
#include <vector>
#include <string>

class ResumeGameMenu: public Menu {
    int sock;
    int myKey;  
    std::vector<std::string> savedGamesToDisplay;
    std::vector<std::string> savedGamesFilename;
    enum options{resumeGameChoice=1, exit=2, max_input=2};
    
    public:
        ResumeGameMenu(int sock, int myKey): sock{sock}, myKey{myKey} {this->update();};
        void run();
        void update();
        void displayOptions();
        void displaySavedGame();
        std::vector<std::string> getSavedGamesToDisplay() {return this->savedGamesToDisplay;}
        std::vector<std::string> getSavedGamesFilename() {return this->savedGamesFilename;}      
};

#endif
