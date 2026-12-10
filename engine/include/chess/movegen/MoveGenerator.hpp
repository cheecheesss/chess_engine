#pragma once

#include "chess/core/Position.hpp"
#include "chess/core/Move.hpp"

class MoveGenerator {
private:
    /// @brief проверка находится ли координата клетки по x и y в доске
    bool isInsideBoard(int x, int y) const;

    /// @brief информация для вовзращения хода
    struct UndoInfo {
        Move move;
        Piece movedPiece;
        
        Piece capturedPiece;
        int capturedSquare{-1};
        int previousEnPassantTarget{-1};
        
        CastlingRights previousCastlingRights;
        int rookFrom{-1};
    };


    // ============= ГЕНЕРАЦИЯ =============
    /// @brief генерирует ходы для коня и короля
    void generateJumpMoves(
        const Position& position,
        int from,
        MoveList& moves
    ) const; 
    
    /// @brief генерирует ходы для ладьи, слона и ферзя
    void generateSlidingMoves(
        const Position& position,
        int from,
        MoveList& moves
    ) const; 

    /// @brief генерирует ходы для пешки
    void generatePawnMoves(
        const Position& position,
        int from,
        MoveList& moves
    ) const;
    

    // ============= РОКИРОВКА =============
    /// @brief проверка на возможность рокировки в определенную сторону
    bool canCastle(
        const Position& position,
        Color color, 
        CastlingSide side) const;
        
    /// @brief генерация рокировочных ходов
    void generateCastlingMoves(
        const Position& position,
        int from,
        CastlingSide side,
        MoveList& moves
    ) const;
    

    // ============= ПРЕДФИНАЛ ГЕНЕРАЦИЯ ============= 
    /// @brief генерирует ходы без учета атаки на короля 
    void generatePseudoLegalMoves(
        const Position& position,
        int from,
        MoveList& pseudoMoves
    ) const;
        
    
public:
    // ============== ХОД =============
    /// @brief сделать ход
    /// @return информацию для того что бы ход вернуть
    UndoInfo makeMove(Position& position, const Move& move) const; 
    
    /// @brief вернуть ход
    void undoMove(Position& position, const UndoInfo& undoInfo) const;
    
    // применение хода из gui
    /// @brief применяет ход из уже полученного списка 
    bool applyLegalMove(
        Position& Position,
        const MoveList& legalMoves,
        const Move& requstedMove
    ) const;
    

    // ============= АТАКОВАННОСТЬ =============
    /// @brief проверка атакованна ли клетка
    bool isSquareAttacked(
        const Position& position,
        int square,
        Color attacker
    ) const;
    
    /// @brief проверка на шах
    bool isKingInCheck(
        const Position& position,
        Color kingColor
    ) const; 


    // ============= ГЕНЕРАЦИЯ =============
    /// @brief генерирует полностью легальные ходы для стороны
    MoveList legalMovesGen(
        const Position& position,
        Color sideToMove
    ) const;
};