#pragma once
#include <iostream>

class ChessBoard {
public:
    explicit ChessBoard(unsigned char nbSquare = 8);

    ChessBoard(const ChessBoard &) = delete;
    ChessBoard(ChessBoard&&) = delete;
    
    ~ChessBoard();
    
    ChessBoard &operator=(const ChessBoard&) = delete;
    ChessBoard &operator=(ChessBoard&&) = delete;

    void setupClassic();

    unsigned char size() const { return nbSquare; }
    signed char at(int row, int col) const { return board[row][col]; }

    bool tryMove(int fromRow, int fromCol, int toRow, int toCol);

    friend std::ostream &operator<<(std::ostream &os, const ChessBoard &chess);

private:
    bool isSquareOnBoard(int row, int col) const;
    bool respectsPieceMovement(int fromRow, int fromCol, int toRow, int toCol) const;

    bool isPawnMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isKnightMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isBishopMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isRookMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isKingMove(int fromRow, int fromCol, int toRow, int toCol) const;

    signed char **board;
    unsigned char nbSquare;
    signed char turn = 1;
};
