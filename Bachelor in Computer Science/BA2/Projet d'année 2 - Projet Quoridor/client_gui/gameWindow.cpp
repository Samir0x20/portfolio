#include "gameWindow.h"
#include "ui_gameWindow.h"

#include <QMessageBox>

typedef void * (*THREADFUNCPTR)(void *);
using namespace std;

/************************
 *     Constructeur     *
 ************************/

gameWindow::gameWindow(shared_ptr<Client> client, QWidget *parent):    
    QDialog(parent),
    AbstractWindow(this),
    client(client),
    board(make_shared<Board>(9)),
    boardController(board),
    ui(new Ui::gameWindow)
{
    ui->setupUi(this);
    initWindow(); // creation des buttons et labels
}

/**********************
 *    Destructeurs    *
 **********************/
gameWindow::~gameWindow()
{
    delete_buttons();
    delete mapper;   
    delete label_letters;
    delete label_numbers;
    for(int i = 0; i < labels.size(); i++){
        delete labels[i];
    }
    delete ui;
}

void gameWindow::delete_buttons(){
    // supprime les buttons
    for(int i = 0; i < 17; i++){
        for(int j = 0; j < 17; j++){
            delete buttons[i][j];
        }
    }
    delete button_save;
    delete button_forfeit;
}


/*************************
 *    Initialisations    *
 *************************/

//crée les buttons avec leurs connections et crée les labels
void gameWindow::initWindow(){

    int x_button= 50;
    int y_button = 0;
    int y_label = 10;
    int x_label = 68;
    mapper = new QSignalMapper();
    connect(mapper, SIGNAL(mapped(QString)), this, SLOT(buttonMove(QString)));
    for(int i = 0; i<17; i++){
        buttons.push_back({});
        //creation pointer label
        label_numbers = new QLabel(ui->gameWindowList->widget(GAME));
        label_letters = new QLabel(ui->gameWindowList->widget(GAME));
        //fix le text du label
        label_numbers->setText(QString::number(i+1));
        label_letters->setText(letters[i]);
        //deplacement dans la fenetre
        label_numbers->setGeometry(20,y_label,20,20);
        label_letters->setGeometry(x_label,625,20,20);

        if(i%2 == 0){
            // ligne du board, où il y a des case pion et case mur
            for(int j = 0; j<17; j++){
                if(j%2 == 0){
                    // case pion
                    buttons[i].push_back(new QPushButton("",ui->gameWindowList->widget(GAME)));
                    buttons[i][j]->setGeometry( x_button, y_button, 45, 45);
                    x_button+=45;
                    //le button est connecté a la methode
                    connect(buttons[i][j], SIGNAL(clicked()), mapper, SLOT(map()));
                    //set le parametre du button à un coup sous forme de string
                    mapper->setMapping(buttons[i][j], letters[j]+QString::number(i+1));
                }
                else{
                    //case mur
                    buttons[i].push_back(new QPushButton("",ui->gameWindowList->widget(GAME)));
                    buttons[i][j]->setGeometry( x_button, y_button, 25, 45);
                    x_button+=25;
                    connect(buttons[i][j], SIGNAL(clicked()), mapper, SLOT(map()));
                    mapper->setMapping(buttons[i][j], letters[j]+QString::number(i+1));
                }
            }
            y_button+=45;
            x_button=50;
            y_label+=35;
            x_label+=35;
        }
        else{
            //ligne du board, où il y a que des cases murs
            for(int j = 0; j<17; j++){
                if(j%2 == 0){
                    //case mur
                    buttons[i].push_back(new QPushButton("",ui->gameWindowList->widget(GAME)));
                    buttons[i][j]->setGeometry( x_button, y_button, 45, 25);
                    x_button+=45;
                    connect(buttons[i][j], SIGNAL(clicked()), mapper, SLOT(map()));
                    mapper->setMapping(buttons[i][j], letters[j]+QString::number(i+1));
                }
                else{
                    //case qui relie visuellement les murs, donc ils ne sont pas des buttons fonctionnels
                    buttons[i].push_back(new QPushButton("",ui->gameWindowList->widget(GAME)));
                    buttons[i][j]->setGeometry( x_button, y_button, 25, 25);
                    x_button+=25;
                }
            }
            y_button+=25;
            x_button=50;
            y_label+=35;
            x_label+=35;
        }
    }
    button_save = new QPushButton("Sauvegarder", ui->gameWindowList->widget(GAME));
    button_forfeit = new QPushButton("Déclarer forfait ", ui->gameWindowList->widget(GAME));
    button_save->setGeometry(750, 50, 150, 50);
    button_forfeit->setGeometry(750, 100, 150, 50);
    connect(button_save, SIGNAL(clicked()), this, SLOT(saveGame()));
    connect(button_forfeit, SIGNAL(clicked()), this, SLOT(leaveGame()));
    for(int x = 0; x < 4; x++) {
        labels.push_back(new QLabel(ui->gameWindowList->widget(GAME)));
        labels[x]->setGeometry( 750, (300+(50*x)), 150, 50);
    }
    connect(ui->cancelMatchmaking, SIGNAL(clicked()), this, SLOT(cancelSearch()));
    connect(ui->leaveWinner, SIGNAL(clicked()), this, SLOT(leaveWinnerWindow()));
}

