#pragma once

#include "chess/core/Position.hpp"

class Evaluator {
public: 
    static constexpr int PawnValue = 100;
    static constexpr int KnightValue = 320;
    static constexpr int BishopValue = 330;
    static constexpr int RookValue = 500;
    static constexpr int QueenValue = 900;

    int getPieceValue(PieceType type) const;
    int evaluateMaterial(const Position& position) const;
};