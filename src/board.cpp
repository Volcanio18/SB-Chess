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

bool ChessBoard::tryMove(int fromRow, int fromCol, int toRow, int toCol) {
    if (!isSquareOnBoard(fromRow, fromCol) || !isSquareOnBoard(toRow, toCol)) return false;

    if (board[fromRow][fromCol] * turn <= 0) return false;
    if (board[toRow][toCol] * turn > 0) return false;

    if (!respectsPieceMovement(fromRow, fromCol, toRow, toCol)) return false;

    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = Piece::EMPTY;
    turn = -turn;
    return true;
}

bool ChessBoard::isSquareOnBoard(int row, int col) const {
    return row >= 0 && row < nbSquare && col >= 0 && col < nbSquare;
}

bool ChessBoard::respectsPieceMovement(int fromRow, int fromCol, int toRow, int toCol) const {
    int type = board[fromRow][fromCol];
    if (type < 0) type = -type;

    switch (type) {
        case Piece::PAWN: return isPawnMove(fromRow, fromCol, toRow, toCol);
        case Piece::KNIGHT: return isKnightMove(fromRow, fromCol, toRow, toCol);
        case Piece::BISHOP: return isBishopMove(fromRow, fromCol, toRow, toCol);
        case Piece::ROOK: return isRookMove(fromRow, fromCol, toRow, toCol);
        case Piece::QUEEN: return isRookMove(fromRow, fromCol, toRow, toCol)
                           || isBishopMove(fromRow, fromCol, toCol, toRow);
        case Piece::KING: return isKingMove(fromRow, fromCol, toRow, toCol);
    }
    return true;
}

bool ChessBoard::isKnightMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int dRow = toRow - fromRow;
    int dCol = toCol - fromCol;
    return dRow * dRow + dCol * dCol == 5;
}

bool ChessBoard::isKingMove(int, int, int, int) const { return true; }
bool ChessBoard::isRookMove(int, int, int, int) const { return true; }
bool ChessBoard::isBishopMove(int, int, int, int) const { return true; }
bool ChessBoard::isPawnMove(int, int, int, int) const { return true; }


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
