#ifndef GAME_H
#define GAME_H

#include <QMainWindow>
#include <QSharedPointer>
#include <QDebug>
#include <QGridLayout>
#include <QPushButton>
#include <QSignalMapper>
#include <QDialog>
#include <QLabel>
#include <QVector>
#include <QSplashScreen>
#include <string>
#include <vector>

#include "constante.h"
#include "abstractwindow.h"
#include "../client/board.hpp"
#include "../client/board_controller.hpp"
#include "../client/player.hpp"
#include "../client/client.hpp"
#include "../common/socketlib.hpp"
#include "../common/common.hpp"


namespace Ui {
class gameWindow;
}

class gameWindow : public QDialog, public AbstractWindow
{
    Q_OBJECT

private:
    //classe objet
    Ui::gameWindow *ui;
    std::shared_ptr<Client> client;    
    QSignalMapper* mapper;  
    std::shared_ptr<Board> board;
    BoardController boardController;
    QPushButton *button_save;
    QPushButton *button_forfeit;
    QLabel *label_letters;
    QLabel *label_numbers;

    //int
    int myOrder;
    int nb_players;
    int accKey;
    int socket;
    int sizeMove=0;
    int nb_wall = 20;
    int currentOrder;

    //vecteur
    std::vector<int> keys;
    std::vector<std::shared_ptr<Player>> players; 
    QVector<QVector<QPushButton*>> buttons;
    QVector<QLabel*> labels;

    //string
    std::string stringMove;
    const QString letters = "abcdefghijklmnopq";

    //bool
    bool searching= false;

    //thread
    pthread_t thread_recv;
    pthread_t thread_search;

public:
    explicit gameWindow(std::shared_ptr<Client> client, QWidget *parent = nullptr);
    ~gameWindow();

    //init
    void initWindow();
    void init_game(GameData gameData);
    void initPlayers();
    void initPawn();

    //display
    void updateButtons() const ;
    void updateLabels() ;

    //getter
    gameWindow* getSelf() override{return this;}
    int* getSocket(){return &socket;}
    int getmyOrder(){return myOrder;}
    std::shared_ptr<Board> getBoard_1(){return board;}
    int getnb_player(){return nb_players;}
    int getcurrentOrder(){return currentOrder;}
    BoardController getBoardController(){return boardController;}
    std::vector<std::shared_ptr<Player>> getPlayers(){return players;}
    QVector<QLabel*> getLabels(){return labels;}
    bool getSeaching(){return searching;}

    //setter
    void setcurrentOrder(int newCurrentOrder){currentOrder = newCurrentOrder;}
    void setSearching(bool newSearching){ searching = newSearching;}
    void setKeys(std::vector<int> newKeys){keys = newKeys;}

    //others
    void delete_buttons();
    bool isCasePawn(std::string move);
    static void *searchOpponent(void *game);
    void playAllMoves(std::vector<std::string>);
    static void *play_game(void *socket_ptr);
    void tellServerGameFinish(int winner);
    void returnToMenu();
    void startGame();

//Methodes connectées aux buttons
private slots:
    void buttonMove(QString move);
    void saveGame();
    void leaveGame();
    void cancelSearch();
    void leaveWinnerWindow();

};
#endif // GAME_H
