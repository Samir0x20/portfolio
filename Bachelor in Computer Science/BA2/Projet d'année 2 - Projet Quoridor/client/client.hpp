#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>

class Client {
    int	client_socket;
    int key;
    std::string pseudo;

    public:
        Client(): key{-1} {}
        void run(int port, std::string ip); 
        int runQT(int port, std::string ip);
        int getClient_socket();
        int getKey() {return key;}
        void setKey(int key);
        std::string getPseudo(){return pseudo;}
        void setPseudo(std::string newPseudo){pseudo = newPseudo;}
    private:
        int initConnection(std::string ip, int port);
};

#endif
