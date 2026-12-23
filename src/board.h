#pragma once

class ChessBoard {
public:
    explicit ChessBoard(unsigned char nbSquare = 8);

    ChessBoard(const ChessBoard &) = delete;
    ChessBoard(ChessBoard&&) = delete;
    
    ~ChessBoard();
    
    ChessBoard &operator=(const ChessBoard&) = delete;
    ChessBoard &operator=(ChessBoard&&) = delete;

    void draw() const;
    void update();

private:
    unsigned char **board;
    unsigned char nbSquare;
};
