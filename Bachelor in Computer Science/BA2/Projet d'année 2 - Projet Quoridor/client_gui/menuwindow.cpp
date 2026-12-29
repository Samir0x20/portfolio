#include <QFileInfo>
#include <QMessageBox>
#include <iostream>
#include <string>
#include <fstream>
#include <unistd.h>
#include <algorithm> // all_of, find()

#include "menuwindow.hpp"
#include "ui_menuwindow.h"
#include "../common/socketlib.hpp"
#include "../common/common.hpp"

using namespace std;

menuWindow::menuWindow(shared_ptr<Client> client, QWidget *parent) : QDialog(parent), AbstractWindow(this), client{client}, ui(new Ui::menuWindow), friendsListMenu{nullptr}, rankingMenu{nullptr}, joinGameMenu{nullptr}, resumeGameMenu{nullptr}
{
    ui->setupUi(this);
    ui->menuWidget->setCurrentIndex(actual_page);

    // Gestion des boutons des menus
    // Menu principal
    connect(ui->pushButton_play, SIGNAL(released()), this, SLOT(playGameScreen()));
    connect(ui->pushButton_join, SIGNAL(released()), this, SLOT(gotToJoinMenu()));
    connect(ui->pushButton_charger, SIGNAL(released()), this, SLOT(resume()));
    connect(ui->pushButton_friends, SIGNAL(released()), this, SLOT(friendManagementScreen()));
    connect(ui->pushButton_regle, SIGNAL(released()), this, SLOT(rule()));
    connect(ui->pushButton_disconnect, SIGNAL(released()), this, SLOT(deco()));

    // Selection des partis
    connect(ui->pushButton_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButton_oneVone, SIGNAL(released()), this, SLOT(matchmaking_1v1()));
    connect(ui->pushButton_twoVtwo, SIGNAL(released()), this, SLOT(matchmaking_2v2()));

    // Reprendre
    connect(ui->pushButton_charge_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButton_charge, SIGNAL(released()), this, SLOT(resumeGame()));

    // Rejoindre
    connect(ui->pushButton_actualize, SIGNAL(released()), this, SLOT(joinActualize()));
    connect(ui->pushButton_join_game, SIGNAL(released()), this, SLOT(joinGame()));
    connect(ui->pushButton_join_retour, SIGNAL(released()), this, SLOT(returnMenu()));

    // Amis
    connect(ui->pushButton_friend_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButton_add, SIGNAL(released()), this, SLOT(friendManAddScreen()));
    connect(ui->pushButton_friend_add, SIGNAL(released()), this, SLOT(friendManPseudoScreen()));
    connect(ui->pushButton_friend_list, SIGNAL(released()), this, SLOT(friendListScreen()));
    connect(ui->pushButton_friend_add_retour, SIGNAL(released()), this, SLOT(returnFl()));
    connect(ui->pushButton_fl_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButtonFriendListPLay, SIGNAL(released()), this, SLOT(playWithFriend()));
    connect(ui->pushButton_chat, SIGNAL(released()), this, SLOT(chatWihtFriend()));

    // Classement
    connect(ui->pushButton_ranking, SIGNAL(released()), this, SLOT(ranking()));
    connect(ui->pushButton_r_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButton_r_friends, SIGNAL(released()), this, SLOT(rankingFr()));
    connect(ui->pushButton_r_glob, SIGNAL(released()), this, SLOT(rankingGlob()));
    connect(ui->pushButton_rf_retour, SIGNAL(released()), this, SLOT(returnFr()));

    // Chat
    connect(ui->pushButtonChatRetour, SIGNAL(released()), this, SLOT(returnFromChat()));
    connect(ui->pushButtonSend, SIGNAL(released()), this, SLOT(sendMessage()));

    // Regle
    connect(ui->pushButton_video, SIGNAL(released()), this, SLOT(video()));
    connect(ui->pushButton_regle_retour, SIGNAL(released()), this, SLOT(returnMenu()));

    // Bloque l'edition des tableaux
    ui->tableRank->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->table_charge->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->table_friend->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->table_join->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->plainTextEdit_regle->setReadOnly(true);
}

menuWindow::~menuWindow()
{
    delete ui;
}

// Methode ----------------------------------------------------------------------------------

// Gere le changement des ecrans
void menuWindow::show_screen(int to_load)
{

    actual_page = to_load;
    ui->menuWidget->setCurrentIndex(actual_page);
}

