#include "Search.hpp"

int Search::negamax(
    Position& position,
    Color sideToMove,
    int depth,
    int alpha,
    int beta
) {
    if (depth == 0) return evaluator.evaluateMaterial(position);


    // костыль 
    Color opponent = sideToMove == Color::White
        ? Color::Black
        : Color::White;
} 