#include "custom_game.hpp"
#include "../common/socketlib.hpp"
#include "matchmaking.hpp"
#include <filesystem>   // directory_iterator()
#include <fstream>
#include <assert.h>
#include <cstdio>
#include <iostream> // DEBUG

using namespace std;

/**
 * Factory Methods
 */


/**
 * Permet de créer un shared_ptr de CustomGame depuis le matchmaking
 */
shared_ptr<CustomGame> CustomGame::createGameFromMatchmaking(vector<shared_ptr<ClientUser>> players) {
    shared_ptr<ClientUser> host = players[0];
    shared_ptr<CustomGame> game = make_shared<CustomGame>(players, host);
    // on init notre gameHisotry en ajoutant les clées de chaque joueurs au debut
    game->addMoveToHisotry(game->vectToString(players));
    for (auto &user: players) {
        user->joinGame(game);
    }
    return game;
}

/**
 * Permet de créer un shared_ptr de CustomGame pour des parties personnalisées entre joueurs.
 */
shared_ptr<CustomGame> CustomGame::createCustomGame(vector<shared_ptr<ClientUser>> players, shared_ptr<ClientUser> host) {
    shared_ptr<CustomGame> custom = make_shared<CustomGame>(players, host);
    // on init notre gameHisotry en ajoutant les clées de chaque joueurs au debut
    custom->addMoveToHisotry(custom->vectToString(players));
    return custom;
}

/**
 * Permet de supprimer proprement une instance CustomGame ainsi que tout les endroits ou elle est référencé.
 */
void CustomGame::deleteCustomGame(shared_ptr<CustomGame> game, bool wasSaved) {
    // cas 1: partie est terminé, -> on suprrime instance currentGame de chaque joueur
    if (game->gameFinished) {
        for (auto &user: game->readyPlayer)
            user->gameStopped();
        return;
    }
    // cas 2: partie en cours, mais s'arrete
    if (game->gameStarted && (! game->gameFinished)) {
        packet p;
        if (wasSaved) p.typeRequest = SAVECURRENTGAME;
        else    p.typeRequest = STOPCURRENTGAME;
        // -> on envoie d'abord a tous les joueurs que la partie est bien finies
        for (auto &user: game->readyPlayer) {
            if (user->getKey() != -1){
                cout<<"partie annulé : " << user->getKey()<<endl;
                send_packet(user->getSocket(), &p);
            }
        }
        // -> supprime instance currentGame dans chaque joueur
        for (auto &user: game->readyPlayer)
            user->gameStopped();
        return;
    }
    // cas 3: partie pas encore lancée
    // se retire de la gameRequest de chaque joueur, encore dans la liste d'attente
    for (auto &user: game->waitingPlayer)
        user->removeGameRequest(game);
    // previens les joueurs prêt que la partie est annulé
    packet p{FAILEDREQUEST};
    for (auto &user: game->readyPlayer) {
        // si utilisateur est connecté
        if (user->getKey() != -1)
            send_packet(user->getSocket(), &p);
        user->gameStopped();
    }
}

CustomGame::~CustomGame() {
    cout << "CustomGame destructor" << endl;
}

/**
 * Game Methods (public)
 */

/**
 * Pour faire rejoindre le joueur user à notre partie + update(), ce qui nous permet de verifier si la partie peut etre lancé.
 */
void CustomGame::join(shared_ptr<ClientUser> user) {
    this->removeFromWaitingPlayer(user);
    this->readyPlayer.push_back(user);
    this->update();
}

void CustomGame::join(int userKey) {
    shared_ptr<ClientUser> joiningUser;
    for (auto &user: this->waitingPlayer) {
        if (user->getKey() == userKey) {
            joiningUser = user;
            break;
        }
    }
    assert(joiningUser != nullptr);
    this->join(joiningUser);
}

/**
 * Vérifie si notre partie peut commencer, cad que tous les joueurs sont pret, si ou envoie au client une confiramtion.
 */
void CustomGame::update() {
    if (static_cast<int>(this->readyPlayer.size()) == this->nbPlayer) {
        if (this->isSavedGame()) {
            this->tellClientGameStart(RESUMESAVEDGAME);
            this->deleteSavedGameFile();
        }
        else
            this->tellClientGameStart();
        this->gameStarted = true;
        return;
    }
}


/**
 * InGame Methods
 */

