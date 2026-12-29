#include "generalwindow.h"
#include <memory>

#include <QApplication>
#include <QSharedPointer>

int main(int argc, char *argv[])
{

    QApplication app(argc, argv);
    std::shared_ptr<Client> client = std::make_shared<Client>();
    // Init des fenetre
    QSharedPointer<MainWindow> main_window = QSharedPointer<MainWindow>::create(client);
    QSharedPointer<menuWindow> menu_window = QSharedPointer<menuWindow>::create(client);
    QSharedPointer<gameWindow> game_window = QSharedPointer<gameWindow>::create(client);
    // Lancement du jeu
    QSharedPointer<generalWindow> general_window = QSharedPointer<generalWindow>::create(main_window, menu_window, game_window);
    general_window->create_windows();
    general_window->run_game();
    return app.exec();
}