void gameWindow::initPlayers(){
    players = {};
    int order=0;
    for (auto &key: keys) {
        if(key == accKey){
           myOrder=order;
        }
    // on va demander le pseudo du joueur au server
        packet p{GETPSEUDO, to_string(key)};
        send_packet(socket, &p);
        receive_packet(socket, &p);
        players.push_back(make_shared<Player>(key, order, p.request, (nb_wall/this->nb_players)));
        order++;
    }
}

void gameWindow::initPawn(){
    vector<Point> pos_init_player = {{0,8},{16,8},{8,0},{8,16}};
    // crée les pions et les fait passer aux objets players en fonction de combien de joueurs il y a
    for (int i=0; i < nb_players; i++) {
        shared_ptr<Pawn> p = make_shared<Pawn>(i);        
        players[i]->setPawn(p);
        board->putPawn(p, pos_init_player[i]);

    }
}

void gameWindow::init_game(GameData gameData){
    socket = client->getClient_socket();
    if (gameData.gameMode == GameData::GameMode::matchmaking1vs1) {
        this->nb_players = 2;     
        ui->gameWindowList->setCurrentIndex(MATCHMAKING);
        cout<<"init game"<<endl;
        pthread_create(&thread_search, NULL, gameWindow::searchOpponent, this);
    }
    else if (gameData.gameMode == GameData::GameMode::matchmaking2vs2) {
        this->nb_players = 4;       
        ui->gameWindowList->setCurrentIndex(MATCHMAKING);
        cout<<"init game"<<endl;
        pthread_create(&thread_search, NULL, gameWindow::searchOpponent, this);
    }
    else if (gameData.gameMode == GameData::GameMode::resumeGame) {
        this->keys = gameData.players;
        this->nb_players = this->keys.size();
        this->startGame();
        if (gameData.moves.size() > 0) {
            this->playAllMoves(gameData.moves);
        }
        updateButtons();
        updateLabels();
    }
    else if (gameData.gameMode == GameData::GameMode::playWithFriend) {
        this->keys = gameData.players;
        this->nb_players = this->keys.size();
        this->startGame();
    }
}

// crée un nouveau board ainsi que les objets nécessaires pour jouer puis affiche la fenêtre de jeu
void gameWindow::startGame(){    
    board = make_shared<Board>(9);
    boardController = BoardController(board);
    currentOrder = 0;
    accKey = client->getKey();
    initPlayers();
    initPawn();
    updateButtons();
    updateLabels();
    pthread_create(&thread_recv, NULL, gameWindow::play_game, this);
    ui->gameWindowList->setCurrentIndex(GAME);
}

/************************
 *    Actualisations    *
 ************************/
void gameWindow::updateButtons() const{
    //Methode qui actuallise les buttons en fonction du board
    for(unsigned int i = 0; i < board->getBoard().size(); i++){
        for(unsigned int j = 0; j < board->getBoard().size(); j++ ){
            if(!(board->getBoard()[i][j]->isEmpty()) && board->getBoard()[i][j]->isPawnCase()){
                QString player_number = QString::number(board->getBoard()[i][j]->getPlayer_1());
                buttons[i][j]->setText(player_number);
            }
            else if(!(board->getBoard()[i][j]->isEmpty())){
                buttons[i][j]->setText("X");
            }
            else{
                buttons[i][j]->setText("");
            }
        }
    }
}

