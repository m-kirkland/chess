#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "chess.h"

Color themes[8][2] = {
    {{ 238, 238, 210, 255 }, { 118, 150, 86, 255 }},  // 1: chess.com
    {{ 240, 217, 181, 255 }, { 181, 136, 99, 255 }},  // 2: lichess
    {{ 222, 227, 230, 255 }, { 140, 162, 173, 255 }}, // 3: icy blue
    {{ 210, 210, 210, 255 }, { 100, 100, 100, 255 }}, // 4: slate gray
    {{ 235, 209, 166, 255 }, { 165, 117, 80, 255 }},  // 5: walnut wood
    {{ 232, 235, 239, 255 }, { 125, 135, 150, 255 }}, // 6: tournament blue
    {{ 230, 215, 235, 255 }, { 130, 95, 155, 255 }},  // 7: royal purple
    {{ 65, 65, 65, 255 },    { 35, 35, 35, 255 }}     // 8: midnight
};
int selected_theme = 1;

Texture2D get_piece_texture(piece piece) {
    return pieceTextures[piece.colour][piece.id];
}

Vector2 conv_square_to_screen(square square) {
    Vector2 screen_pos = {square.col * square_width, square.row * square_height};
    return screen_pos;
}

void render_piece_to_square(piece piece, square square) {
    if (piece.id != EMPTY) {
        Texture2D piece_texture = get_piece_texture(piece);
        Vector2 screen_pos = conv_square_to_screen(square);
        DrawTextureEx(piece_texture, screen_pos, 0.0f, 0.25f, WHITE);
    }
}

void render_piece_to_pos(piece piece, Vector2 pos, float size, float rotation) {
    Texture2D piece_texture = get_piece_texture(piece);
    DrawTextureEx(piece_texture, pos, rotation, size, WHITE);
}

void draw_board_squares() {
    ClearBackground(WHITE);
    for (int y_square = 0; y_square < boardYSquares; ++y_square) {
        for (int x_square = 0; x_square < boardXSquares; ++x_square) {
            Vector2 pos = conv_square_to_screen({y_square, x_square});
            if ((y_square + x_square + 1) % 2 == 0) {
                DrawRectangle(pos.x, pos.y, square_width, square_height, themes[selected_theme-1][0]);
            } else {
                DrawRectangle(pos.x, pos.y, square_width, square_height, themes[selected_theme-1][1]);
            }
        }
    }
}

void draw_overlay_square(square square, Color color) {
    Vector2 pos = conv_square_to_screen(square);
    DrawRectangle(pos.x, pos.y, square_width, square_height, color);
}

void draw_overlay_circle(square square, Color color, float radius) {
    Vector2 pos = conv_square_to_screen(square);
    DrawCircle(pos.x + square_width / 2, pos.y + square_height / 2, radius, color);
}

void draw_board_pieces(piece boardLayout[8][8]) {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            render_piece_to_square(boardLayout[row][col], {row, col});
        }
    }
}

void overlay_these_squares(std::array<std::array<bool, 8>, 8> array, Color colour) {
    for (int legal_row = 0; legal_row < boardYSquares; ++legal_row) {
        for (int legal_col = 0; legal_col < boardXSquares; ++legal_col) {
            if (array[legal_row][legal_col]) {
                draw_overlay_square({legal_row, legal_col}, colour);
            }
        }
    }
}