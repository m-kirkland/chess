#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "chess.h"

Texture2D get_piece_texture(piece piece) {
    return pieceTextures[piece.colour][piece.id];
}

Vector2 conv_square_to_screen(square square) {
    Vector2 screen_pos = {square.col * square_width, square.row * square_height};
    return screen_pos;
}

screen_box get_square_screen_box(square square) {
    Vector2 screen_pos = {square.col * square_width, square.row * square_height};
    int x1 = square.col * square_width - square_width / 2;
    int x2 = square.col * square_width + square_width / 2;
    int y1 = square.row * square_height - square_height / 2;
    int y2 = square.row * square_height + square_height / 2;
    screen_box box = {x1, x2, y1, y2};
    return box;
}

void render_piece_to_square(piece piece, square square) {
    if (piece.id != EMPTY) {
        Texture2D piece_texture = get_piece_texture(piece);
        Vector2 screen_pos = conv_square_to_screen(square);
        DrawTextureEx(piece_texture, screen_pos, 0.0f, 0.25f, WHITE);
    }
}

void draw_board_squares() {
    ClearBackground(WHITE);
    for (int y_square = 0; y_square < boardYSquares; ++y_square) {
        for (int x_square = 0; x_square < boardXSquares; ++x_square) {
            Vector2 pos = conv_square_to_screen({y_square, x_square});
            if ((y_square + x_square + 1) % 2 == 0) {
                DrawRectangle(pos.x, pos.y, square_width, square_height, RAYWHITE);
            } else {
                DrawRectangle(pos.x, pos.y, square_width, square_height, DARKGREEN);
            }
        }
    }
}

void draw_overlay_square(square square, Color color) {
    Vector2 pos = conv_square_to_screen(square);
    DrawRectangle(pos.x, pos.y, square_width, square_height, color);
}

void draw_board_pieces(piece piece_layout[8][8]) {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            render_piece_to_square(piece_layout[row][col], {row, col});
        }
    }
}

square get_hovered_square(Vector2 mousePos) {
    square square;
    square.col = std::clamp(mousePos.x / square_width, 0.0f, 7.0f);
    square.row = std::clamp(mousePos.y / square_height, 0.0f, 7.0f);
    return square;
}