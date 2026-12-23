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

    friend std::ostream &operator<<(std::ostream &os, const ChessBoard &chess);

private:
    signed char **board;
    unsigned char nbSquare;
    signed char turn = 1;
};
