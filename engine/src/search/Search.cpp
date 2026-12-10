#include "chess/search/Search.hpp" 

/// @brief записывает лучший ход в переменную
/// @return false if side dont have moves, else true 
bool Search::findBestMove(
    Position& position,
    Color sideToMove,
    int depth,
    Move& bestMove
) {
    int alpha = -INF;
    int bestScore = -INF;

    MoveList legalMoves = moveGenerator.legalMovesGen(position, sideToMove);

    if (legalMoves.empty()) return false;
    
    Color opponent = sideToMove == Color::White
        ? Color::Black
        : Color::White;

    for (const auto& move : legalMoves) {
        auto undoInfo = moveGenerator.makeMove(position, move);

        int score = -negamax(
            position,
            opponent,
            depth - 1,
            -INF,
            -alpha
        );

        moveGenerator.undoMove(position, undoInfo);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }

        if (score > alpha) {
            alpha = score;
        }
    }

    return true;
}
