#include "move_management.hpp"

#include <algorithm>    // find()
#include <iostream>     // DEBUG

using namespace std;

/*
Fonction qui test l'alignement de 2 cases pions et 1 case mur :
    - si les cases passées en paramètre sont alignées en x ou en y
    -> Return True
*/
bool ControlMove::isAligner(shared_ptr<Case> case1, shared_ptr<Case> case2, shared_ptr<Case> wall) {
    return ((case1->getPos().x == case2->getPos().x && case1->getPos().x == wall->getPos().x && case2->getPos().x == wall->getPos().x) ||
            (case1->getPos().y == case2->getPos().y && case1->getPos().y == wall->getPos().y && case2->getPos().y == wall->getPos().y));
}

/*
Fonction qui test la présence d'un mur entre 2 cases
*/
bool ControlMove::isWallBetween(shared_ptr<Case> pawnCase1, shared_ptr<Case> pawnCase2, shared_ptr<Case> wallCase) {
    vector<shared_ptr<Case>> wallCase1 = pawnCase1->getWallCaseNeighbors();//Toutes cases voisines murs1
    vector<shared_ptr<Case>> wallCase2 = pawnCase2->getWallCaseNeighbors();//Toutes cases voisines murs2

    //Itère tous les voisins murs de chaque case en cherchant le paramaètre wallCase
    //Si il est présent dans les 2 voisins alors le mur est forcément entre les 2 cases
    if ((std::find(wallCase1.begin(), wallCase1.end(), wallCase) != wallCase1.end()) &&
        (std::find(wallCase2.begin(), wallCase2.end(), wallCase) != wallCase2.end() ))
        return true;
    else
        return false;
}

/*
Fonction Principale de la classe
Renvoie toutes les cases jouables pour une case pion
*/
vector<shared_ptr<Case>>  ControlMove::checkMovement(shared_ptr<Case> case_main) {
    vector<shared_ptr<Case>> res; // Utilisé dans le return
    vector<shared_ptr<Case>> neighborsWallCase = case_main->getWallCaseNeighbors();
    vector<shared_ptr<Case>> neighborsPawnCase = case_main->getPawnCaseNeighbors();
    for (size_t i = 0; i  < neighborsPawnCase.size(); ++i) {
        // si on a un mur -> continue for
        if (! neighborsWallCase[i]->isEmpty()) continue;
        // si case libre -> ajout à res + continue for
        if (neighborsPawnCase[i]->isEmpty()) {
            res.push_back(neighborsPawnCase[i]);
            continue;
        }

        // si case pas libre (Case voisine occuppée)
        // -> cas 1: on essaie de passer par dessus, il ne faut pas avoir de mur derriere
        bool jumpOverDone = false;
        vector<shared_ptr<Case>> neighborsPawnCaseOfNeighbor = neighborsPawnCase[i]->getPawnCaseNeighbors();// On prend les voisins cases pions du voisin
        vector<shared_ptr<Case>> neighborsWallCaseOfNeighbor = neighborsPawnCase[i]->getWallCaseNeighbors();// On prend les voisins cases murs du voisin
        for (size_t j=0; j < neighborsPawnCaseOfNeighbor.size(); j++) {
            shared_ptr<Case> wall = neighborsWallCaseOfNeighbor[j];
            if (this->isAligner(case_main, neighborsPawnCase[i], wall) &&         // Si la 3eme case est sur le meme x ou meme y que les 2 autres
                (! this->isWallBetween(case_main, neighborsPawnCase[i], wall))) { // Si le mur est bien entre 3eme case et celle du voisin (la 2eme)
                if (wall->isEmpty()) { // Si ce mur est vide
                    res.push_back(neighborsPawnCaseOfNeighbor[j]); // On peut sauter par dessus le voisin, le coup est valide
                    jumpOverDone = true;
                }
            }
        }
        // verifie si cas 1 verifié, car si cas 1, on ne doit pas regarder le cas 2
        if (jumpOverDone)    continue;

        // -> cas 2: si on ne peut pas passer par dessus, on essaie de sauter en diagonal
        for (size_t j=0; j < neighborsPawnCaseOfNeighbor.size(); j++) { // On reutilise les voisins mur de le meme case pion voisin
            shared_ptr<Case> possiblePawnCase = neighborsPawnCaseOfNeighbor[j];
            shared_ptr<Case> possibleWallCase = neighborsWallCaseOfNeighbor[j];
            // si mur -> tant pis
            if (! possibleWallCase->isEmpty()) continue;

            // si aligné avec case principal -> tant pis
            if (this->isAligner(case_main, possiblePawnCase, possibleWallCase)) continue;

            // sinon on ajoute
            res.push_back(possiblePawnCase);
        }
    }
    return res;
}
