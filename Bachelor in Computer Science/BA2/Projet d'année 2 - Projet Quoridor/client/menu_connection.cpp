#include "menu_connection.hpp"
#include "main_menu.hpp"
#include "../common/socketlib.hpp"

#include <iostream>
#include <unistd.h> // sleep()

using namespace std;


/*  MenuConnection::run : Assure la logique du menu de connexion et de création de compte de base.

    Cas 1: celui de la connexion. Lancer une vérification de la validité du pseudo et le mot de passe 
    de l'utilisateur. En cas de réussite, le menu principal est lancé.

    Cas 2: celui de la création de compte. Lance la vérification de la possibilité de créer le compte 
    et le mot de passe. En cas de réussite, le compte est créé. */

void MenuConnection::run() {
    int input = -1;
    while(input != options::exit) {
        this->DisplayMenuConnection();
        input = this->askInput(options::max_input);
        switch(input){
            case options::goToConnection: {
                vector<string> data = this->AskInfo();
                string pseudo = data.at(0);
                string password = data.at(1);
                int userId = this->connection(this->client_socket, pseudo, password);
                if(userId > 0) {
                    MainMenu mainMenu = MainMenu(userId, client_socket);
                    mainMenu.run();
                }
                else{
                    cout<<"Pseudo ou mot de passe incorrect"<<endl;
                    sleep(2);
                }  
                break;
            }

            case options::goToCreateAccount:
                vector<string> data = this->AskInfo();
                string pseudo = data.at(0);
                string password = data.at(1);
                if(this->createAccount(this->client_socket ,pseudo, password) == 0) {
                    cout<<"Votre compte a été créé"<<endl;
                }
                else{
                    cout<<"Ce pseudo est déjà utilisé."<<endl;
                }            
                sleep(2); 
                break;
        }   
    }
}

void MenuConnection::DisplayMenuConnection() {
    clear(0);
    cout<<"Quoridor"<<endl;
    cout<<endl;
    cout<<"1.Connection"<<endl;
    cout<<"2.Crée un compte"<<endl;
    cout<<"3.Quitter"<<endl;
}

vector<string> MenuConnection::AskInfo() {
    vector<string> pseudoPassword;
    clear(0);
    cout<<"Pseudo : ";
    string pseudo;
    cin >> pseudo;
    pseudoPassword.push_back(pseudo);
    cout<<"Password : ";
    string password;
    cin>>password;
    pseudoPassword.push_back(password);
    cout<<endl;
    clear(0);
    return pseudoPassword;
}

/* Envoie la requête au serveur de création de compte*/
int MenuConnection::createAccount(int client_socket, std::string pseudo, std::string mdp) {
    packet p{CREATIONACCOUNT, pseudo + " " + mdp};
    send_packet(client_socket, &p);
    // attend reponse
    receive_packet(client_socket, &p);
    return stoi(p.request);
}

/* Envoie la requête au serveur de connexion*/
int MenuConnection::connection(int client_socket, std::string pseudo, std::string mdp) {
    packet p{CONNECTION, pseudo + " " + mdp};
    send_packet(client_socket, &p);
    // attend reponse
    receive_packet(client_socket, &p);
    return stoi(p.request);
}