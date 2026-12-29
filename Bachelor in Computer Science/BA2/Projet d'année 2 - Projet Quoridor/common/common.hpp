#ifndef COMMON_HPP
#define COMMON_HPP

#include <string>
#include <vector>


int const FAILEDREQUEST = -1;
int const VALIDREQUEST = 0;
int const CREATIONACCOUNT = 1;
int const CONNECTION = 2;
int const WAITINGBATTLE = 3;    // req (string): 2 ou 4 -> le nombre de joueur | reponse: req (string) <keyPlayer1>,<keyPlayer2>(,<keyPlayer3>,<keyPlayer4>)
int const MOVE = 4;             // req (string), envoie le string écrit par le joueur, puis renvoie la meme requete aux autres joueurs
int const GETPSEUDO = 5;    // req (string): <key_to_search>
int const GETFRIENDSLIST = 6;
int const ADDFRIEND = 7;    // req (string): <pseudo> -> rep: typeReq: 0 ou 1
int const GAMEFINISH = 8;   // depuis le client: req (string) <1 ou 0> ou 1 est gagné et 0 est perdu
                            // le server ne renvoie pasd de reponse mais actualise la db + clear le vecteur d'oposant du client lenvoyant
int const GETRANKING = 9;   // envoie d'abord le nombre de personne que l'on va envoyer, puis succesivement chaque user dans l'ordre
int const DISCONNECTACCOUNT = 10;
int const CANCELMATCHMAKING = 11;
int const STOPCURRENTGAME = 12;
int const GETFRIENDSRANKING = 13;   // envoie d'abord le nombre de user à envoier, puis les envoie succesivement (dans l'ordre)
int const SAVECURRENTGAME = 14;     // sauvegarde la game en cours et arrete la partie en cours
int const GETSAVEDGAMES = 15;       // le serveur renvoie d'abord le nombre de partie sauvegardée puis les envoie une par une à l'utilisateur
int const RESUMESAVEDGAME = 16;     // le client envoie le nom du fichier de la partie qu'il veut reprendre,
                                    // s'il recoit une VALIDREQUEST, il reste en attente 
                                    // , snn recoit FAILEDREQUEST, ce qui signifie que tout les joueur ne soit pas en ligne
int const GETGAMEREQUEST = 17;  // pour demander toutes les demandes de partie que je recois, envoie d'abord le nombre puis
                                // succesivement chaque id de la personne voulant jouer.
int const JOINGAME = 18;        // envoie l'id du joueur qu'il veut rejoindre
                                // si reponse type=RESUMESAVEDGAME: <keyPlayer1>,<keyPlayer2>(,<keyPlayer3>,<keyPlayer4>) puis le nombre de coup
                                // a envoyer, ensuite les envoie usccesivement sinon juste <keyPlayer1>,<keyPlayer2>(,<keyPlayer3>,<keyPlayer4>)
int const ASKFRIENDTOPLAY = 19;
int const STARTCHAT = 20;       // req: clé avec qui on veut chat -> renvoie soit 0: si il est dans les menu, -1 -> si il en pleine partie, -2-> si pas connecté
int const CHAT_MESSAGE = 21;    // req: envoie un message au 2 personnes du chat, renoive FAILEDREQUEST si l'ami n'est plsu dasn le chat
int const ENDCHAT = 22;         // req: dit que nous avons quitté le chat

struct packet {
    int typeRequest;
    std::string request;
    packet(int typeRequest, std::string request): typeRequest{typeRequest}, request{request} {};
    packet(int typeRequest): typeRequest{typeRequest}, request{""} {};
    packet()=default;
};


class Parser{
    std::vector<std::string> vectorWords;
    public:
        // Parser(string msg): vectorWords{splitBySpace(msg)} {};
        Parser(std::string msg, std::string separator): vectorWords{splitBySeparator(msg, separator)} {};
        std::vector<std::string> &getVectorWords() {return vectorWords;}
    
    private:
        std::vector<std::string> splitBySeparator(std::string line, std::string separator);
};

class FriendsParser: public Parser {
    public:
        FriendsParser(std::string s): Parser{s, "/"} {};
        std::vector<int> getFriendsKeyList();
};

class CSVParser: public Parser {
    public:
        CSVParser(std::string line): Parser{line, ","} {};
};

class ConnectionParser : public Parser{
    public:
        ConnectionParser(std::string request): Parser{request, " "} {};
        std::string getPseudo() {return Parser::getVectorWords()[0];};
        std::string getPassword() {return Parser::getVectorWords()[1];};
};

class GameSavedParser: public Parser {
    public:
        GameSavedParser(std::string filename): Parser{filename, "."} {};
        int getIndex() {return stoi(Parser::getVectorWords()[0]);};
        std::vector<int> getPlayersKey();
};

// utilié par le serveur pour le ranking
bool compareForRanking(std::string string1, std::string string2);

#endif