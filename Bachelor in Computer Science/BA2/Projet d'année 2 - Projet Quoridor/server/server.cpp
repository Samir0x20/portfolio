#include <sys/socket.h> // socket()
#include <fstream>
#include <iostream>
#include <algorithm> // find() + sort()
#include <assert.h>
#include <filesystem>   // directory_iterator()
#include "custom_game.hpp"

#include "server.hpp"

using namespace std;

/*******************************
 *                             *
 *          DBManager          *
 *                             *
 *******************************/

/********************
 * Privates Methods *
 ********************/

/**
 * Modifie notre entré pour la clé 'key' avec notre 'newLine'
 */
void DBManager::changeLineWithKey(int key, string newLine) {
    vector<string> tmp; // utilise comme stockage temporaire du fichier
    ifstream db_file;

    db_file.open(this->path);

    string line;
    while(getline(db_file, line)) {
        CSVParser parser{line};
        if (stoi(parser.getVectorWords()[col::key]) == key) {
            tmp.push_back(newLine);
        }
        else
            tmp.push_back(line);
    }
    db_file.close();

    // réecrit notre ancien fichier avec 'tmp'
    ofstream newFile;
    newFile.open(this->path);
    for (auto &s: tmp)
        newFile << s << "\n";
    newFile.close();
}

/**
 * Convertit un vecteur de string en un string ou chaque élément est séparé par une virgule.
 */
string DBManager::vectToString(vector<string> v) {
    string toReturn;
    for (string &s: v)
        toReturn.append(s + ",");
    // suprrime la derniere virgule
    toReturn.erase(toReturn.end()-1);
    return toReturn;
}

/**
 * Initialise notre clé max, cette methode n'est appelé que dans le constructeur de DBManager.
 */
void DBManager::initMaxKey() {
    this->max_key = 0;
    string line;
    ifstream db_file{this->path};

    while(getline(db_file, line))
        this->max_key++;
}

/*******************
 * Publics Methods *
 *******************/

/**
 * Ajoute un compte grace à un pseudo et un mot de passe.
 * @return true si le compte a été créé sinon false
 */
bool DBManager::addAccount(string pseudo, string mdp) {
    ifstream db_file(this->path);
    string line;
    int count = 0;
    // verifie que le pseudo ne soit pas deja utilisé
    while(getline(db_file, line)) {
        count++;
        CSVParser parser(line);
        if (parser.getVectorWords()[col::pseudo] == pseudo) {
            return false;
        }
    }
    
    // le pseudo n'est pas deja utilisé, donc on l'ajoute
    ofstream db_fileW(this->path, ios::out | ios::app);
    db_fileW.seekp(0, ios_base::end);
    db_fileW << count + 1 << "," << pseudo << "," << mdp << ",0,0,,"<< endl;
    // update max_key
    this->max_key = count + 1;
    return true;
}

/**
 * @return renvoie le vecteur de string correspondant au compte lié au pseudo 'pseudo'
 */
vector<string> DBManager::getAccountFromPseudo(string pseudo) {
    ifstream db_file(this->path);
    string line;
    // cherche le bon pseudo
    while(getline(db_file, line)) {
        CSVParser parser(line);
        if (parser.getVectorWords()[this->col::pseudo] == pseudo) {
            return parser.getVectorWords();
        }
    }
    string errorMessage = "Pas de compte au pseudo '" + pseudo + "'.";
    cout << errorMessage << endl;
    return vector<string>{};    // sinon on return un vecteur vide
}

/**
 * @return renvoie le vecteur de string correspondant au compte lié à la clé 'key'
 */
vector<string> DBManager::getAccountFromKey(int key) {
    ifstream db_file(this->path);
    string line;
    // cherche le bon pseudo
    while(getline(db_file, line)) {
        CSVParser parser(line);
        if (stoi(parser.getVectorWords()[this->col::key]) == key) {
            return parser.getVectorWords();
        }
    }
    string errorMessage = "Pas de compte a la clé '" + to_string(key) + "'.";
    cout << errorMessage << endl;
    return vector<string>{};    // sinon on return un vecteur vide
}

/**
 * Ajoute une victoire au joueur correspondant à la clé 'key'
 */
void DBManager::addWin(int key) {
    vector<string> accountData = this->getAccountFromKey(key);
    accountData.at(col::win) = to_string(stoi(accountData.at(col::win)) + 1);
    this->changeLineWithKey(key, vectToString(accountData));
}

