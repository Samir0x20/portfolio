#include "client_user.hpp"
#include "../common/common.hpp"
#include "../common/socketlib.hpp"
#include "matchmaking.hpp"
#include "custom_game.hpp"
#include <filesystem>   // directory_iterator()
#include <fstream>
#include <algorithm>    // remove
#include <assert.h>
#include <iostream> //DEBUG

using namespace std;

/*******************************
 *                             *
 *         ClientUser          *
 *                             *
 *******************************/


/**
* La méthode renvoie l'ensemble des parties sauvegardées par un utilisateur.
* @return un vecteur de string contenant le nom des parties sauvées.
*/
vector<string> ClientUser::getGamesSaved() {
    vector<string> toReturn;
    string path = "./game_saved/";
    string file;
    for (const auto & entry : filesystem::directory_iterator(path)) { //Itère les parties sauvegardées
        file = entry.path().string();
        file.erase(file.begin(), file.begin()+path.size()); // on doit retirer le ./game_saved/avant
        GameSavedParser parser{file};
        vector<int> keys = parser.getPlayersKey();
        if (find(keys.begin(), keys.end(), this->key) != keys.end()) {
            toReturn.push_back(file); 
            //ajoute si la clé du joueur est contenue dans la liste des clés des joueurs de la partie
        }
    }
    return toReturn;
}


/**
 * Other Methods
 */

void ClientUser::connection(int key) {
    this->key = key;
}

void ClientUser::disconnect() {
    this->key = -1;
    if (currentGame != nullptr)
        CustomGame::deleteCustomGame(this->currentGame);
    this->refuseAllGameRequest();
}

bool ClientUser::isInGame() {
    if (this->currentGame == nullptr) 
        return false;
    else
        return true;
}

void ClientUser::addGameRequest(shared_ptr<CustomGame> newGame) {
    this->myGameRequest.push_back(newGame);
}

void ClientUser::gameStopped() {
    this->currentGame.reset();
}

void ClientUser::refuseAllGameRequest() {
    for (auto &game: this->myGameRequest) {
        CustomGame::deleteCustomGame(game);
    }
    assert(this->myGameRequest.size() == 0);
}

void ClientUser::joinGame(shared_ptr<CustomGame> game) {
    this->removeGameRequest(game);
    this->refuseAllGameRequest();
    this->currentGame = game;
    this->currentGame->join(this->key);
}

/*
* Enlève la partie que l'on cherche à joindre des GameRequest. 
* Cela ne détruit pas l'objet "Game" en tant que tel.
*/
void ClientUser::removeGameRequest(std::shared_ptr<CustomGame> game) {
    for (size_t i=0; i<this->myGameRequest.size(); i++) {
        if (this->myGameRequest[i] == game) {
            this->myGameRequest.erase(this->myGameRequest.begin() + i);
            return;
        } 
    }
}


