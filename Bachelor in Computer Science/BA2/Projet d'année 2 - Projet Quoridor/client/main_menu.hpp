#ifndef MAIN_MENU_HPP
#define MAIN_MENU_HPP

#include "menu.hpp"
#include <string>

class MainMenu: public Menu {
    enum options{playGame=1, resumeGame=2, joinGame=3, seeFriends=4, seeRanking=5, disconnect=6, max_input=6};
    const int account;
    const int sock;

    public:
        MainMenu(int userId, int sock): account{userId}, sock{sock} {};
        void run();
        static void sendDisconnectRequest(int sock);
    private:
        void displayMenu();
};

#endif