#include "generalwindow.h"
#include <QDebug>

using namespace std;

// Permet de lier les subject aux observers
void generalWindow::create_windows()
{
    QSharedPointer<generalWindow> general = this->getSelf_qshared_ptr();
    for (auto window : windows)
    {
        window->registerObserver(general);
    }
}

// Constructeur
generalWindow::generalWindow(QSharedPointer<MainWindow> main, QSharedPointer<menuWindow> menu, QSharedPointer<gameWindow> game)
{
    windows.push_back(main);
    windows.push_back(menu);
    windows.push_back(game);
}

// Desctructeur
generalWindow::~generalWindow() {}

// Lance le jeu + le splash screen
void generalWindow::run_game()
{
    splash->setPixmap(QPixmap(":/new/bg/image/splash.png"));
    splash->show();
    // Source StackOverflow
    QTime dieTime = QTime::currentTime().addSecs(5);
    while (QTime::currentTime() < dieTime)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    splash->close();
    delete splash;
    windows[WINDOW_CONNECT]->getSelf()->show();
}

// Gere le changerment de fenetre
void generalWindow::switch_window(int windowToShow)
{
    windows[windowToShow]->getSelf()->show();
    for (int i = 0; i < (int)windows.size(); i++)
    {
        if (i != windowToShow)
        {
            windows[i]->getSelf()->hide();
        }
    }
}

// Cette fonction change la fenetre actuelle avec celle en paramètre...
void generalWindow::update(int windowToShow, GameData gameData)
{

    switch (windowToShow)
    {
        case WINDOW_CONNECT:
        {
            this->switch_window(windowToShow);
            break;
        }
        case WINDOW_MENU:
        {
            QSharedPointer<menuWindow> menu = qSharedPointerCast<menuWindow>(windows[WINDOW_MENU]);
            menu->initMenu();
            this->switch_window(windowToShow);
            break;
        }
        case WINDOW_GAME:
        {
            QSharedPointer<gameWindow> game = qSharedPointerCast<gameWindow>(windows[WINDOW_GAME]);
            this->switch_window(windowToShow);
            game->init_game(gameData);
            break;
        }
    }
}
