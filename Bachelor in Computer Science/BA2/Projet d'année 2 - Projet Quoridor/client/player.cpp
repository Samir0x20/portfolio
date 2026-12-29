#include "player.hpp"
#include <assert.h>

using namespace std;

void Player::setPawn(shared_ptr<Pawn> p) {
    this->pawn = p;
}

int Player::getPlayerOrder() {
    return this->playerOrder;
}

shared_ptr<Pawn> Player::getPawn() {
    return this->pawn;
}

shared_ptr<Wall> Player::getWall() {
    assert(this->hasWall());
    this->wallAvailable --;
    return make_shared<Wall>();
}

/**
 * Verifie s'il reste des murs a notre joueur
 * @return true si il nous reste des murs, sinon false
 */
bool Player::hasWall() {
    return wallAvailable > 0;
}
