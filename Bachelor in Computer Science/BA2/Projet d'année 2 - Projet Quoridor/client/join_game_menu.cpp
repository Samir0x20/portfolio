#include "join_game_menu.hpp"
#include "../common/common.hpp"
#include "../common/socketlib.hpp"
#include "game.hpp"
#include <iostream>
#include <unistd.h> // debug

using namespace std;

/**
 * Run le menu pour rejoindre une partie dans le terminale.
 */
void JoinGameMenu::run() {
    this->update();
    int user_choice = -1;
    this->displayRequests();
    while(user_choice != options::exit) {
        this->displayOptions();
        user_choice = this->askInput(options::max_input);

        switch (user_choice) {
            case options::joinGame: {
                cout << "Quelle partie voulez-vous rejoindre ? " << endl;
                int index = this->askInput(this->myRequests.size()) - 1;
                packet p{JOINGAME, to_string(this->myRequests[index])};
                send_packet(this->sock, &p);
                receive_packet(this->sock, &p);
                FriendsParser parser{p.request};
                if (p.typeRequest == FAILEDREQUEST) {
                    this->clear(0);
                    cout << "La partie demandée n'existe plus." << endl;
                    sleep(2);
                    break;
                }
                if (p.typeRequest == RESUMESAVEDGAME) {    
                    receive_packet(this->sock, &p);
                    int nb_move = stoi(p.request);
                    vector<string> savedMoves;
                    for (int i=0; i<nb_move; i++) {
                        receive_packet(this->sock, &p);
                        savedMoves.push_back(p.request);
                    }
                    Game game{this->sock, this->myKey, parser.getFriendsKeyList()};
                    game.playAllMoves(savedMoves);
                    game.playGame();
                }
                else {
                    Game game{this->sock, this->myKey, parser.getFriendsKeyList()};
                    game.playGame();
                }
                break;
            }
            case options::refresh: {
                this->update();
                this->displayRequests();
                break;
            }
        }
    }
}

/**
 * Affiche les requètes recu dans notre terminale
 */
void JoinGameMenu::displayRequests() {
    this->clear(0);
    int counter=1;
    cout << "Vos demandes de partie: " << endl;
    for (string &pseudo: this->pseudoOfMyRequests) {
        cout << counter << ") " << pseudo << endl;
        counter++;
    }
    cout << endl;
}

/**
 * Affiche les options dans le terminal.
 */
void JoinGameMenu::displayOptions() {
    cout << "1. Rejoindre une partie" << endl;
    cout << "2. Rafraichir" << endl;
    cout << "3. Retour au menu principal" << endl;
}

/**
 * Actualise this->myRequests et this->pseudoOfMyRequests avec les données du serveur.
 */ 
void JoinGameMenu::update() {
    this->myRequests.clear();
    this->pseudoOfMyRequests.clear();
    packet p{GETGAMEREQUEST};
    send_packet(this->sock, &p);
    receive_packet(this->sock, &p);
    int numberOfRequest = stoi(p.request);
    for (int i=0; i < numberOfRequest; i++) {
        receive_packet(this->sock, &p);
        myRequests.push_back(stoi(p.request));
    }
    for (int &key: this->myRequests) {
        packet p{GETPSEUDO, to_string(key)};
        send_packet(this->sock, &p);
        receive_packet(this->sock, &p);
        this->pseudoOfMyRequests.push_back(p.request);
    }
}

vector<string> JoinGameMenu::getPseudoOfMyRequests() {
    return this->pseudoOfMyRequests;
}