/**
 * Ajoute une défaite au joueur correspondant à la clé 'key'
 */
void DBManager::addLoose(int key) {
    vector<string> accountData = this->getAccountFromKey(key);
    accountData.at(col::loose) = to_string(stoi(accountData.at(col::loose)) + 1);
    this->changeLineWithKey(key, vectToString(accountData));
}

/**
 * Ajoute l'ami ayant le clé 'friendKey' au joueur ayant la clé 'userKey'
 */
bool DBManager::addFriends(int userKey, int friendKey) {
    // si clé n'existe pas -> erreur
    if (friendKey > this->max_key)  return false;
    // si on veut s'ajouter soit meme en ami -> erreur
    if (userKey == friendKey) return false;

    vector<string> accountData = this->getAccountFromKey(userKey);
    // verifie que l'ami ne soit pas deja dans la liste
    FriendsParser parser{accountData[col::friendsKey]};
    vector<int> keys = parser.getFriendsKeyList();
    if (find(keys.begin(), keys.end(), friendKey) != keys.end())    // ils sont deja amis
        return false;
    
    // comme ils ne sont pas amis, on l'ajoute
    accountData.at(col::friendsKey) = accountData.at(col::friendsKey) + to_string(friendKey) + "/";
    this->changeLineWithKey(userKey, vectToString(accountData));
    return true;
}

string DBManager::getPseudo(int key) {
    return this->getAccountFromKey(key)[col::pseudo];
}

/**
 * @return string sous la forme <key1>/<key2>/<key3>
 */
string DBManager::getFriendsList(int key) {
    return this->getAccountFromKey(key)[col::friendsKey];
}

int DBManager::getNbWin(int key) {
    return stoi(this->getAccountFromKey(key)[col::win]);
}

int DBManager::getNbLoose(int key) {
    return stoi(this->getAccountFromKey(key)[col::win]);
}


/*******************************
 *                             *
 *          Server             *
 *                             *
 *******************************/

/**
 * Pour initialiser et lancer le serveur.
 */
void Server::Run(int port) { 
    // Configuration du master socket
    this->master_socket = createSocket();
    bind_socket(this->master_socket, port);
    listen_socket(master_socket, NB_CLIENTS_MAX);
    cout << "Server running on port " << port << endl;

    this->max_fd = master_socket; 

    fd_set readfds;
    while (true) {  // Boucle server
        this->prepareFDSet(&readfds);

        // select attend une activitée
        int nactivites = checked(select(max_fd + 1 , &readfds , NULL , NULL , NULL));
        this->handleSocketActivity(&readfds, nactivites);
    }
}

/**
 * Reinitialise notre read_set avec les sockets des clients (avec lesquelles on veut communiquer).
 */
void Server::prepareFDSet(fd_set *read_set) {
    FD_ZERO(read_set);
    FD_SET(this->master_socket, read_set);
    int nb_clients = clients.size();
    for (int i=0; i<nb_clients; i++) {
        shared_ptr<ClientUser> user = clients[i];
        FD_SET(user->getSocket(), read_set);
        this->max_fd = (user->getSocket() > max_fd) ? user->getSocket() : max_fd;
    }
}

/**
 * Analyse les differents fd qui veulent communiquer avec le server, et prends en charge la requete.
 */
void Server::handleSocketActivity(fd_set* read_set, int& nactivities) {
    if (nactivities <= 0) return;
    // si c'est le master socker qui a des données, c'est une nouvelle connection
    if (FD_ISSET(this->master_socket, read_set)) {
        this->addNewSocketConnection();
        nactivities--;
    }

    int nb_clients = this->clients.size() - 1;
    while (nactivities > 0 && nb_clients >= 0) {
        int sock = this->clients[nb_clients]->getSocket();

        // si le message vient de ce client
        if (FD_ISSET(sock, read_set)) {
            nactivities--;

            packet p_client;
            int bytes_received = receive_packet(sock, &p_client);
            // le client nous envoie une requète
            if (bytes_received > 0) {
                this->handleRequest(this->clients[nb_clients], p_client);
            }
            // le client s'est déconnecté
            else if (bytes_received == 0) 
                this->disconnectUser(nb_clients);
            else{ // si bytes_received < 0 -> server a crash 
                perror("Server::handleSocketActivity()");
                exit(EXIT_FAILURE);
            }
        }
        nb_clients--;
    }
}

