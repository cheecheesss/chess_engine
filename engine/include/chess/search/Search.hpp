#pragma once

#include "chess/core/Position.hpp"
#include "chess/core/Move.hpp"
#include "chess/search/Evaluator.hpp"
#include "chess/movegen/MoveGenerator.hpp"

class Search {
private: 
    static constexpr int MATE_SCORE = 100'000;
    static constexpr int INF = 1'000'000;
    Evaluator evaluator;
    MoveGenerator moveGenerator;

    int negamax(
        Position& position,
        Color sideToMove, 
        int depth,
        int alpha,
        int beta
    );

public:
    bool findBestMove(
        Position& position, 
        Color sideToMove,
        int depth,
        Move& bestMove
    ); 
};