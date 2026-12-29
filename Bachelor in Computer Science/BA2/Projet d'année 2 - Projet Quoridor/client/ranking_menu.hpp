#ifndef RANKING_MENU_HPP
#define RANKING_MENU_HPP

#include "menu.hpp"
#include <vector>
#include <string>

class RankingMenu: public Menu {
    int sock;
    std::vector<std::string> ranking;   // sous la forme: <pseudo>,<win>,<loose>
    enum options{globalRanking=1, friendsRanking=2, exit=3, max_input=3};
    
    public:
        RankingMenu(int sock): sock{sock} {};
        void updateGlobalRanking();
        void updateFriendsRanking();
        void run();
        std::vector<std::string> getRanking();

    private:
        void displayOptions();
        void displayRanking();
};

#endif