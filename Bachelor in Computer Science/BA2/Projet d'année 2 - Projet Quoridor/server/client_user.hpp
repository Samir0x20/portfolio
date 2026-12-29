#ifndef CLIENT_USER_HPP
#define CLIENT_USER_HPP

#include <vector>
#include <memory>
#include <string>


class CustomGame;

class ClientUser {
    const int sock;
    int key;
    int chattingWith;
    std::shared_ptr<CustomGame> currentGame;
    std::vector<std::shared_ptr<CustomGame>> myGameRequest;
    public:
        ClientUser(int sock): sock{sock}, key{-1}, chattingWith{-1} {};

        // GETTER
        int getSocket() const {return this->sock;}
        int getKey() const {return this->key;}
        std::vector<std::shared_ptr<CustomGame>> getGameRequest() {return this->myGameRequest;};
        std::shared_ptr<CustomGame> &getCurrentGame() {return this->currentGame;}
        std::vector<std::string> getGamesSaved();
        int getChattingWith() {return this->chattingWith;}
        
        // Other Methods
        void connection(int key);
        void disconnect();
        void addGameRequest(std::shared_ptr<CustomGame> newGame);
        void removeGameRequest(std::shared_ptr<CustomGame> game);
        void refuseAllGameRequest();
        bool isInGame();
        void joinGame(std::shared_ptr<CustomGame>);
        void setChattingWith(int key) {this->chattingWith = key;}
        void stopChat() {this->chattingWith = -1;}
        void gameStopped();
};


#endif