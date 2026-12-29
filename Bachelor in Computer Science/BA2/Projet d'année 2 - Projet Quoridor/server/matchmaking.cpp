#include "matchmaking.hpp"
#include "../common/socketlib.hpp"
#include "custom_game.hpp"

using namespace std;


/*******************************
 *                             *
 *        Matchmaking          *
 *                             *
 *******************************/

void Matchmaking::addPlayer(int nbPLayer, shared_ptr<ClientUser> newClient) {
    if (nbPLayer == 2) 
        this->waitingList2Player.push_back(newClient);
    else if (nbPLayer == 4)
        this->waitingList4Player.push_back(newClient);
}

void Matchmaking::updateAll() {
    this->update2Player();
    this->update4Player();
}

void Matchmaking::update2Player() {
    // si moins de 2 joueurs, impossible de creer une partie
    if (this->waitingList2Player.size() < 2) return;

    // comme on plus de 4 joueur, on creer notre partie
    vector<shared_ptr<ClientUser>> players;
    for (size_t i=0; i<2; i++)
        players.push_back(this->waitingList2Player.at(i));
    this->waitingList2Player.erase(this->waitingList2Player.begin(), this->waitingList2Player.begin()+2);  // supprime les 2 elements de notre liste
    shared_ptr<CustomGame> game = CustomGame::createGameFromMatchmaking(players);
}

void Matchmaking::update4Player() {
    // si moins de 4 joueurs, impossible de creer une partie
    if (this->waitingList4Player.size() < 4) return;

    // comme on plus de 4 joueur, on creer notre partie
    vector<shared_ptr<ClientUser>> players;
    for (size_t i=0; i<4; i++)
        players.push_back(this->waitingList4Player.at(i));
    this->waitingList4Player.erase(waitingList4Player.begin(), waitingList4Player.begin()+4);
    shared_ptr<CustomGame> game = CustomGame::createGameFromMatchmaking(players);
}

void Matchmaking::removeFromQueue(int key) {
    // verifie d'abord dans la queue 1vs1
    for (size_t i=0; i<this->waitingList2Player.size(); i++) {
        if (this->waitingList2Player[i]->getKey() == key) { // si notre clé est dans la liste on la supprime
            this->waitingList2Player.erase(this->waitingList2Player.begin()+i);
            return;
        }
    }
    // verifie ensuite dans la queue 2vs2
    for (size_t i=0; i<this->waitingList4Player.size(); i++) {
        if (this->waitingList4Player[i]->getKey() == key) { // si notre clé est dans la liste on la supprime
            this->waitingList4Player.erase(this->waitingList4Player.begin()+i);
            return;
        }
    }
}