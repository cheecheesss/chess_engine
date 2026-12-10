#include "chess/search/Search.hpp" 

int Search::negamax(
    Position& position,
    Color sideToMove, 
    int depth,
    int alpha,
    int beta
) {
    MoveList legalMoves = moveGenerator.legalMovesGen(position, sideToMove);

    // проверка есть ли мат/пат
    if (legalMoves.empty()) {
        if (moveGenerator.isKingInCheck(position, sideToMove)) return -MATE_SCORE; // mate
        else return 0; // stalemate
    }

    // default
    if (depth == 0) {
        int material = evaluator.evaluateMaterial(position);

        return sideToMove == Color::White 
            ? material 
            : -material;
    } 
    
    Color opponent = sideToMove == Color::White
        ? Color::Black
        : Color::White;
    
    int bestScore = -INF;

    for (const auto& move : legalMoves) {
        auto undoInfo = moveGenerator.makeMove(position, move);

        // рекурсия негамакс
        int score = -negamax(
            position,
            opponent,
            depth - 1,
            -beta, 
            -alpha
        );

        if (score > bestScore) bestScore = score;
        if (score > alpha) alpha = score;
        
        // перед завершением 
        moveGenerator.undoMove(position, undoInfo);
        if (alpha >= beta) break;        
    }
    return bestScore;
} 