void gameWindow::updateLabels(){
    for(int i = 0; i<nb_players; i++){
        string label_text = to_string(i)+ " : " + players[i]->getPseudo()\
                            + " - Mur : " + to_string(players[i]->getWallAvailable());
        labels[i]->setText(QString::fromStdString(label_text));
    }
}

void gameWindow::buttonMove(QString move){
    //Methode connecté a tout les buttons
    if(currentOrder == myOrder){//si c'est a moi de jouer
        stringMove += move.toStdString();//stock la variable que le button return
        sizeMove++;

        if(boardController.checkMove(players[currentOrder], stringMove)){
            boardController.makeMove(players[currentOrder], stringMove);
            updateButtons();
            if(sizeMove == 2){
                //si le coup est un mur, alors on montre au autre(s) joueur(s) que le joueur "x" lui reste y nombres de murs
                string label_text = to_string(myOrder)+ " : " + players[myOrder]->getPseudo() + \
                                    " - Mur : " + to_string(players[myOrder]->getWallAvailable());
                labels[myOrder]->setText(QString::fromStdString(label_text));
            }
            //on envoie le coup joué a tout le(s) autre(s) joueur(s) de la partie
            packet p{MOVE, stringMove};
            send_packet(this->socket, &p);
            stringMove = "";
            sizeMove=0;
            currentOrder = (currentOrder + 1) % nb_players;
            if(board->checkWinner() == myOrder){
                //si mon dernier coup est un coup gagnant, alors une fenetre s'ouvre
                string winnerPseudo = this->players.at(myOrder)->getPseudo();
                string textToDisplay = "Le joueur " + winnerPseudo + " a gagnée la partie.";
                ui->gameWindowList->setCurrentIndex(WINNERWINDOW);
                ui->labelWinner->setText(QString::fromStdString(textToDisplay));
                this->tellServerGameFinish(myOrder);
                //returnToMenu();
            }
        }
        else if(sizeMove >= 2 || isCasePawn(stringMove)){
            stringMove = "";
            sizeMove=0;

        }
        else{
            stringMove+=" ";
        }
    }
}

/*****************************
 *    Fonctions Statiques    *
 *****************************/
void * gameWindow::play_game(void *gamee){
    /*
     * Cette methode est appelé dans un thread pour recevoir, les coups de(s) autre(s) joueur(s) ou
     * d'autre type de request, et ne pas bloquer la fenetre game
    */
    int winner;
    gameWindow *game = (gameWindow*)gamee;
    while((winner = (game->getBoard_1())->checkWinner()) == -1){
        // recoit les coups de(s) autre(s) joueur(s) ou l'arret d'une partie ou la sauvegarde d'une partie
        packet move_opposant;
        receive_packet(*(game->getSocket()), &move_opposant);
        if (move_opposant.typeRequest == STOPCURRENTGAME) {
            cout << "Partie annulé." << endl;
            break;
            }
        else if (move_opposant.typeRequest == SAVECURRENTGAME) {
            cout << "Partie sauvegardée." << endl;
            break;
        }
        else if(move_opposant.typeRequest == MOVE){
            (game->getBoardController()).makeMove(game->getPlayers()[game->getcurrentOrder()], move_opposant.request);
            string label_text = to_string(game->getcurrentOrder())+ " : " + (game->getPlayers()[game->getcurrentOrder()])->getPseudo()\
                                + " - Mur : " + to_string((game->getPlayers()[game->getcurrentOrder()])->getWallAvailable());
            game->getLabels()[game->getcurrentOrder()]->setText(QString::fromStdString(label_text));
            game->setcurrentOrder((game->getcurrentOrder() + 1) % game->getnb_player());
            game->updateButtons();
        }
    }
    if(winner > -1){
        string winnerPseudo = (game->getPlayers()).at(winner)->getPseudo();
        string textToDisplay = "Le joueur " +winnerPseudo + " a gagné la partie.";
        game->ui->gameWindowList->setCurrentIndex(WINNERWINDOW);
        game->ui->labelWinner->setText(QString::fromStdString(textToDisplay));
        game->tellServerGameFinish(winner);
        return NULL;
    }
    game->notifyObservers(WINDOW_MENU);// changement de fenetre
    return NULL;
}

