#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <../client/client.hpp>
#include <../client/menu_connection.hpp>
#include <memory>
#include <string>
#include "abstractwindow.h"
#include "observer.hpp"

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

// Menu de connexion
class MainWindow : public QMainWindow, public AbstractWindow
{
    Q_OBJECT
    std::shared_ptr<Client> client;

public:
    MainWindow(std::shared_ptr<Client> client, QWidget *parent = nullptr);
    ~MainWindow();
    int setup_client(QString ip);
    MainWindow *getSelf() override
    {
        return this;
    }

private:
    Ui::MainWindow *ui;
    MenuConnection menu_connection;

//Methodes connecté aux buttons
private slots:
    void connectScreen();
    void creationScreen();
    void exitPressed();
    void back();
    void connectionSend();
    void creationSend();
    void ipSend();
};

#endif // MAINWINDOW_H
