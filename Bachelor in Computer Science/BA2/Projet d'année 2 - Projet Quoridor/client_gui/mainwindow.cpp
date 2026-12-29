#include "mainwindow.h"
#include "constante.h"
#include "ui_mainwindow.h"
#include <iostream>
#include <QMessageBox>

using namespace std;

MainWindow::MainWindow(shared_ptr<Client> client, QWidget *parent)
    : client{client}, QMainWindow(parent), menu_connection(client->getClient_socket()), AbstractWindow(this), ui(new Ui::MainWindow)
{

    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(3);

    // Init des boutons
    connect(ui->pushButton_Connexion, SIGNAL(released()), this, SLOT(connectScreen()));
    connect(ui->pushButton_Inscription, SIGNAL(released()), this, SLOT(creationScreen()));
    connect(ui->pushButton_Quitter, SIGNAL(released()), this, SLOT(exitPressed()));
    connect(ui->pushButton_Retour_2, SIGNAL(released()), this, SLOT(back()));
    connect(ui->pushButton_Retour_3, SIGNAL(released()), this, SLOT(back()));
    connect(ui->pushButton_Envoyer_2, SIGNAL(released()), this, SLOT(connectionSend()));
    connect(ui->pushButton_Envoyer_3, SIGNAL(released()), this, SLOT(creationSend()));
    connect(ui->pushButton_Envoyer_4, SIGNAL(released()), this, SLOT(ipSend()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Slots
int MainWindow::setup_client(QString ip)
{
    return client->runQT(8080, ip.toStdString());
}

void MainWindow::connectScreen()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::creationScreen()
{
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::exitPressed()
{
    QApplication::quit();
}

void MainWindow::back()
{
    ui->stackedWidget->setCurrentIndex(0);
}

// Connexion
void MainWindow::connectionSend()
{
    QString nickname = ui->lineEdit_Login_2->text();
    QString password = ui->lineEdit_Mdp_2->text();
    ui->lineEdit_Login_2->clear();
    ui->lineEdit_Mdp_2->clear();
    int userId = MenuConnection::connection(this->client->getClient_socket(), nickname.toStdString(), password.toStdString());
    ui->label_ErrorLogin_2->setText("");
    if (userId > 0)
    {
        this->client->setKey(userId);
        this->client->setPseudo(nickname.toStdString());
        this->notifyObservers(WINDOW_MENU);
    }
    else
    {
        ui->label_ErrorLogin_2->setText("Pseudo ou mot de passe incorrect.");
    }
}

// Inscription
void MainWindow::creationSend()
{
    QString nickname = ui->lineEdit_Login_3->text();
    QString password = ui->lineEdit_Mdp_3->text();
    QString confMdp = ui->lineEdit_ConfirmationMdp_3->text();

    ui->label_ErrorConfirmationMdp_3->setText("");
    ui->label_ErrorLogin_3->setText("");
    if (password != confMdp)
    {
        ui->label_ErrorConfirmationMdp_3->setText("Les mots de passe ne sont pas les memes.");
    }
    else if (nickname == "")
        ui->label_ErrorConfirmationMdp_3->setText("Le pseudo ne peut pas etre vide.");
    else if (password == "")
        ui->label_ErrorConfirmationMdp_3->setText("Le mot de passe ne peut pas tre vide.");
    else
    {

        if (MenuConnection::createAccount(this->client->getClient_socket(), nickname.toStdString(), password.toStdString()) == 0)
        {
            QMessageBox::information(this, QString("Information"), QString("Le compte a été créé."));
            qDebug("Creation reussite");
        }
        else
        {
            ui->label_ErrorLogin_3->setText("Ce pseudo est déja utilisé.");
        }
    }
}

// Connexion IP Serveur
void MainWindow::ipSend()
{
    QString IP = ui->lineEdit_IP_4->text();
    ui->label_ErrorIP_4->setText("");
    if (this->setup_client(IP) == 0)
    {
        ui->stackedWidget->setCurrentIndex(0);
    }
    else
    {
        ui->label_ErrorIP_4->setText("Aucun serveur à cette addresse IP");
    }
}