// Gere l'ajout des amis
void menuWindow::add_friend()
{

    QString recieved = ui->friend_to_add->text();
    friendsListMenu->updateAll();
    if (friendsListMenu->addFriend(recieved.toUtf8().constData()))
    {
        QMessageBox::information(this, QString("Information"), QString("Ami ajoute avec succes"));
    }
    else
    {
        QMessageBox::warning(this, QString("Information"), QString("Ajout d'ami impossible, veuillez réessayer"));
    }
}

// Gere la liste d'amis pour l'update et l'afficher
void menuWindow::update_friend_list()
{

    ui->table_friend->clearContents();
    friendsListMenu->updateAll();
    vector<string> friend_name = friendsListMenu->getFriendsPseudo();
    int i = 0;
    for (string name : friend_name)
    {
        char *tmp_char = &name[0];
        ui->table_friend->setItem(i, 0, new QTableWidgetItem(QString(tmp_char)));
        ++i;
    }
}

// Gere le classement
void menuWindow::updateRanking(int to_update)
{

    ui->tableRank->clearContents();
    // 0 = Amis et 1 = Globals
    if (to_update == 0)
    {
        rankingMenu->updateFriendsRanking();
    }
    else
    {
        rankingMenu->updateGlobalRanking();
    }
    int i = 0;
    vector<string> ranking = rankingMenu->getRanking();
    for (string line : ranking) // Init du tableau
    {
        CSVParser parser{line};
        vector<string> line_parsed = parser.getVectorWords();
        char *name = &(line_parsed[0])[0];
        char *win = &(line_parsed[1])[0];
        char *lose = &(line_parsed[2])[0];
        ui->tableRank->setItem(i, 0, new QTableWidgetItem(QString(name)));
        ui->tableRank->setItem(i, 1, new QTableWidgetItem(QString(win)));
        ui->tableRank->setItem(i, 2, new QTableWidgetItem(QString(lose)));
        ++i;
    }
}

// Gere la gestion pour rejoindre les parties
void menuWindow::updateJoinGameMenu()
{

    this->joinGameMenu->update();
    ui->table_join->clearContents();
    int i = 0;
    for (string pseudo : this->joinGameMenu->getPseudoOfMyRequests())
    {
        char *tmp_char = &pseudo[0];
        ui->table_join->setItem(i, 0, new QTableWidgetItem(QString(tmp_char)));
        ++i;
    }
}

// Gestion pour reprendre les parties
void menuWindow::loadSavedGame()
{

    this->resumeGameMenu->update();
    ui->table_charge->clearContents();
    int i = 0;
    for (string &game : this->resumeGameMenu->getSavedGamesToDisplay())
    {
        char *tmp_char = &game[0];
        ui->table_charge->setItem(i, 0, new QTableWidgetItem(QString(tmp_char)));
        i++;
    }
}

// Initialise tous les pointeur pour la gestion des differents options
void menuWindow::initMenu()
{
    int id = client->getKey();
    socket = client->getClient_socket();
    this->friendsListMenu = unique_ptr<FriendsListMenu>(new FriendsListMenu(socket, id));
    this->rankingMenu = unique_ptr<RankingMenu>(new RankingMenu(socket));
    this->joinGameMenu = unique_ptr<JoinGameMenu>(new JoinGameMenu(socket, id));
    this->resumeGameMenu = unique_ptr<ResumeGameMenu>(new ResumeGameMenu(socket, id));
}

int menuWindow::stringToInt(string s)
{
    // Credit: stackoverflow
    if (!s.empty() && all_of(s.begin(), s.end(), ::isdigit))
        return stoi(s);
    else
        return -1;
}

// "Delete" les pointeur pour eviter des erreurs de memoires
void menuWindow::disconnect()
{

    MainMenu::sendDisconnectRequest(client->getClient_socket());
    this->client->setKey(-1);
    this->friendsListMenu.reset();
    this->rankingMenu.reset();
    this->resumeGameMenu.reset();
}

// Slots----------------------------------------------------------------------------------

void menuWindow::playGameScreen()
{
    show_screen(PLAY);
}

void menuWindow::matchmaking_1v1()
{
    qDebug("Matchmaking 1v1");
    this->notifyObservers(WINDOW_GAME, GameData{GameData::GameMode::matchmaking1vs1});
    show_screen(MAIN_MENU);
}

void menuWindow::matchmaking_2v2()
{
    qDebug("Matchmaking 2v2");
    this->notifyObservers(WINDOW_GAME, GameData{GameData::GameMode::matchmaking2vs2});
    show_screen(MAIN_MENU);
}

