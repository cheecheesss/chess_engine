#include "Evaluator.hpp" // оценка качества 

int Evaluator::getPieceValue(PieceType type) const {
    switch (type)
    {
    case PieceType::Pawn: return PawnValue;
    case PieceType::Knight: return KnightValue;
    case PieceType::Bishop: return BishopValue;
    case PieceType::Rook: return RookValue;
    case PieceType::Queen: return QueenValue;
    
    case PieceType::King:
    case PieceType::None:
    default:
        return 0;
    }
}

int Evaluator::evaluateMaterial(const Position& position) const {
    int material = 0;

    for(int square = 0; square < 64; ++square) {
        Piece piece = position.at(square);
        if (piece.type == PieceType::None) continue;

        if (piece.color == Color::White) {
            material += getPieceValue(piece.type);
        } else if (piece.color == Color::Black) {
            material -= getPieceValue(piece.type);
        }
    }
    return material;
}