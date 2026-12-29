#ifndef CUSTOM_GAME_HPP
#define CUSTOM_GAME_HPP

#include <memory>
#include <vector>
#include <string>

#include "../common/common.hpp"
#include "client_user.hpp"

/**
 * Classe représentant une partie.
 * Attributs:
 *      nbPlayer: le nombre de joueurs 
 *      gameStarted: pour savoir si notre partie a commencée
 *      gameFinished: pour savoir si notre partie est finies
 *      host: la personne qui a créer la partie
 *      readyPlayer: les joueurs étant pret pour joueur la partie.
 *      waitingPlayer: les joueurs que nous attendons pour lancer la partie
 *      gameHistory: un vecteur contenant tous les moves.
 *      savedGameFilename: le nom de fichier de la partie à reprendre.
 */
class CustomGame {
    const int nbPlayer;
    bool gameStarted;
    bool gameFinished;
    std::shared_ptr<ClientUser> host;
    std::vector<std::shared_ptr<ClientUser>> readyPlayer;
    std::vector<std::shared_ptr<ClientUser>> waitingPlayer;
    std::vector<std::string> gameHistory;
    std::string savedGameFilename;
    public:
        static std::shared_ptr<CustomGame> createGameFromMatchmaking(std::vector<std::shared_ptr<ClientUser>> players);
        static std::shared_ptr<CustomGame> createCustomGame(std::vector<std::shared_ptr<ClientUser>> players, std::shared_ptr<ClientUser> host);
        static void deleteCustomGame(std::shared_ptr<CustomGame> game, bool wasSaved=false);
        CustomGame(std::vector<std::shared_ptr<ClientUser>> players, std::shared_ptr<ClientUser> host): nbPlayer{static_cast<int>(players.size())}, 
                                                                                                        gameStarted{false}, gameFinished{false}, 
                                                                                                        host{host}, waitingPlayer{players} {}
        ~CustomGame();
        
        // SETTER
        void setSavedGameFilename(std::string filename) {this->savedGameFilename = filename;};
        void setGameFinished() {this->gameFinished = true;}

        // GETTER
        std::shared_ptr<ClientUser> getHost() {return this->host;}

        void join(std::shared_ptr<ClientUser> user);
        void join(int userKey);        
        void sendMove(std::string move, std::shared_ptr<ClientUser> sender);
        void saveGame();

    private:
        bool isSavedGame() {return this->savedGameFilename.size() > 0;}
        void addMoveToHisotry(std::string move) {this->gameHistory.push_back(move);}
        void removeFromWaitingPlayer(std::shared_ptr<ClientUser>);
        void update();
        void tellClientGameStart(const int typeRequest = VALIDREQUEST);
        void sendSavedGame();
        void deleteSavedGameFile();
        std::string createGameSavedFilename();
        int getMaxKey();
        std::string vectToString(std::vector<std::shared_ptr<ClientUser>> players);
};


#endif