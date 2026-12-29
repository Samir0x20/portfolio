#include "menu.hpp"
#include <iostream>
#include <unistd.h>     // sleep()
#include <algorithm>    // all_of

using namespace std;

/* Demande un input à l'utilisateur */
int Menu::askInput(int max_input) {
    string input;
    while (true) {
        cout << "Que voulez-vous faire ? : ";
        ws(cin);    // saute la ligne d'espacement, arrive à cause d'un appel cin
        getline(cin, input);
        if (this->is_number(input) && (1 <= stoi(input) && stoi(input) <=max_input))
            break;
        cout << "Input incorrect" << endl;
    }
    return stoi(input);
}

bool Menu::is_number(const std::string &s) {
    // Credit: stackoverflow
    return !s.empty() && all_of(s.begin(), s.end(), ::isdigit);
}

void Menu::clear(int i) {
    sleep(i);
    cout << "\x1B[2J\x1B[H";  
}