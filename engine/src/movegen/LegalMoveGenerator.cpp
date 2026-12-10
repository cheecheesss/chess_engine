#include "chess/movegen/MoveGenerator.hpp"

/// @brief генерирует легальные ходы для стороны
MoveList MoveGenerator::legalMovesGen(
    const Position& position,
    Color sideToMove
) const {
    MoveList legalMoves;
    // ========= НАХОЖДЕНИЕ КОРОЛЯ ==========
    int kingSquare = -1;
    for (int square = 0; square < 64; ++square) {
        const Piece piece = position.at(square);
        if (piece.type == PieceType::King && piece.color == sideToMove) {
            kingSquare = square;
            break;
        }
    }
    if (kingSquare == -1) {
        throw std::logic_error("King not found on the board");
    }
    const Color opponentColor =
    sideToMove == Color::White ? Color::Black : Color::White;
    
    // ========= ГЕНЕРАЦИЯ ХОДОВ ==========
    Position tempPosition = position;
    MoveList pseudoMoves;
    for (int square = 0; square < 64; ++square) {
        Piece piece = position.at(square);
        if (piece.isEmpty() || piece.color != sideToMove) {
            continue;
        }
        pseudoMoves.clear();
        generatePseudoLegalMoves(position, square, pseudoMoves);
        
        // проверяем каждый ход на предмет того, не оставляет ли он короля под шахом    
        for (const Move& move : pseudoMoves) {
            // проверка на то чтобы нельзя было взять короля
            // если его каким то образом получится взять, то движок ляжет
            if (position.at(move.to).type == PieceType::King) {
                continue;
            }
            UndoInfo undoInfo = makeMove(tempPosition, move);
            
            const int kingSquareAfterMove =
                piece.type == PieceType::King ? move.to : kingSquare;

            if (!isSquareAttacked(
                    tempPosition, kingSquareAfterMove, opponentColor)) {
                legalMoves.push_back(move);
            }
            undoMove(tempPosition, undoInfo);
        }
    }
    return legalMoves;
}