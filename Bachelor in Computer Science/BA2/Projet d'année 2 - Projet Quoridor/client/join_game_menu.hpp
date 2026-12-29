#ifndef JOIN_GAME_MENU_HPP
#define JOIN_GAME_MENU_HPP

#include "menu.hpp"
#include <vector>
#include <string>

class JoinGameMenu: public Menu {
    int sock;
    int myKey;
    std::vector<int> myRequests;
    std::vector<std::string> pseudoOfMyRequests;
    enum options{joinGame=1, refresh=2, exit=3, max_input=3};

    public:
        JoinGameMenu(int sock, int myKey): sock{sock}, myKey{myKey} {this->update();};
        void run();
        void update();
        void displayRequests();
        void displayOptions();
        std::vector<std::string> getPseudoOfMyRequests();
        std::vector<int> getMyRequests() {return this->myRequests;}
};

#endif