void menuWindow::friendManagementScreen()
{
    show_screen(FRIENDS);
}

void menuWindow::friendManAddScreen()
{
    show_screen(FRIENDS_ADD);
}

void menuWindow::friendListScreen()
{
    update_friend_list();
    show_screen(FRIEND_LIST);
}

void menuWindow::returnFl()
{
    show_screen(FRIENDS);
}

void menuWindow::friendManPseudoScreen()
{
    add_friend();
}

void menuWindow::ranking()
{
    show_screen(RANKING);
}

void menuWindow::rankingFr()
{
    updateRanking(0);
    show_screen(RANKING_LIST);
}

void menuWindow::rankingGlob()
{
    updateRanking(1);
    show_screen(RANKING_LIST);
}

void menuWindow::returnFr()
{
    show_screen(RANKING);
}

void menuWindow::resume()
{
    loadSavedGame();
    show_screen(CHARGER);
}

void menuWindow::gotToJoinMenu()
{
    updateJoinGameMenu();
    show_screen(JOIN);
}

void menuWindow::joinActualize()
{
    updateJoinGameMenu();
}

void menuWindow::deco()
{
    disconnect();
    notifyObservers(WINDOW_CONNECT);
}

void menuWindow::rule()
{
    show_screen(RULE);
}

void menuWindow::returnMenu()
{
    show_screen(MAIN_MENU);
}

void menuWindow::video()
{
    QDesktopServices::openUrl(QUrl("https://www.youtube.com/watch?v=5GZZsemSmHo", QUrl::TolerantMode));
}

// Gere le lancement lorsqu'on veut relancer une partie
void menuWindow::resumeGame()
{

    unsigned int filenameIndex = stringToInt(ui->lineEdit_charge->text().toStdString());
    // verifie que notre index est valide
    if ((0 < filenameIndex) && (filenameIndex <= this->resumeGameMenu->getSavedGamesFilename().size()))
    {
        ui->labelResumeGame->setText("En attente de l'adversaire.");
        this->savedGameFilename = this->resumeGameMenu->getSavedGamesFilename().at(filenameIndex - 1);
        ui->pushButton_charge->disconnect();
        ui->pushButton_charge_retour->disconnect();
        connect(ui->pushButton_charge_retour, SIGNAL(released()), this, SLOT(returnFromResume()));
        pthread_create(&resumeGameThread, NULL, menuWindow::waitingForResumeGame, this);
    }
    else
    {
        QMessageBox::information(this, QString("Erreur"), QString("Input n'est pas valide"));
        return;
    }
}

// Gestion dans le cas ou le joueur veut rejoindre une partie
void menuWindow::joinGame()
{

    unsigned int gameToJoinIndex = stringToInt(ui->lineEdit_to_join->text().toStdString());
    int idToJoin;
    // verifie que notre index est valide
    if ((0 < gameToJoinIndex) && (gameToJoinIndex <= this->joinGameMenu->getMyRequests().size()))
    {
        idToJoin = this->joinGameMenu->getMyRequests().at(gameToJoinIndex - 1);

    }
    else
    {
        QMessageBox::information(this, QString("Erreur"), QString("Input n'est pas valide"));
        return;
    }
    packet p{JOINGAME, to_string(idToJoin)};
    send_packet(this->client->getClient_socket(), &p);
    receive_packet(this->client->getClient_socket(), &p);
    if (p.typeRequest == FAILEDREQUEST)
    {
        QMessageBox::information(this, QString("Erreur"), QString("La partie demandé n'existe plus."));
        return;
    }
    FriendsParser parser{p.request};
    GameData gameData{GameData::GameMode::playWithFriend};
    gameData.players = parser.getFriendsKeyList();
    // si on est la c'est que les autre joueurs nous ont rejoint
    if (p.typeRequest == RESUMESAVEDGAME)
    {
        gameData.gameMode = GameData::GameMode::resumeGame;
        receive_packet(this->client->getClient_socket(), &p);
        int nb_move = stoi(p.request);
        vector<string> savedMoves;
        for (int i = 0; i < nb_move; i++)
        {
            receive_packet(this->client->getClient_socket(), &p);
            savedMoves.push_back(p.request);
        }
        gameData.moves = savedMoves;
    }
    this->notifyObservers(WINDOW_GAME, gameData);
}

