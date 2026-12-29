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

bool check_pawn_promotion() {
    for (int row = 0; row < boardXSquares; row += 7) {
        for (int col = 0; col < boardXSquares; ++col) {
            piece piece = boardLayout[row][col];
            if (piece.id == PAWN) {
                if (piece.colour == WHITE_PIECE) {
                    boardLayout[row][col] = {WHITE_PIECE, QUEEN};
                } else {
                    boardLayout[row][col] = {BLACK_PIECE, QUEEN};
                }
                return true;
            }
        }
    }
    return false;
}

// bool has_piece_ever_moved(piece piece) {

// }

bool white_castle_condition_met;
bool black_castle_condition_met;

void check_castle_open() { // also need to check if king and castle havent moved since start of game
    piece white_placement_required[4] = {{WHITE_PIECE, KING}, {}, {}, {WHITE_PIECE, ROOK}};

    white_castle_condition_met = boardLayout[7][4].id == white_placement_required[0].id
                              && boardLayout[7][5].id == white_placement_required[1].id
                              && boardLayout[7][6].id == white_placement_required[2].id
                              && boardLayout[7][7].id == white_placement_required[3].id;

    piece black_placement_required[4] = {{BLACK_PIECE, KING}, {}, {}, {BLACK_PIECE, ROOK}};

    black_castle_condition_met = boardLayout[0][4].id == black_placement_required[0].id
                              && boardLayout[0][5].id == black_placement_required[1].id
                              && boardLayout[0][6].id == black_placement_required[2].id
                              && boardLayout[0][7].id == black_placement_required[3].id;
}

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

    if (piece.colour == WHITE_PIECE and turn % 2 == 0 or piece.colour == BLACK_PIECE and turn % 2 == 1) {
        if (!white_in_check and !black_in_check) {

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
        }

        if (piece.id == KING) {
            if (white_castle_condition_met and piece.colour == WHITE_PIECE) { // castle
                legal_moves[7][6] = true;
            } else if (black_castle_condition_met and piece.colour == BLACK_PIECE) {
                legal_moves[0][6] = true;
            }

            for (int row = 0; row < boardYSquares; ++row) {                 // blocks self-check
                for (int col = 0; col < boardXSquares; ++col) {
                    if (piece.colour == WHITE_PIECE and all_black_legal_moves[row][col]) {
                        legal_moves[row][col] = false;
                    } else if (piece.colour == BLACK_PIECE and all_white_legal_moves[row][col]) {
                        legal_moves[row][col] = false;
                    }
                }
            }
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
                Vector2 pos = conv_square_to_screen(target);
                draw_overlay_circle(target, {80, 80, 80, 100}, (square_width + square_height) / 12);
            }
        }
    }
}

void draw_last_move(square last_move_to, square last_move_from) {
    draw_overlay_square(last_move_to, {253, 249, 0, 128});
    draw_overlay_square(last_move_from, {253, 249, 0, 64});
}

bool move_is_legal(square origin, square query, piece piece) {
    std::array<std::array<bool, 8>, 8> legal_moves = all_legal_moves(origin, piece);
    return legal_moves[query.row][query.col];
}

std::array<std::array<bool, 8>, 8> compute_all_legal_moves_of(int side) {
    std::array<std::array<bool, 8>, 8> legal{};
    for (int row = 0; row < boardYSquares; ++row) {
        for (int col = 0; col < boardXSquares; ++col) {
            piece piece = boardLayout[row][col];
            if (piece.colour == side) {
                std::array<std::array<bool, 8>, 8> this_piece_legal_moves = all_legal_moves({row, col}, piece);
                for (int this_row = 0; this_row < boardYSquares; ++this_row) {
                    for (int this_col = 0; this_col < boardXSquares; ++this_col) {
                        legal[this_row][this_col] |= this_piece_legal_moves[this_row][this_col];
                    }
                }
            }
        }
    }
    return legal;
}

square find_king(int colour) {
    for (int row = 0; row < boardXSquares; ++row) {
        for (int col = 0; col < boardYSquares; ++col) {
            if (boardLayout[row][col].id == KING and boardLayout[row][col].colour == colour) {
                return (square){row, col};
            }
        }
    }
}

bool white_in_check;
bool black_in_check;

void handle_check() {
    square white_king_pos = find_king(WHITE_PIECE);
    square black_king_pos = find_king(BLACK_PIECE);
    if (all_black_legal_moves[white_king_pos.row][white_king_pos.col]) {
        white_in_check = true;
    } else if (all_white_legal_moves[black_king_pos.row][black_king_pos.col]) {
        black_in_check = true;
    } else {
        white_in_check = false;
        black_in_check = false;
    }
}

