#include "main_menu.hpp"
#include "friendslist_menu.hpp"
#include "../common/socketlib.hpp"
#include "game_menu.hpp"
#include "ranking_menu.hpp"
#include "resume_game_menu.hpp"
#include "join_game_menu.hpp"
#include <iostream>
#include <unistd.h>     // sleep();

using namespace std;

//Methode qui lance le menu du jeu 
void MainMenu::run() {
    int input = -1;
    while(input != options::disconnect){
        this->displayMenu();
        input = this->askInput(options::max_input);
        switch(input){
            case options::playGame: { // Se met en file d'attente, pour lancer une partie
                GameMenu gameMenu{this->sock, this->account};
                gameMenu.run();
                break;
            }
            case options::resumeGame: {
                ResumeGameMenu resumeGameMenu{this->sock, this->account};
                resumeGameMenu.run();
                break;
            }
            case options::joinGame: {
                JoinGameMenu joinGameMenu{this->sock, this->account};
                joinGameMenu.run();
                break;
            }
            case options::seeFriends :{    // afficher liste d'amis
                FriendsListMenu friendsListMenu{this->sock, this->account};
                friendsListMenu.run();
                break;
            }
            case options::seeRanking:
                RankingMenu rankingMenu{this->sock};
                rankingMenu.run();
                break;
        }
    }
    // on dit au serveur que notre user se deconnecte de son compte
    this->sendDisconnectRequest(this->sock);
    cout << "Vous etes deconnecté" << endl;
    sleep(2);
}

void MainMenu::displayMenu() {
    this->clear(0);
    cout<<"1.Commencer une partie"<<endl;
    cout<<"2.Charger une partie"<<endl;
    cout<<"3.Rejoindre une partie" << endl;
    cout<<"4.Liste d'amis"<<endl;
    cout<<"5.Classement"<<endl;
    cout<<"6.Disconnection"<<endl;
}

//Methode qui envoie au serveur qu'on se disconnecte
void MainMenu::sendDisconnectRequest(int sock) {
    packet p{DISCONNECTACCOUNT};
    send_packet(sock, &p);
}