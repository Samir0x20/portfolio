#include "client.hpp"
#include "menu_connection.hpp"

#include <sys/socket.h> // socket()
#include <netinet/in.h> // sockaddr_in
#include <arpa/inet.h>  // inet_pton()


using namespace std;

/**
 * Methodes privées
 **/

//Methode qui etablie la connection au server
int Client::initConnection(std::string ip, int port) {
    this->client_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    // Conversion de string vers IPv4 ou IPv6 en binaire
    if (inet_pton(AF_INET, ip.c_str(), &serv_addr.sin_addr) == 0) {
        perror("IP adress not valid.");
        return -3;
    }

    // on essaie de se connecter
    if (connect(this->client_socket, (struct sockaddr *)&serv_addr, sizeof(serv_addr))) {
        perror("connect to server failed");
        return -2;
    }
    return 0;
}

/**
 * Méthode publics
 **/

//Methode qui run la connection au server et lance le menu version terminal
void Client::run(int port, string ip){
    int connexionError = this->initConnection(ip, port);
    if (connexionError < 0) 
        exit(EXIT_FAILURE);

    MenuConnection menuConnection{this->client_socket};
    menuConnection.run();
}

//Methode qui run la connection au server version
int Client::runQT(int port, string ip){
    int connexion_error = this->initConnection(ip, port);
    if(connexion_error<0){
        return connexion_error;
    }
    return 0;
}

void Client::setKey(int cle) {
    this->key = cle;
}

int Client::getClient_socket(){
    return this->client_socket;
}
