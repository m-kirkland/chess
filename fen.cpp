#include <cctype>
#include <cmath>
#include <iostream>
#include <string>
#include "chess.h"

void FEN_to_board(std::string FEN) {
    for (int row = 0; row < boardYSquares; ++row) {
        for (int col = 0; col < boardXSquares; ++col) {
            boardLayout[row][col] = piece{WHITE_PIECE, EMPTY};
        }
    }

    int row = 0;
    int col = 0;

    for (char chr : FEN) {
        if (chr == ' ') {
            break;
        } else if (chr == '/') {
            row++;
            col = 0;
        } else if (std::isdigit(chr)) {
            col += chr - '0';
        } else if (std::isalpha(chr)) {
            switch (chr) {
                case 'r': boardLayout[row][col] = piece{BLACK_PIECE, ROOK}; break;
                case 'n': boardLayout[row][col] = piece{BLACK_PIECE, KNIGHT}; break;
                case 'b': boardLayout[row][col] = piece{BLACK_PIECE, BISHOP}; break;
                case 'q': boardLayout[row][col] = piece{BLACK_PIECE, QUEEN}; break;
                case 'k': boardLayout[row][col] = piece{BLACK_PIECE, KING}; break;
                case 'p': boardLayout[row][col] = piece{BLACK_PIECE, PAWN}; break;
                case 'R': boardLayout[row][col] = piece{WHITE_PIECE, ROOK}; break;
                case 'N': boardLayout[row][col] = piece{WHITE_PIECE, KNIGHT}; break;
                case 'B': boardLayout[row][col] = piece{WHITE_PIECE, BISHOP}; break;
                case 'Q': boardLayout[row][col] = piece{WHITE_PIECE, QUEEN}; break;
                case 'K': boardLayout[row][col] = piece{WHITE_PIECE, KING}; break;
                case 'P': boardLayout[row][col] = piece{WHITE_PIECE, PAWN}; break;
            }
            col++;
        }
    }
}
