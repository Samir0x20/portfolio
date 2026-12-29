#ifndef MENUWINDOW_H
#define MENUWINDOW_H

#include <QDialog>
#include <QListWidget>
#include <QDesktopServices> // Lien URL
#include <string.h>
#include <ctime>
#include <memory>
#include <pthread.h>

#include "../client/client.hpp"
#include "../client/menu_connection.hpp"
#include "../client/friendslist_menu.hpp"
#include "constante.h"
#include "observer.hpp"
#include "abstractwindow.h"
#include "../client/ranking_menu.hpp"
#include "../client/join_game_menu.hpp"
#include "../client/resume_game_menu.hpp"
#include "../client/main_menu.hpp"
#include "../common/common.hpp"

namespace Ui
{
    class menuWindow;
}

// Menu principal
class menuWindow : public QDialog, public AbstractWindow
{
    Q_OBJECT
    std::shared_ptr<Client> client;
    pthread_t chat;
    pthread_t GameWithFriend;
    pthread_t resumeGameThread;
    int socket;
    int friendKey;
    std::string savedGameFilename;

public:
    explicit menuWindow(std::shared_ptr<Client> client, QWidget *parent = nullptr);
    ~menuWindow();
    void show_screen(int to_load);
    void change_screen(int screen);
    void initMenu();

private:
    // Variable
    Ui::menuWindow *ui;
    int actual_page = MAIN_MENU;
    std::unique_ptr<FriendsListMenu> friendsListMenu;
    std::unique_ptr<RankingMenu> rankingMenu;
    std::unique_ptr<JoinGameMenu> joinGameMenu;
    std::unique_ptr<ResumeGameMenu> resumeGameMenu;

    // Methode
    void disconnect();
    void update_friend_list();
    void add_friend();
    void updateRanking(int to_update);
    void updateJoinGameMenu();
    void loadSavedGame();
    int stringToInt(std::string);
    menuWindow *getSelf() override { return this; }
    static void *chatroom(void *menu_ptr);
    static void *waitingForFriend(void *menu);
    static void *waitingForResumeGame(void *menu);
    void startPlaying(packet p);

    // getter
    QListWidget *getListWidgetChat();
    int *getSocket() { return &socket; }
    int getFriendkey() { return friendKey; }

private slots:
    // Nos slots pour gerer les boutons et evenement
    void playGameScreen();
    void matchmaking_1v1();
    void matchmaking_2v2();
    void returnMenu();
    void friendManagementScreen();
    void friendManAddScreen();
    void friendManPseudoScreen();
    void friendListScreen();
    void playWithFriend();
    void returnFl();
    void ranking();
    void rankingFr();
    void rankingGlob();
    void returnFr();
    void deco();
    void gotToJoinMenu();
    void resume();
    void resumeGame();
    void joinGame();
    void joinActualize();
    void chatWihtFriend();
    void sendMessage();
    void returnFromChat();
    void rule();
    void video();
    void returnFromFriend();
    void returnFromResume();
};

#endif // MENUWINDOW_H