/**
 * Envoie un move a tous les joueurs de la partie excepté le joueur qui nous a envoyer le move.
 */
void CustomGame::sendMove(string move, shared_ptr<ClientUser> sender) {
    this->addMoveToHisotry(move);
    packet p{MOVE, move};
    for (auto &player: this->readyPlayer) {
        if (player != sender)
            send_packet(player->getSocket(), &p);
    }
}

/**
 * History Methods
 */

/**
 * Permet de sauvegarder la partie dans un fichier qui se trouvera dans le dossier 'game_saved/'
 */
void CustomGame::saveGame() {
    string path = "./game_saved/" + this->createGameSavedFilename();
    ofstream historyFile;
    historyFile.open(path);

    // ajoute tt les moves
    for (auto &s: this->gameHistory)
        historyFile << s << "\n";
    historyFile.close();
}

/**
 * Permet de générer un nom de fichier pour notre partie sous la forme <uniqueId>.<keyPlayer1>.<keyPlayer2>.txt
 */
string CustomGame::createGameSavedFilename() {
    FriendsParser parser{this->gameHistory.at(0)};
    vector<int> keys = parser.getFriendsKeyList();
    string path = "./game_saved/";
    vector<string> game_saved;
    for (const auto & entry : filesystem::directory_iterator(path)) {
        game_saved.push_back(entry.path().string());
    }
    string filename = to_string(this->getMaxKey() + 1) + ".";
    for (int key: keys)
        filename.append(to_string(key) + ".");
    filename.append("txt");
    return filename;
}

/**
 * Renvoie le plus grand ID de partie sauvegardée.
 */
int CustomGame::getMaxKey() {
    int maxIndex = -1;
    string path = "./game_saved/";
    string lastLine;
    for (const auto & entry : filesystem::directory_iterator(path)) {
        lastLine = entry.path().string();
        lastLine.erase(lastLine.begin(), lastLine.begin()+path.size()); // supprime le path, pour ne garder que le nom de fichier
        GameSavedParser parser{lastLine};
        if (parser.getIndex() > maxIndex)
            maxIndex = parser.getIndex();
    }
    return maxIndex;
}


/**
 * Private Methods
 */


/**
 * Supprime le ClientUser de this->waitingPlayer
 */
void CustomGame::removeFromWaitingPlayer(shared_ptr<ClientUser> toRemove) {
    for (size_t i=0; i<this->waitingPlayer.size(); i++) {
        if (this->waitingPlayer.at(i) == toRemove) {
            this->waitingPlayer.erase(this->waitingPlayer.begin() + i);
            break;
        }
    }
}

/**
 * Permet de charger une partie sauvegardée, en envoyant tous les coups a chaque joueurs.
 */
void CustomGame::sendSavedGame() {
    string path = "./game_saved/" + this->savedGameFilename;
    ifstream file;
    file.open(path);
    vector<string> toSend;
    string data;
    getline(file, data);    // pour passer la ligne contenant les clés
    while (getline(file, data))
        toSend.push_back(data);

    // on envoie le nombre de move a chaque user
    packet p{VALIDREQUEST, to_string(toSend.size())};
    for (auto &user: this->readyPlayer) {
        send_packet(user->getSocket(), &p);
    }
    // envoie chaque move a chaque user
    for (string &move:toSend) {
        p.request = move;
        for (auto &user: this->readyPlayer) {
            send_packet(user->getSocket(), &p);
        }
    }
}

/**
 * Supprime le fichier de la partie sauvergardée.
 */
void CustomGame::deleteSavedGameFile() {
    string path = "game_saved/" + this->savedGameFilename;
    remove(path.c_str());
}

/**
 * @return un string séparé par des '/'
 */
string CustomGame::vectToString(vector<shared_ptr<ClientUser>> players) {
    string toReturn;
    for (auto &i: players)
        toReturn.append(to_string(i->getKey())+"/");
    return toReturn;
}

/**
 * Envoie a tous les joueurs que la partie a commencée, et si c'est une partie sauvegardée, on envoie les coups.
 */
void CustomGame::tellClientGameStart(int typeReq) {
    string playersKey = this->vectToString(this->readyPlayer);
    // send them a start packet
    packet p{typeReq, playersKey};
    for (auto &player: this->readyPlayer)
        send_packet(player->getSocket(), &p);
    if (typeReq == RESUMESAVEDGAME)
        this->sendSavedGame();
}