/**
 * Lorsqu'on a une nouvelle connexion, on ajoute créer une instance ClientUser que l'on ajoute dans notre vector this->clients
 */
void Server::addNewSocketConnection() {
    struct sockaddr remote_host;
    unsigned addr_len = sizeof(&remote_host);

    shared_ptr<ClientUser> newClient = make_shared<ClientUser>(accept(master_socket, &remote_host, &addr_len));

    cout << "New connection - socket fd : " << newClient->getSocket() << endl;
    clients.push_back(newClient);
    // actualise le max_fd
    this->max_fd = (newClient->getSocket() > this->max_fd) ? newClient->getSocket() : this->max_fd;
}

/**
 * Déconnecte le client se trouvant a l'indice 'userNum' dans this->clients.
 */
void Server::disconnectUser(int userNum) {
    shared_ptr<ClientUser> user = this->clients[userNum];
    this->clients.erase(clients.begin() + userNum);
    // supprime notre objet client dans matchmaking, puis deconnecte notre user
    this->matchmaking.removeFromQueue(user->getKey());
    user->disconnect();
    assert(user.use_count() == 1);  // verifie que notre client n'est référencé nulle part ailleurs
    // actualise le max_fd
    this->max_fd = this->master_socket;
    for (auto user: this->clients) {
        if (user->getSocket() > this->max_fd)
            this->max_fd = user->getSocket();
    }
    cout << "Client déconnecté de clé: " << user->getKey() << ", et de socket: " << user->getSocket() << endl;
}

/**
 * La méthode qui interprète les requetes spécifique au jeu.
 */
