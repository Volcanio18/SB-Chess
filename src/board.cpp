#include "board.h"
#include "piece.h"

ChessBoard::ChessBoard(unsigned char nbSquare) : nbSquare(nbSquare) {
    if (nbSquare == 0) throw "Invalid board size";

    board = new signed char*[nbSquare];

    for (unsigned char i = 0; i < nbSquare; i++) board[i] = new signed char[nbSquare]{};
}

ChessBoard::~ChessBoard() {
    for (unsigned char i = 0; i < nbSquare; i++) delete[] board[i];
    delete[] board;
}

void ChessBoard::setupClassic() {
    if (nbSquare != 8) throw "Classic setup needs an 8x8 board";

    board[7][0] = board[7][7] = Piece::ROOK;
    board[7][1] = board[7][6] = Piece::KNIGHT;
    board[7][2] = board[7][5] = Piece::BISHOP;
    board[7][3] = Piece::QUEEN;
    board[7][4] = Piece::KING;

    for (int col = 0; col < nbSquare; col++) {
        board[6][col] = Piece::PAWN;
        board[1][col] = -Piece::PAWN;
        board[0][col] = -board[7][col];
    }
}

std::ostream &operator<<(std::ostream &os, const ChessBoard &chess) {
    for (int row = 0; row < chess.nbSquare; row++) {
        for (int col = 0; col < chess.nbSquare; col++) {
            int piece = chess.board[row][col];
            if (piece >= 0) os << ' ';
            os << piece << ' ';
        }
        os << '\n';
    }
    return os;
}
