#ifndef FRIENDSLIST_MENU_HPP
#define FRIENDSLIST_MENU_HPP

#include "menu.hpp"
#include <vector>
#include <string>


class FriendsListMenu: public Menu {
    int sock;
    int myKey;
    std::vector<int> friendsKey;
    std::vector<std::string> friendsPseudo;
    enum options{addFriendChoice=1, playWithFriends=2, exit=3, max_input=3};

    public:
        FriendsListMenu(int sock, int myKey): sock{sock}, myKey{myKey} {this->updateAll();};
        void updateAll();
        void run();
        std::vector<std::string> getFriendsPseudo() {return this->friendsPseudo;}
        std::vector<int> getFriendsKey() {return this->friendsKey;}
        bool addFriend(std::string pseudo);

    private:
        void updatePseudo();
        void displayFriends();
        void displayOptions();
};

#endif