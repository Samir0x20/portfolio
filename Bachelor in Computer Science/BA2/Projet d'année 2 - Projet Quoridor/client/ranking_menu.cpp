#include "ranking_menu.hpp"
#include <iostream>
#include "../common/common.hpp"
#include "../common/socketlib.hpp"

using namespace std;

/**
 * Run le menu dans le terminal
 */
void RankingMenu::run() {
    this->clear(0);
    int user_choice = -1;
    while(user_choice != options::exit) {
        this->displayOptions();
        user_choice = this->askInput(options::max_input);

        switch (user_choice) {
            case options::globalRanking: 
                this->updateGlobalRanking();
                cout << "Classement général: " << endl << endl;
                this->displayRanking();
                break;
            
            case options::friendsRanking:
                this->updateFriendsRanking();
                cout << "Classement entre amis: " << endl << endl;
                this->displayRanking();
                break;
            
            case options::exit:
                return;
        }
    }
}

/**
 * Actualise this->ranking avec le classement global grace au données du serveur
 */
void RankingMenu::updateGlobalRanking() {
    this->ranking.clear();
    packet p{GETRANKING};
    send_packet(this->sock, &p);
    receive_packet(this->sock, &p);
    const int nb_users = stoi(p.request);
    for (int i=0; i < nb_users; i++) {
        receive_packet(this->sock, &p);
        this->ranking.push_back(p.request);
    }
}

/**
 * Actualise this->ranking avec le classement de nos amis grace au données du serveur
 */
void RankingMenu::updateFriendsRanking() {
    this->ranking.clear();
    packet p{GETFRIENDSRANKING};
    send_packet(this->sock, &p);
    receive_packet(this->sock, &p);
    const int nb_users = stoi(p.request);
    for (int i=0; i < nb_users; i++) {
        receive_packet(this->sock, &p);
        this->ranking.push_back(p.request);
    }
}

/**
 * Affiche les options du menu dans le terminale.
 */
void RankingMenu::displayOptions() {
    cout << "1.Voir classement global" << endl;
    cout << "2.Voir classement entre amis" << endl;
    cout << "3.Retour au menu principal" << endl;
}

/**
 * Affiche le ranking dans notre terminale
 */
void RankingMenu::displayRanking() {
    enum rankingAttribute{pseudo, win, loose};
    clear(0);
    int counter = 1;
    for (auto &s: this->ranking) {
        CSVParser parser{s};
        vector<string> data = parser.getVectorWords();
        cout << counter << ". " << data[rankingAttribute::pseudo] << " - " << 
        data[rankingAttribute::win] << " wins | " << data[rankingAttribute::loose] << " looses" << endl;
        counter++;
    }
    cout << endl;
}

vector<string> RankingMenu::getRanking(){
    return this->ranking;
}