#include "game.hpp"
#include "../common/socketlib.hpp"
#include "../common/common.hpp"

#include <unistd.h> // sleep()

#define nb_wall 20

using namespace std;

Game::Game(int sock, int myKey, std::vector<int> keys):   nb_players{keys.size()}, accKey{myKey}, board{make_shared<Board>(9)},
                                                          boardController{this->board}, boardView{board}, sock{sock}, currentOrder{0} {
    this->initPlayers(keys);
    this->initPawn();
}


/**
* Fonction qui permet au client de jouer au tour par tour avec les autres joueurs 
tant que la partie n'est pas terminée

- Dessine le plateau de jeu à chaque tour. 
- Lance les procédures de quitter une partie ou de sauvegarder la partie en cas d'input correspondant.
- Dans le cas contraire, envoie le coup encodé par le joueur au serveur.
- Attends le coup des autres joueurs si ce n'est pas au tour de client de jouer.
- Lance les procédures de vérification de victoire.
*/
void Game::playGame(){
    boardView.draw();
    int winner;
    while ((winner = board->checkWinner()) == -1) {
        this->clearTerminal();
        boardView.draw();
        if (this->currentOrder == myOrder) {   // A notre tour de jouer.
            string userInput = this->askAndCheckUserInput();
            if (userInput == "exit") {   // Si l'utilisateur écrit exit, il quitte la partie.
                this->cancelGame();
                return;
            }
            if (userInput == "save") {                 this->saveGame();

                               return;
            }
            // On effectue notre coup + on l'envoie
            boardController.makeMove(this->players[this->currentOrder], userInput);
            packet p{MOVE, userInput};
            send_packet(this->sock, &p);
        }
        else{
            // si un autre joueur annule la partie -> return
            if (! waitOtherPlayerInput(this->players[this->currentOrder])) return;
        }
        this->currentOrder = (this->currentOrder + 1) % this->nb_players;
    }
    this->tellServerGameFinish(winner);
}

/**
* Pour jouer tous les coups présents dans le vecteur moves, cette méthode est utilisé lorsque l'on reprend une partie sauvegardée.
*/
void Game::playAllMoves(vector<string> moves) {
    for (string move: moves) {
        boardController.makeMove(this->players[this->currentOrder], move);
        this->currentOrder = (this->currentOrder + 1) % this->nb_players;
    }
}



/**
 * Demande à l'utilisateur un move jusqu'a ce que celui-ci soit valide, ou que l'utilisateur entre 'exit' ou 'save'
 * @return Le string valide  que l'utilisateur a entrée, qui est soit un move soit un message pour arreter la partie
 */
string Game::askAndCheckUserInput() {
    string userInput;
    while (true) {
        userInput = this->askMove();
        // si on veut exit -> renvoie "exit"
        if (userInput == "exit")    
            break;
        
        if (userInput == "save")
            break;
        // si notre coup est valide -> renvoie le coup
        if (this->boardController.checkMove(this->players[myOrder], userInput))
            break;
        this->clearTerminal();
        this->boardView.draw();
        cout << "Mauvais coup." << endl;
    }
    return userInput;
}

/**
 * Demande le coup au joueur sans le verifié
 * @return l'input de l'utilistaur
 */
string Game::askMove() {
    string toReturn;
    cout << "Pour bouger votre pion (le pion [" << this->myOrder << "]): <lettre><nombre>" << endl;
    cout << "Pour placer un murs: <lettre><nombre> <lettre><nombre>" << endl;
    cout << "Ou écrivez 'exit', pour quittez la partie." << endl;
    cout << "Votre coup: ";
    ws(cin);
    getline(cin, toReturn);
    //cout << "toReturn: " << toReturn << endl;
    return toReturn;
}


/**
 * Attends l'input du joueur adverse, si c'est un move, on joue le coup sur le board
 * @return true si un coup a été joué, sinon false si l'autre joueur a quitté la partie.
 */
bool Game::waitOtherPlayerInput(shared_ptr<Player> otherPlayer) {
    cout << "C'est a " << otherPlayer->getPseudo() << " de jouer. "<< endl;
    packet move_opposant;
    receive_packet(this->sock, &move_opposant);
    if (move_opposant.typeRequest == STOPCURRENTGAME) {
        cout << "Partie annulé." << endl;
        sleep(2);
        return false;
    }
    if (move_opposant.typeRequest == SAVECURRENTGAME) {
        cout << "Partie sauvegardée." << endl;
        sleep(2);
        return false;
    }
    boardController.makeMove(otherPlayer, move_opposant.request);
    return true;
}

/**
* La méthode envoie au serveur la requête pour terminer la partie et envoie le vainqueur.
* Le paramètre est le numéro d'ordre du vainqueur.
*/
void Game::tellServerGameFinish(int winner) {
    packet end_game{GAMEFINISH};
    if (myOrder == winner) 
        end_game.request = to_string(1); // 1 -> j'ai gagné
    else 
        end_game.request = to_string(0); // 0 -> j'ai perdu
    send_packet(this->sock, &end_game);
    cout << "Le joueur " << this->players[winner]->getPseudo() << " a gagné." << endl;
    sleep(3);
}


/*
* La méthode initialise l'ensemble des joueurs de la partie à partir de leur clé d'utilisateur.
* Le paramètre est un vecteur l'ensemble des clés des joueurs. 
*/
void Game::initPlayers(vector<int> othersKey) {
    int order=0;
    for (auto &key: othersKey) {
        if(key == this->accKey){
            this->myOrder=order;
        }
        // on va demander le pseudo du joueur au server
        packet p{GETPSEUDO, to_string(key)};
        send_packet(this->sock, &p);
        receive_packet(this->sock, &p);
        this->players.push_back({make_shared<Player>(key, order, p.request, nb_wall/this->nb_players)});
        order++;
    }
}


/**
* Place les pions sur leur position initial sur le plateau et les assigne aux joueurs.
*/
void Game::initPawn() {
    vector<Point> pos_init_player = {{0,8},{16,8},{8,0},{8,16}};
    for (long unsigned int i = 0; i < this->nb_players; i++) {
        shared_ptr<Pawn> p = make_shared<Pawn>(players[i]->getPlayerOrder());
        players[i]->setPawn(p);
        this->board->putPawn(p, pos_init_player[i]);
    }
}


/**
* Envoie au serveur la requête pour annuler la partie en cours. 
*/
void Game::cancelGame() {
    packet cancelGame{STOPCURRENTGAME};
    send_packet(this->sock, &cancelGame);
    // confirmation que la partie a été arrete correctement
    receive_packet(this->sock, &cancelGame);
    cout << "Partie annulé" << endl;
    sleep(2);
}

/**
* Envoie au serveur la requête pour sauvegarder la partie
*/
void Game::saveGame() {
    packet p{SAVECURRENTGAME};
    send_packet(this->sock, &p);
    // confirmation que la partie a été arrete correctement
    receive_packet(this->sock, &p);
    cout << "Partie sauvegardée." << endl;
    sleep(2);
}
    
void Game::clearTerminal() {
    cout << "\x1B[2J\x1B[H";
}