void Server::handleRequest(shared_ptr<ClientUser> reqSender, packet p_client) {
    cout << "Requete recu de socket: " << reqSender->getSocket() << ", de clé: " << reqSender->getKey() << ", de type: ";
    switch(p_client.typeRequest) {
        case CREATIONACCOUNT: {
            cout << "CREATIONACCOUNT" << endl;
            ConnectionParser parser{p_client.request};
            // renvoie 0 si creation reussi, snn -1 au client
            if (this->createAccount(parser.getPseudo(), parser.getPassword()))
                p_client.request = to_string(VALIDREQUEST);
            else
                p_client.request = to_string(FAILEDREQUEST);
            send_packet(reqSender->getSocket(), &p_client);
            break;
        }
        case CONNECTION: {
            cout << "CONNECTION" << endl;
            ConnectionParser parser{p_client.request};
            int userKey = this->connection(parser.getPseudo(), parser.getPassword());
            reqSender->connection(userKey);
            p_client.request = to_string(userKey);
            send_packet(reqSender->getSocket(), &p_client);
            break;
        }
        case WAITINGBATTLE: {
            cout << "WAITINGBATTLE" << endl;
            int nbJoueur = stoi(p_client.request);
            if (nbJoueur == 2)
                this->matchmaking.addPlayer(2, reqSender);
            else if (nbJoueur == 4)
                this->matchmaking.addPlayer(4, reqSender);
            else
                cout << "erreur Requete WAITINBATTLE" << endl;
            this->matchmaking.updateAll();
            break;
        }
        case MOVE:{
            cout << "MOVE" << endl;
            // on fait que renvoie le coup recu aux autre joeuurs
            if (reqSender->isInGame())
                reqSender->getCurrentGame()->sendMove(p_client.request, reqSender);
            break;
        }
        case GETPSEUDO: {
            cout << "GETPSEUDO" << endl;
            int keyToSearch = stoi(p_client.request);
            packet p_response{VALIDREQUEST, this->db_manager.getPseudo(keyToSearch)};
            send_packet(reqSender->getSocket(), &p_response);
            break;
        }
        case GETFRIENDSLIST: {
            cout << "GETFRIENDSLISTS" << endl;
            packet p_response{VALIDREQUEST, this->db_manager.getFriendsList(reqSender->getKey())};
            send_packet(reqSender->getSocket(), &p_response);
            break;
        }
        case ADDFRIEND: {
            cout << "ADDFRIENDS" << endl;
            packet p_response;
            p_response.request = "";
            if (this->addFriend(reqSender->getKey(), p_client.request))
                p_response.typeRequest = VALIDREQUEST;
            else
                p_response.typeRequest = FAILEDREQUEST;
            send_packet(reqSender->getSocket(), &p_response);
            break;
        }
        case GAMEFINISH: { 
            cout << "GAMEFINISH" << endl;
            if (stoi(p_client.request) == 1)    // notre client a gagné
                this->db_manager.addWin(reqSender->getKey());
            else
                this->db_manager.addLoose(reqSender->getKey());
            // on actualise son status
            reqSender->gameStopped();
            break;
        }
        case GETRANKING: {
            cout << "GETRANKING" << endl;
            vector<string> ranking = this->getRanking();
            packet p{VALIDREQUEST, to_string(ranking.size())};
            send_packet(reqSender->getSocket(), &p);
            for (string &user: ranking) {
                p.request = user;
                send_packet(reqSender->getSocket(), &p);
            }
            break;
        }
        case DISCONNECTACCOUNT: {
            cout << "DISCONNECTACCOUNT" << endl;
            reqSender->disconnect();
            break;
        }
        case STOPCURRENTGAME: {
            cout << "STOP CURRENTGAME" << endl;
            if (reqSender->isInGame())
                CustomGame::deleteCustomGame(reqSender->getCurrentGame());
            break;
        }
        case GETFRIENDSRANKING: {
            cout << "GETFRIENDSRANKING" << endl;
            vector<string> ranking = this->getFriendsRanking(reqSender);
            packet p{VALIDREQUEST, to_string(ranking.size())};
            send_packet(reqSender->getSocket(), &p);
            for (string &user: ranking) {
                p.request = user;
                send_packet(reqSender->getSocket(), &p);
            }
            break;
        }
        case SAVECURRENTGAME: {
            cout << "SAVECURRENTGAME" << endl;
            if (reqSender->isInGame()) {
                reqSender->getCurrentGame()->saveGame();
                CustomGame::deleteCustomGame(reqSender->getCurrentGame(), true);
            }
            break;
        }
        case GETSAVEDGAMES: {
            cout << "GETSAVEDGAMES" << endl;
            vector<string> gamesPlayedByUser = reqSender->getGamesSaved();
            // envoie le nombre de game:
            packet p{GETSAVEDGAMES, to_string(gamesPlayedByUser.size())};
            send_packet(reqSender->getSocket(), &p);
            // maintenant on envoie succesivement chaque partie
            for (string &s: gamesPlayedByUser) {
                p.request = s;
                send_packet(reqSender->getSocket(), &p);
            }
            break;
        }
        case RESUMESAVEDGAME: {
            cout << "RESUMESAVEDGAME" << endl;
            this->resumeGameSaved(reqSender, p_client.request);
            break;
        }
        case GETGAMEREQUEST: {
            cout << "GETGAMEREQUEST" << endl;
            vector<shared_ptr<CustomGame>> myRequest = reqSender->getGameRequest();
            packet p{GETGAMEREQUEST, to_string(myRequest.size())};
            send_packet(reqSender->getSocket(), &p);
            for (auto &game: myRequest) {
                p.request = to_string(game->getHost()->getKey());
                send_packet(reqSender->getSocket(), &p);
            }
            break;
        }
        case JOINGAME: {
            cout << "JOINGAME" << endl;
            bool gameFound=false;
            for (auto game: reqSender->getGameRequest()) {
                // si c'est la bonne game, je la rejoins
                if (game->getHost()->getKey() == stoi(p_client.request)) {
                    gameFound = true;
                    reqSender->joinGame(game);
                }
            }
            // si la partie n'existe plus, on le dit a l'user
            if (! gameFound) {
                packet p{FAILEDREQUEST};
                send_packet(reqSender->getSocket(), &p);
            }
            break;
        }
        case ASKFRIENDTOPLAY: {
            cout << "ASKFRIENDTOPLAY" << endl;
            int otherPlayerKey = stoi(p_client.request);
            this->askPlayerToPlay(reqSender, otherPlayerKey);
            break;
        }
        case STARTCHAT: {
            cout << "STARTCHAT" << endl;
            int friendToChat = stoi(p_client.request);
            // cas 1: l'ami n'est pas connécté
            if (! this->isConnected(friendToChat)) {
                cout << "cas 1" << endl;
                packet p{-2};
                send_packet(reqSender->getSocket(), &p);
            }
            // cas 2: l'ami est en partie
            else if (this->getClientUser(friendToChat)->isInGame()) {
                cout << "cas 2" << endl;
                packet p{-1};
                send_packet(reqSender->getSocket(), &p);
            }
            // cas 3: on peut rejoindre le chat
            else {
                cout << "cas 3" << endl;
                packet p{VALIDREQUEST};
                send_packet(reqSender->getSocket(), &p);
                reqSender->setChattingWith(friendToChat);
            }
            break;
        }
        case CHAT_MESSAGE: {
            cout << "CHAT_MESSAGE" << endl;
            int friendToChat = reqSender->getChattingWith();
            // cas 1: amis n'est plus connecté
            if (! this->isConnected(friendToChat)) {
                packet p{FAILEDREQUEST};
                send_packet(reqSender->getSocket(), &p);
            }
            // cas 2: ami est connécté mais plus dans le chat ou ami est en chat, mais avec nous
            else if (this->getClientUser(friendToChat)->getChattingWith() == -1 || \
                     this->getClientUser(friendToChat)->getChattingWith() != reqSender->getKey()) {
                packet p{FAILEDREQUEST};
                send_packet(reqSender->getSocket(), &p);
            }
            // cas 3: on envoie le message au 2 participants
            else {
                send_packet(reqSender->getSocket(), &p_client);
                cout << "Jrenvoie a moi ayant le socket: " << reqSender->getSocket() << endl;
                send_packet(this->getClientUser(friendToChat)->getSocket(), &p_client);
                cout << "jenvoie a mon ami qui a cle : " << friendToChat << " - et lle socket : " << this->getClientUser(friendToChat)->getSocket() << endl;
            }
            break;
        }
        case ENDCHAT: {
            cout << "ENDCHAT" << endl;
            reqSender->stopChat();
            break;
        }
        case CANCELMATCHMAKING:{
            cout<<"CANCELMATCHMAKING"<<endl;
            this->matchmaking.removeFromQueue(reqSender->getKey());
            break;
        }
        default:
            cout << "Requête inconnue \n";
            break;
    }
}

