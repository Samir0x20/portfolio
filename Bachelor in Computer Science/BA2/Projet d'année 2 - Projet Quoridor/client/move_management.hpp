#ifndef MOVE_MANAGEMENT_HPP
#define MOVE_MANAGEMENT_HPP

#include "board.hpp"

class ControlMove {
    std::shared_ptr<Board> board;
    
    public:
        ControlMove(std::shared_ptr<Board> board) : board{board} {}
        bool isAligner(std::shared_ptr<Case> case1, std::shared_ptr<Case> case2, std::shared_ptr<Case> wall);
        bool isWallBetween(std::shared_ptr<Case> pawnCase1, std::shared_ptr<Case> pawnCase2, std::shared_ptr<Case> wallCase);
        std::vector<std::shared_ptr<Case>> checkMovement(std::shared_ptr<Case> case_main);
};

#endif
