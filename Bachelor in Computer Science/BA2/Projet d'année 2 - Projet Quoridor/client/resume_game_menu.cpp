#include "resume_game_menu.hpp"
#include "../common/socketlib.hpp"
#include "game.hpp"
#include <iostream>
#include <unistd.h>

using namespace std;

/**
 * Run le menu ResumeGameMenu, dans le terminal
 */
void ResumeGameMenu::run() {
    int user_choice = -1;
    this->displaySavedGame();
    while(user_choice != options::exit) {
        this->displayOptions();
        user_choice = this->askInput(options::max_input);

        switch (user_choice){
            case options::resumeGameChoice: {
                int nb_game = this->savedGamesFilename.size();
                int indexFilename = this->askInput(nb_game) - 1;
                packet p{RESUMESAVEDGAME, this->savedGamesFilename[indexFilename]};
                send_packet(this->sock, &p);
                receive_packet(this->sock, &p);
                FriendsParser parser{p.request};
                if (p.typeRequest == FAILEDREQUEST){
                    cout << "Un des joueurs est en pleine partie ou n'est pas connecter" << endl;
                    break;
                }
                receive_packet(this->sock, &p);
                int nb_move = stoi(p.request);
                vector<string> savedMoves;
                for (int i=0; i<nb_move; i++) {
                    receive_packet(this->sock, &p);
                    savedMoves.push_back(p.request);
                }
                // creer instance game et la lance lorque les 2 joueurs veulent jouer
                Game game{this->sock, this->myKey, parser.getFriendsKeyList()};
                game.playAllMoves(savedMoves);
                game.playGame();
                this->clear(0);
                break;
            }
        }
    }
}

/**
 * Affiche les parties sauvegardées sur le terminale.
 */
void ResumeGameMenu::displaySavedGame() {
    clear(0);
    int counter = 1;
    for (string &game: this->savedGamesToDisplay) {
        cout << counter << ") " << game << endl;
        counter++;
    }
    cout << endl << endl;
}

/**
 * Affiche les options du menu dans le terminale.
 */
void ResumeGameMenu::displayOptions() {
    cout << "1. Reprendre une partie." << endl;
    cout << "2. Retour au menu." << endl;
}

/**
 * Actualise this->savedGamesFilename et this->savedGamesToDisplay aved les données du serveur
 */
void ResumeGameMenu::update() {
    this->savedGamesFilename.clear();
    this->savedGamesToDisplay.clear();
    packet p{GETSAVEDGAMES};
    send_packet(this->sock, &p);
    receive_packet(this->sock, &p);
    int nb_games_saved = stoi(p.request);
    for (int i=0; i<nb_games_saved; i++) {
        receive_packet(this->sock, &p);
        this->savedGamesFilename.push_back(p.request);
    }
    // maintenant on remplis notre savedGamesToDisplay sous la forme joueur1 vs joueur2 (vs joueur 3 vs joueur4)
    for (string &filename: this->savedGamesFilename) {
        GameSavedParser parser{filename};
        string gameToDisplay = "";
        for (int &key: parser.getPlayersKey()) {
            packet p{GETPSEUDO, to_string(key)};
            send_packet(this->sock, &p);
            receive_packet(this->sock, &p);
            // notre pseudo se trouve donc dans p.request
            gameToDisplay.append(p.request);
            gameToDisplay.append(" vs ");
        }
        // supprime le dernier ' vs ' (4 car taille de " vs ")
        gameToDisplay.erase(gameToDisplay.end()-4, gameToDisplay.end());
        this->savedGamesToDisplay.push_back(gameToDisplay);
    }
}