void * gameWindow::searchOpponent(void *game){
    gameWindow *gamee = (gameWindow*) game;
    switch (gamee->getnb_player()) {
        case 2: {
            // dis au serveur qu'on veut jouer à 2
            packet p{WAITINGBATTLE, "2"};
            send_packet(*(gamee->getSocket()), &p);
            cout << "J'attends un adversaire. 1v1" << endl;
            receive_packet(*(gamee->getSocket()), &p);
            if (p.typeRequest == FAILEDREQUEST) {
                cout << "Matchmaking échoué." << endl;
            }
            else if(p.typeRequest == VALIDREQUEST) {
                FriendsParser parser{p.request};
                gamee->setKeys(parser.getFriendsKeyList());
                gamee->startGame();
            }
            break;
        }
        case 4: {
            // dis au serveur qu'on veut jouer à 4
            packet p{WAITINGBATTLE, "4"};
            send_packet(*(gamee->getSocket()), &p);
            cout << "J'attends des adversaires. 2v2" << endl;
            receive_packet(*(gamee->getSocket()), &p);
            if (p.typeRequest == FAILEDREQUEST) {
                cout << "Matchmaking échoué." << endl;
            }
            else if(p.typeRequest == VALIDREQUEST) {
                cout<<"rip"<<endl;
                FriendsParser parser{p.request};
                gamee->setKeys(parser.getFriendsKeyList());
                gamee->startGame();

            }
            break;
        }
    }
    return NULL;
}

/*****************
 *     outils     *
 *****************/

void gameWindow::tellServerGameFinish(int winner) {
    packet end_game{GAMEFINISH};
    if (this->myOrder == winner)
        end_game.request = to_string(1); // 1 -> j'ai gagné
    else
        end_game.request = to_string(0); // 0 -> j'ai perdu
    send_packet(this->socket, &end_game);
}

void gameWindow::saveGame(){
    pthread_cancel(thread_recv);
    returnToMenu();
    packet p{SAVECURRENTGAME};
    send_packet(socket, &p);
    // confirmation que la partie a été arrete correctement
    receive_packet(socket, &p);
    cout << "Partie sauvegardée." << endl;

}

void gameWindow::playAllMoves(vector<string> moves) {
    //joue tous les coups d'une partie sauvegardée dans l'ordre où ils ont été joués pendant la partie
    for (string move: moves) {
        this->boardController.makeMove(this->players[this->currentOrder], move);
        this->currentOrder = (this->currentOrder + 1) % this->nb_players;
    }
    cout << "J'ai jouer les moves" << endl;
}


bool gameWindow::isCasePawn(string move){
    Point point = boardController.stringToPoint(move);
    if(board->getBoard()[point.x][point.y]->isPawnCase()){
        return true;
    }
    return false;
}



/***************************
 *    Annulation/Retour    *
 ***************************/
void gameWindow::leaveGame(){
    pthread_cancel(thread_recv);
    returnToMenu();
    packet cancelGame{STOPCURRENTGAME};
    send_packet(socket, &cancelGame);
    // confirmation que la partie a été arrete correctement
    receive_packet(socket, &cancelGame);
    cout << "Partie annulé" << endl;
}

void gameWindow::returnToMenu(){
    //ui->gameWindowList->setCurrentIndex(MATCHMAKING);
    notifyObservers(WINDOW_MENU);
}

void gameWindow::cancelSearch(){
    pthread_cancel(thread_search);
    packet p{CANCELMATCHMAKING};
    send_packet(socket,&p);
    returnToMenu();
}

void gameWindow::leaveWinnerWindow(){
    pthread_cancel(thread_recv);
    pthread_join(thread_recv, NULL);
    ui->gameWindowList->setCurrentIndex(MATCHMAKING);
    notifyObservers(WINDOW_MENU);
}
