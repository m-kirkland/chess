#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "chess.h"
#include <vector>
#include <utility>

square get_hovered_square(Vector2 mousePos) {
    square square;
    square.col = std::clamp(mousePos.x / square_width, 0.0f, 7.0f);
    square.row = std::clamp(mousePos.y / square_height, 0.0f, 7.0f);
    return square;
}

void draw_hovered_box() {
    Vector2 mousePos = GetMousePosition();

    if (mousePos.x < boardWidth and mousePos.x > 0 and mousePos.y < boardHeight and mousePos.y > 0) {
        square hovered_square = get_hovered_square(mousePos);
        draw_overlay_square(hovered_square, (Color){255, 0, 0, 64});
    }
}

void hold_piece(piece piece) {
    Vector2 mousePos = GetMousePosition();
    mousePos = {mousePos.x - square_width / 2, mousePos.y - square_height / 2};
    render_piece_to_pos(piece, mousePos);
}

piece get_piece_from_square(square square, piece boardLayout[8][8]) {
    return boardLayout[square.row][square.col];
}

bool in_bounds(int row, int col) {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

struct MoveRule {
    std::vector<std::pair<int, int>> directions;
    bool isSliding;
};

MoveRule get_piece_rule(int pieceId) {
    const std::vector<std::pair<int, int>> orthogonal = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    const std::vector<std::pair<int, int>> diagonal   = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    const std::vector<std::pair<int, int>> allDirs    = {{1, 0}, {-1, 0}, {0, 1}, {0, -1},
                                                         {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    const std::vector<std::pair<int, int>> knightDirs = {{2, 1}, {2, -1}, {-2, 1}, {-2, -1},
                                                         {1, 2}, {1, -2}, {-1, 2}, {-1, -2}};

    switch (pieceId) {
        case ROOK:   return {orthogonal, true};
        case BISHOP: return {diagonal,   true};
        case QUEEN:  return {allDirs,    true};
        case KING:   return {allDirs,    false};
        case KNIGHT: return {knightDirs, false};
        default:     return {{},         false};
    }
}

std::array<std::array<bool, 8>, 8> all_legal_moves(square pos, piece piece) {
    std::array<std::array<bool, 8>, 8> legal_moves{};

    if (piece.id == PAWN) {
        int dir = (piece.colour == WHITE_PIECE) ? -1 : 1; // Flip if White moves down
        int startRow = (piece.colour == WHITE_PIECE) ? 6 : 1;

        // 1-square & 2-square forward push
        if (in_bounds(pos.row + dir, pos.col) && boardLayout[pos.row + dir][pos.col].id == EMPTY) {
            legal_moves[pos.row + dir][pos.col] = true;
            if (pos.row == startRow && boardLayout[pos.row + 2 * dir][pos.col].id == EMPTY) {
                legal_moves[pos.row + 2 * dir][pos.col] = true;
            }
        }
        // Diagonal captures
        for (int dCol : {-1, 1}) {
            int r = pos.row + dir, c = pos.col + dCol;
            if (in_bounds(r, c) && boardLayout[r][c].id != EMPTY && boardLayout[r][c].colour != piece.colour) {
                legal_moves[r][c] = true;
            }
        }
        return legal_moves;
    }

    // Unified loop for Rook, Bishop, Queen, King, and Knight
    MoveRule rule = get_piece_rule(piece.id);
    for (auto [dRow, dCol] : rule.directions) {
        int r = pos.row + dRow;
        int c = pos.col + dCol;

        while (in_bounds(r, c)) {
            if (boardLayout[r][c].id == EMPTY) {
                legal_moves[r][c] = true;
            } else {
                if (boardLayout[r][c].colour != piece.colour) {
                    legal_moves[r][c] = true;
                }
                break; // Blocked by a piece
            }
            if (!rule.isSliding) break; // Stop after 1 step for King/Knight
            r += dRow;
            c += dCol;
        }
    }

    return legal_moves;
}

void draw_legal_moves_helper(std::array<std::array<bool, 8>, 8> legal_moves) {
    for (int row = 0; row < boardYSquares; ++row) {
        for (int col = 0; col < boardXSquares; ++col) {
            if (legal_moves[row][col]) {
                square target;
                target.col = col;
                target.row = row;
                draw_overlay_circle(target, {128, 128, 128, 128});
            }
        }
    }
}

bool move_is_legal(square origin, square query, piece piece) {
    std::array<std::array<bool, 8>, 8> legal_moves = all_legal_moves(origin, piece);
    return legal_moves[query.row][query.col];
}

piece held_piece = {WHITE_PIECE, EMPTY};
square origin = {0, 0};

void move_handler() {
    square hovered = get_hovered_square(GetMousePosition());

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        origin = hovered;
        held_piece = {boardLayout[hovered.row][hovered.col].colour, boardLayout[hovered.row][hovered.col].id};
        boardLayout[hovered.row][hovered.col] = {WHITE_PIECE, EMPTY};
    }

    if (held_piece.id != EMPTY) {
        draw_legal_moves_helper(all_legal_moves(origin, held_piece));
        hold_piece(held_piece);
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        hovered = get_hovered_square(GetMousePosition());
        if (move_is_legal(origin, hovered, held_piece)) {
            boardLayout[hovered.row][hovered.col] = held_piece;
            held_piece = {WHITE_PIECE, EMPTY};
        } else {
            boardLayout[origin.row][origin.col] = held_piece;
            held_piece = {WHITE_PIECE, EMPTY};
        }
    }
}