/**
 * Lorsqu'un client veut reprendre une partie sauvegardée, on crée une instance CustomGame, le serveur met 
 * host->currentGame à la nouvelle partie puis on invite les autres joueurs.
 * @param host le client qui veut reprendre la partie
 * @param filename le nom de fichier qui contient la partie sauvegardée
 */
void Server::resumeGameSaved(shared_ptr<ClientUser> host, string filename) {
    GameSavedParser parser{filename};
    vector<int> keys = parser.getPlayersKey();
    bool allPlayerReady = true;
    vector<shared_ptr<ClientUser>> players;
    for (auto &key: keys) {
        // si le joueur est en ligne et qu'il n'est pas en game
        if (this->isConnected(key)  && ( !this->getClientUser(key)->isInGame()))
            players.push_back(this->getClientUser(key));
        else {
            allPlayerReady = false;
            break;
        }
    }
    if (! allPlayerReady) { // dit a l'host que la partie ne peut pas commencer
        packet p{FAILEDREQUEST};
        send_packet(host->getSocket(), &p);
        return;
    }
    shared_ptr<CustomGame> game = CustomGame::createCustomGame(players, host);
    game->setSavedGameFilename(filename);
    for (auto &user: players) {
        user->addGameRequest(game);
    }
    // je rejoins ma propre partie
    host->joinGame(game);
}

/**
 * On invite le joueur ayant la clé 'playerKey' a jouer + change host->currentGame avec la GameCustom correspondant.
 * Si l'autre joueur n'est pas invitable, on envoie une erreur a notre host
 */
void Server::askPlayerToPlay(shared_ptr<ClientUser> host, int playerKey) {
    // si autre joueur pas en ligne ou en en pleine partie
    if (!(this->isConnected(playerKey)) || ((this->isConnected(playerKey)) && (this->getClientUser(playerKey)->isInGame()))) {
        packet p{FAILEDREQUEST};
        send_packet(host->getSocket(), &p);
        return;
    }
    vector<shared_ptr<ClientUser>> players{host};
    players.push_back(this->getClientUser(playerKey));

    shared_ptr<CustomGame> game = CustomGame::createCustomGame(players, host);
    for (auto &user: players) {
        user->addGameRequest(game);
    }
    // je rejoins ma propre partie
    host->joinGame(game);
}

