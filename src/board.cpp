#include "board.h"

ChessBoard::ChessBoard(unsigned char nbSquare) : nbSquare(nbSquare) {
    if (nbSquare == 0) throw "Invalid board size";

    board = new unsigned char*[nbSquare];

    for (unsigned char i = 0; i < nbSquare; i++) board[i] = new unsigned char[nbSquare]{};
}

ChessBoard::~ChessBoard() {
    for (unsigned char i = 0; i < nbSquare; i++) delete[] board[i];
    delete[] board;
}

void ChessBoard::draw() const {}

void ChessBoard::update() {}