std::string move_notation(piece piece, square square) {
    char p;
    switch(piece.id) {
        case PAWN: p = {}; break;
        case ROOK: p = 'r'; break;
        case KNIGHT: p = 'n'; break;
        case BISHOP: p = 'b'; break;
        case QUEEN: p = 'q'; break;
        case KING: p = 'k'; break;
    }
    if (piece.colour == WHITE_PIECE) {
        p = std::toupper(p);
    }

    char alpha;
    switch(square.col) {
        case 0: alpha = 'a'; break;
        case 1: alpha = 'b'; break;
        case 2: alpha = 'c'; break;
        case 3: alpha = 'd'; break;
        case 4: alpha = 'e'; break;
        case 5: alpha = 'f'; break;
        case 6: alpha = 'g'; break;
        case 7: alpha = 'h'; break;
    }
    char num = '8' - square.row;
    std::string notation = {p, alpha, num};
    return notation;
}

int turn;

piece held_piece = {WHITE_PIECE, EMPTY};
square origin = {0, 0};

square last_move_from = {-1, -1};
square last_move_to = {-1, -1};
piece last_move_piece;

std::array<std::array<bool, 8>, 8> legal_moves;
std::array<std::array<bool, 8>, 8> all_black_legal_moves = compute_all_legal_moves_of(BLACK_PIECE);
extern std::array<std::array<bool, 8>, 8> all_white_legal_moves = compute_all_legal_moves_of(WHITE_PIECE);

bool castle_is_open;

Sound sfx;

void draw_check_helper() {
    if (white_in_check) {
        draw_overlay_circle(find_king(WHITE_PIECE), { 255, 255, 0, 200 }, (square_width + square_height) / 4.5f);
    } 
    if (black_in_check) {
        draw_overlay_circle(find_king(BLACK_PIECE), { 255, 255, 0, 200 }, (square_width + square_height) / 4.5f);
    }
}

void move_handler() {
    square hovered = get_hovered_square(GetMousePosition());

    if (boardLayout[hovered.row][hovered.col].id == EMPTY) {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    } else {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) and boardLayout[hovered.row][hovered.col].id != EMPTY) {
        origin = hovered;
        held_piece = {boardLayout[hovered.row][hovered.col].colour, boardLayout[hovered.row][hovered.col].id};
        legal_moves = all_legal_moves(origin, held_piece);
        boardLayout[hovered.row][hovered.col] = {WHITE_PIECE, EMPTY};
    }

    if (held_piece.id != EMPTY) {
        draw_overlay_square(origin, {253, 249, 0, 64});
        draw_legal_moves_helper(legal_moves);
        hold_piece(held_piece);
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) and held_piece.id != EMPTY) {
        hovered = get_hovered_square(GetMousePosition());
        if (move_is_legal(origin, hovered, held_piece)) { // important
            sfx = SFX_moveSelf;
            if (boardLayout[hovered.row][hovered.col].id != EMPTY) { // if captured - needs to note captured pieces
                sfx = SFX_capture;
            }
            if (held_piece.id == KING) { // handle castling
                if (held_piece.colour == WHITE_PIECE and white_castle_condition_met) {
                    boardLayout[7][5] = {WHITE_PIECE, ROOK};
                    boardLayout[7][7] = {WHITE_PIECE, EMPTY};
                    sfx = SFX_castle;
                } if (held_piece.colour == BLACK_PIECE and black_castle_condition_met) {
                    boardLayout[0][5] = {BLACK_PIECE, ROOK};
                    boardLayout[0][7] = {BLACK_PIECE, EMPTY};
                    sfx = SFX_castle;
                }
            }

            last_move_from = origin;
            last_move_to = hovered;
            last_move_piece = held_piece;
            boardLayout[hovered.row][hovered.col] = held_piece;
            held_piece = {WHITE_PIECE, EMPTY};

            if (check_pawn_promotion()) sfx = SFX_promote;
            PlaySound(sfx);

            check_castle_open();
            all_black_legal_moves = compute_all_legal_moves_of(BLACK_PIECE);
            all_white_legal_moves = compute_all_legal_moves_of(WHITE_PIECE);
            handle_check();

            turn += 1;
            std::cout << turn << ". " << move_notation(last_move_piece, last_move_to) << std::endl;
        } else {
            boardLayout[origin.row][origin.col] = held_piece;
            held_piece = {WHITE_PIECE, EMPTY};
        }
    }
}