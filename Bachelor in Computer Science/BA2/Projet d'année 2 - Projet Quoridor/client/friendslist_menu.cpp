#include "friendslist_menu.hpp"
#include "../common/socketlib.hpp"
#include "game.hpp"
#include <iostream>
#include <unistd.h> // sleep()
#include <algorithm> // all_of

using namespace std;

/**
 * Actualise notre this->friendsKey and this->friendsPseudo, avec les infos du serveur
 */
void FriendsListMenu::updateAll() {
    this->friendsKey.clear();
    packet p{GETFRIENDSLIST};
    send_packet(this->sock, &p);
    receive_packet(this->sock, &p);
    FriendsParser parser{p.request};
    this->friendsKey = parser.getFriendsKeyList();
    this->updatePseudo();
}

/**
 * Actualise notre this->friendsPseudo, en demandant successivement le pseudo correspondant à chaque clé de this->friendsKey
 */
void FriendsListMenu::updatePseudo() {
    this->friendsPseudo.clear();
    for (int &i: this->friendsKey) {
        packet p_pseudo{GETPSEUDO, to_string(i)};
        send_packet(this->sock, &p_pseudo);
        receive_packet(this->sock, &p_pseudo);
        this->friendsPseudo.push_back(p_pseudo.request);
    }
}


/**
 * Lance le menu pour le terminal
 */
void FriendsListMenu::run() {
    int user_choice = -1;
    while(user_choice != options::exit) {
        this->displayFriends();
        this->displayOptions();
        user_choice = this->askInput(options::max_input);
        switch (user_choice) {
            case options::addFriendChoice: {
                clear(0);
                string pseudo;
                cout << "Ajout d'amis" << endl << "Entrez le pseudo de votre ami: ";
                cin >> pseudo;
                cout << endl;
                if (this->addFriend(pseudo)) {
                    cout << "Ajout reussi." << endl;
                    this->updateAll();
                }
                else
                    cout << "Ajout de l'ami a échoué." << endl;
                sleep(2);
                break;
            }
            case options::playWithFriends: {
                cout << "Avec quel ami voulez-vous jouer ? (pour annuler tapez: " << to_string(this->friendsKey.size() + 1) << ")" << endl;
                int friendKeyIndex = this->askInput(this->friendsKey.size() + 1) - 1;
                if (friendKeyIndex == (int) this->friendsKey.size() + 1) break;
                packet p{ASKFRIENDTOPLAY, to_string(this->friendsKey.at(friendKeyIndex))};
                send_packet(this->sock, &p);
                cout << "En attente de l'adversaire" << endl;
                receive_packet(this->sock, &p);

                if (p.typeRequest == FAILEDREQUEST) {
                    cout << "La partie ne peut pas etre lancée." << endl;
                    cout << "L'ami sélectionné n'est soit pas connecté ou se trouve déjà dans une autre partie" << endl;
                    sleep(3);
                    break;
                }
                FriendsParser parser{p.request};
                Game game{this->sock, this->myKey, parser.getFriendsKeyList()};
                game.playGame();
                break;
            }
        }
    }
}


/**
 * Affiche la liste d'amis dans le terminal
 */
void FriendsListMenu::displayFriends() {
    this->clear(0);
    cout << "Vos Amis: " << endl;
    int count = 1;
    for (string &pseudo: this->friendsPseudo) {
        cout << count << ") " << pseudo << endl;
        count++;
    }
    cout << endl;
}


/**
 * Affiche les options disponibles dans le terminal
 */
void FriendsListMenu::displayOptions() {
    cout << "1.Ajouter un ami" << endl;
    cout << "2.Jouer avec un ami" << endl;
    cout << "2.Retourner au menu" << endl;
}

/**
 * On essaie d'ajouter un ami, en interagissant avec le serveur.
 * Return:
 *      true: si l'ajout a réussi sinon false
 */
bool FriendsListMenu::addFriend(string pseudo) {
    cout << pseudo << endl;
    packet p{ADDFRIEND, pseudo};
    send_packet(this->sock, &p);
    receive_packet(this->sock, &p);
    if (p.typeRequest == 0)
        return true;
    else
        return false;
}
