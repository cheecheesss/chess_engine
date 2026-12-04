#pragma once

#include "Position.hpp"
#include "Move.hpp"
#include "Evaluator.hpp"
#include "MoveGenerator.hpp"

class Search {
private: 
    Evaluator evaluator;
    MoveGenerator moveGenerator;

    int Search::negamax(
        Position& position,
        Color sideToMove, // костыль
        int depth,
        int alpha,
        int beta
    );

public:
    Move findBestMove(Position& position, int depth) const; 
};