/**
 * Verifie si le pseudo et le mot de passe sont valide, ou que le client n'est pas deja connecté au serveur.
 * @return la clé correspondant au pseudo si le mot de passe est valide, sinon -1.
 */
int Server::connection(string pseudo, string mdp) {
    vector<string> acc = this->db_manager.getAccountFromPseudo(pseudo);
    
    // si pseudo n'existe pas
    if (acc.size() == 0) return -1;

    // verifie que notre user n'est pas deja connecté
    if (this->isConnected(stoi(acc[DBManager::key]))) return -1;

    // si le mot de passe est valide
    if (acc[DBManager::password] == mdp) {
        return stoi(acc[DBManager::key]);
    }
    else{
        return -1;
    }
}

/**
 * @return true si le compte a été créer dans la base de donnée, sinon false
 */
bool Server::createAccount(string pseudo, string mdp) {
    return this->db_manager.addAccount(pseudo, mdp);
}

/**
 * Verifie si le client ayant la clé 'key' est connecté.
 */
bool Server::isConnected(int key) {
    for (auto &user: this->clients) {
        if (key == user->getKey())
            return true;
    }
    return false;
}

/**
 * Ajoute l'ami ayant le pseudo 'friendPseudo' a notre joueur ayant la clé 'userKey'
 * @return true si l'ami a été ajouté sinon false
 */
bool Server::addFriend(int userKey, string friendPseudo) {
    vector<string> acc = this->db_manager.getAccountFromPseudo(friendPseudo);
    // si pseudo n'existe pas
    if (acc.size() == 0) {return false;}

    // si ami existe, on essaie de l'ajouté
    return this->db_manager.addFriends(userKey, stoi(acc[DBManager::col::key]));
}

/**
 * Créer un vecteur trié par nombre de victoire de tous les joueurs.
 * @return un vecteur de string (sous la forme: <pseudo>,<win>,<loose>), de taille 10 maximum
 */
vector<string> Server::getRanking() {
    vector<string> toReturn;
    int nb_account = this->db_manager.getMaxKey();
    vector<string> currentAccount;
    for (int key=1; key<=nb_account; key++) {
        currentAccount = db_manager.getAccountFromKey(key);
        string data = currentAccount[DBManager::col::pseudo] + "," + currentAccount[DBManager::col::win] + "," + currentAccount[DBManager::col::loose];
        toReturn.push_back(data);
        currentAccount.clear();
    }
    sort(toReturn.begin(), toReturn.end(), compareForRanking);
    // supprimer les element apres 10 s'il y en a 
    if (toReturn.size() > 10)
        toReturn.erase(toReturn.begin()+10, toReturn.end());
    return toReturn;
}

/**
 * Créer un vecteur trié par nombre de victoire de tous les amis de 'user'.
 * @return un vecteur de string (sous la forme: <pseudo>,<win>,<loose>)
 */
vector<string> Server::getFriendsRanking(shared_ptr<ClientUser> user) {
    vector<string> toReturn;
    FriendsParser parser {this->db_manager.getAccountFromKey(user->getKey())[DBManager::col::friendsKey]};
    vector<int> friendsKey = parser.getFriendsKeyList();
    vector<string> friendData;
    for (int &key: friendsKey) {
        friendData = this->db_manager.getAccountFromKey(key);
        string data = friendData[DBManager::col::pseudo] + "," + friendData[DBManager::col::win] + "," + friendData[DBManager::col::loose];
        toReturn.push_back(data);
        friendData.clear();
    }
    // ensuite je m'ajoute moi
    friendData = this->db_manager.getAccountFromKey(user->getKey());
    string data = friendData[DBManager::col::pseudo] + "," + friendData[DBManager::col::win] + "," + friendData[DBManager::col::loose];
    toReturn.push_back(data);
    // on trie en fonction du nombre de victoire
    sort(toReturn.begin(), toReturn.end(), compareForRanking);
    return toReturn;
}

/**
 * @return le client ayant la clé 'key' dans la base de donnée
 */
shared_ptr<ClientUser> Server::getClientUser(int key) {
    assert(this->isConnected(key));
    for (auto &user: this->clients) {
        if (key == user->getKey())
            return user;
    }
    return nullptr;
}