// Gestion dans le cas ou le joueur veut rejoindre un ami
void menuWindow::playWithFriend()
{

    string pseudoToJoin = ui->lineEditFriendPseudo->text().toStdString();
    vector<string> myFriends = this->friendsListMenu->getFriendsPseudo();
    vector<string>::iterator it = std::find(myFriends.begin(), myFriends.end(), pseudoToJoin);
    // verifie que notre pseudo est valide, si oui stocke son indice dans friendIndex
    if (it != myFriends.end())
    {
        int friendIndex = distance(myFriends.begin(), it);
        friendKey = this->friendsListMenu->getFriendsKey().at(friendIndex);
        ui->labelErrorFriends->setText("En attente de l'adversaire.");
        ui->pushButton_fl_retour->disconnect();
        ui->pushButton_chat->disconnect();
        ui->pushButtonFriendListPLay->disconnect();
        connect(ui->pushButton_fl_retour, SIGNAL(released()), this, SLOT(returnFromFriend()));
        pthread_create(&GameWithFriend, NULL, menuWindow::waitingForFriend, this);
    }
    else
    {
        QMessageBox::information(this, QString("Erreur"), QString("Input n'est pas valide"));
        return;
    }
}

void menuWindow::startPlaying(packet p)
{
    ui->labelErrorFriends->setText("");
    ui->pushButton_fl_retour->disconnect();
    connect(ui->pushButton_fl_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButton_chat, SIGNAL(released()), this, SLOT(chatWihtFriend()));
    connect(ui->pushButtonFriendListPLay, SIGNAL(released()), this, SLOT(playWithFriend()));
    FriendsParser parser{p.request};
    GameData gameData{GameData::GameMode::playWithFriend};
    gameData.players = parser.getFriendsKeyList();
    notifyObservers(WINDOW_GAME, gameData);
}


void menuWindow::returnFromFriend()
{
    pthread_cancel(GameWithFriend);
    packet p{STOPCURRENTGAME};
    send_packet(client->getClient_socket(), &p);
    receive_packet(client->getClient_socket(), &p);
    ui->labelErrorFriends->setText("");
    ui->pushButton_fl_retour->disconnect();
    connect(ui->pushButton_fl_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButton_chat, SIGNAL(released()), this, SLOT(chatWihtFriend()));
    connect(ui->pushButtonFriendListPLay, SIGNAL(released()), this, SLOT(playWithFriend()));
    show_screen(MAIN_MENU);
}

void menuWindow::returnFromResume()
{
    pthread_cancel(resumeGameThread);
    packet p{STOPCURRENTGAME};
    send_packet(client->getClient_socket(), &p);
    receive_packet(client->getClient_socket(), &p);
    ui->pushButton_charge_retour->disconnect();
    connect(ui->pushButton_charge_retour, SIGNAL(released()), this, SLOT(returnMenu()));
    connect(ui->pushButton_charge, SIGNAL(released()), this, SLOT(resumeGame()));
    ui->labelResumeGame->setText("");
    show_screen(MAIN_MENU);
}

void menuWindow::returnFromChat()
{
    pthread_cancel(chat);
    ui->listWidgetChat->clear();
    ui->labelErrorFriends->clear();
    packet p{ENDCHAT};
    send_packet(socket, &p);
    show_screen(FRIEND_LIST);
}

// Gestion du chat en genereal
void menuWindow::sendMessage()
{

    QString message = QString::fromStdString(client->getPseudo()) + " : " + (ui->lineEditChat->text());
    if (message == QString(""))
    {
        QMessageBox::warning(this, QString("Information"), QString("Vous n'avez rien écrit"));
    }
    else
    {
        packet p{CHAT_MESSAGE, message.toStdString()};
        send_packet(client->getClient_socket(), &p);
    }
}

// Gestion du chatroom
void *menuWindow::chatroom(void *menu_ptr)
{

    menuWindow *menu = (menuWindow *)menu_ptr;
    while (true)
    {
        packet messageRecv;
        receive_packet(*(menu->getSocket()), &messageRecv);
        if (messageRecv.typeRequest == FAILEDREQUEST)
        {
            // QMessageBox::information(menu, QString("Erreur"), QString("L'autre personne n'est pas encore connecté au chat."));
            string disconnectMessage = "L'autre personne n'est pas encore connecté au chat.";
            menu->ui->listWidgetChat->addItem(QString::fromStdString(disconnectMessage));
        }
        else
            menu->ui->listWidgetChat->addItem(QString::fromStdString(messageRecv.request));
    }
    return NULL;
}

