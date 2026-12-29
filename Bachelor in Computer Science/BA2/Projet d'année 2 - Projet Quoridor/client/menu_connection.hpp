#ifndef MENU_CONNECTION_HPP
#define MENU_CONNECTION_HPP


#include <string>
#include <vector>
#include "menu.hpp"

class MenuConnection: public Menu {
    enum options{goToConnection=1, goToCreateAccount=2, exit=3, max_input=3};
    int client_socket;
    
    public:
        MenuConnection(int sock): client_socket{sock} {}
        static int createAccount(int client_socket, std::string pseudo, std::string mdp);// return 0 si creation reussi, snn -1
        static int connection(int client_socket, std::string pseudo, std::string mdp);   // return -1 si connexion rate, snn renvoie la clé lié à notre compte
        void run();
        void DisplayMenuConnection();
        std::vector<std::string> AskInfo();
};

#endif
