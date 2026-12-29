#ifndef GAME_HPP
#define GAME_HPP

#include "board_view.hpp"
#include "board.hpp"
#include "board_controller.hpp"
#include "player.hpp"

#include <vector>
#include <string>


/**
 * La classe Game gère la gestion globale de la partie.
 * Cette classe n'est utilisée que dans la version terminale
 */
class Game { 
    const long unsigned int nb_players;
    int accKey;
    std::shared_ptr<Board> board;
    BoardController boardController;
    BoardView boardView;
    std::vector<std::shared_ptr<Player>> players;
    const int sock;
    int myOrder;
    int currentOrder;

    public: 
        Game(int sock, int myKey, std::vector<int> keys);
        void playGame();
        void saveGame();
        void tellServerGameFinish(int winner);
        void playAllMoves(std::vector<std::string> moves);
        void cancelGame();   
        bool waitOtherPlayerInput(std::shared_ptr<Player> otherPlayer);
        std::string askAndCheckUserInput();
        
    private:
        void initPlayers(std::vector<int> keys);
        void initPawn();
        void clearTerminal();
        std::string askMove();
};

#endif