// Gestion du chat en lien avec le serveur
void menuWindow::chatWihtFriend()
{

    string pseudoToJoin = ui->lineEditFriendPseudo->text().toStdString();
    vector<string> myFriends = this->friendsListMenu->getFriendsPseudo();
    vector<string>::iterator it = std::find(myFriends.begin(), myFriends.end(), pseudoToJoin);
    int friendKey;
    // verifie que notre pseudo est valide, si oui stocke son indice dans friendIndex
    if (it != myFriends.end())
    {
        int friendIndex = distance(myFriends.begin(), it);
        friendKey = this->friendsListMenu->getFriendsKey().at(friendIndex);
    }
    else
    {
        QMessageBox::information(this, QString("Erreur"), QString("Input n'est pas valide"));
        return;
    }
    string chat_friend = ui->lineEditFriendPseudo->text().toStdString();
    packet p{STARTCHAT, to_string(friendKey)};
    send_packet(client->getClient_socket(), &p);
    receive_packet(client->getClient_socket(), &p);
    if (p.typeRequest == -1)
    {
        QMessageBox::information(this, QString("Erreur"), QString("L'ami est en train de jouer."));
        return;
    }
    else if (p.typeRequest == -2)
    {
        QMessageBox::information(this, QString("Erreur"), QString("L'ami n'est pas connecté"));
        return;
    }
    else if (p.typeRequest == VALIDREQUEST)
    {
        pthread_create(&chat, NULL, menuWindow::chatroom, this);
        show_screen(CHAT);
    }
}

void *menuWindow::waitingForFriend(void *menu)
{
    menuWindow *menu1 = (menuWindow *)menu;
    packet p{ASKFRIENDTOPLAY, to_string(menu1->getFriendkey())};
    send_packet(menu1->client->getClient_socket(), &p);
    receive_packet(menu1->client->getClient_socket(), &p);
    if (p.typeRequest == FAILEDREQUEST)
    {
        menu1->ui->labelErrorFriends->setText("L'ami sélectionné n'est pas connecté \nou se trouve déjà dans une autre partie.");
        menu1->ui->pushButton_fl_retour->disconnect();
        connect(menu1->ui->pushButton_fl_retour, SIGNAL(released()), menu1, SLOT(returnMenu()));
        connect(menu1->ui->pushButton_chat, SIGNAL(released()), menu1, SLOT(chatWihtFriend()));
        connect(menu1->ui->pushButtonFriendListPLay, SIGNAL(released()), menu1, SLOT(playWithFriend()));
    }
    else
    {
        menu1->startPlaying(p);
    }
    return NULL;
}

void *menuWindow::waitingForResumeGame(void *menu)
{
    menuWindow *menu1 = (menuWindow *)menu;
    packet p{RESUMESAVEDGAME, menu1->savedGameFilename};
    send_packet(menu1->client->getClient_socket(), &p);
    receive_packet(menu1->client->getClient_socket(), &p);
    if (p.typeRequest == FAILEDREQUEST)
    {
        menu1->ui->labelResumeGame->setText("Un des joueurs est en pleine partie ou n'est pas connecté");
        menu1->ui->pushButton_charge_retour->disconnect();
        connect(menu1->ui->pushButton_charge_retour, SIGNAL(released()), menu1, SLOT(returnMenu()));
        connect(menu1->ui->pushButton_charge, SIGNAL(released()), menu1, SLOT(resumeGame()));
        return NULL;
    }
    // si on est la c'est que les autre joueurs nous ont rejoint
    FriendsParser parser{p.request};
    receive_packet(menu1->client->getClient_socket(), &p);
    int nb_move = stoi(p.request);
    vector<string> savedMoves;
    for (int i = 0; i < nb_move; i++)
    {
        receive_packet(menu1->client->getClient_socket(), &p);
        savedMoves.push_back(p.request);
    }
    GameData gameData{GameData::GameMode::resumeGame};
    gameData.players = parser.getFriendsKeyList();
    gameData.moves = savedMoves;
    menu1->notifyObservers(WINDOW_GAME, gameData);
    menu1->ui->pushButton_charge_retour->disconnect();
    connect(menu1->ui->pushButton_charge_retour, SIGNAL(released()), menu1, SLOT(returnMenu()));
    connect(menu1->ui->pushButton_charge, SIGNAL(released()), menu1, SLOT(resumeGame()));
    menu1->ui->labelResumeGame->setText("");
    return NULL;
}

QListWidget *menuWindow::getListWidgetChat() { return (ui->listWidgetChat); }
