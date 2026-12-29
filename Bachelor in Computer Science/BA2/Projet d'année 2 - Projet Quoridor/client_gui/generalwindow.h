#ifndef GENERALWINDOW_H
#define GENERALWINDOW_H

#include <QObject>
#include <QWidget>
#include <QWindow>
#include <QVector>
#include <QSharedPointer>
#include <QEnableSharedFromThis> // Pointer de self
#include <memory>
#include <QSplashScreen> // Splash screen
#include <QPixmap>       // Image pour splash screen
#include <QTime>         // Pour le timer
#include <QCoreApplication>

#include "mainwindow.h"
#include "menuwindow.hpp"
#include "gameWindow.h"
#include "observer.hpp"
#include "abstractwindow.h"
#include "constante.h"
#include "../client/client.hpp"
#include "../client/menu_connection.hpp"

class generalWindow : public Observer, public QEnableSharedFromThis<generalWindow>
{
private:
    int actual_window = WINDOW_CONNECT;
    QSplashScreen *splash = new QSplashScreen;
    QVector<QSharedPointer<AbstractWindow>> windows;

public:
    generalWindow(QSharedPointer<MainWindow> main, QSharedPointer<menuWindow> menu, QSharedPointer<gameWindow> game);
    ~generalWindow();
    void run_game();
    void switch_window(int windowToShow);
    void create_windows();
    void update(int windowToShow, GameData gameData) override;
    QSharedPointer<generalWindow> getSelf_qshared_ptr()
    {
        return sharedFromThis();
    };
};

#endif // GENERALWINDOW_H
