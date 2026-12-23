#include <iostream>

#include "board.h"

int main() {
    ChessBoard board;

    std::cout << "Plateau vide:" << std::endl << board << std::endl;
    
    board.setupClassic();

    std::cout << "Apres setupClassic():" << std::endl << board;
}
