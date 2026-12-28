#pragma once
#include <raylib.h>

const int screenWidth = 512; // 720 for side bar
const int screenHeight = 512;
const int boardWidth = 512;
const int boardHeight = 512;
const int boardXSquares = 8;
const int boardYSquares = 8;
const float square_height = boardHeight / boardYSquares;
const float square_width = boardWidth / boardXSquares;

enum PieceColour { WHITE_PIECE = 0, BLACK_PIECE = 1};
enum PieceType   { EMPTY = 0, PAWN = 1, ROOK = 2, KNIGHT = 3, BISHOP = 4, QUEEN = 5, KING = 6 };

struct square { int row, col; };
struct piece { int colour, id; };

extern Texture2D pieceTextures[2][7];
extern piece boardLayout[8][8];

void draw_board_squares();
void draw_board_pieces(piece boardLayout[8][8]);
void draw_overlay_square(square square, Color color);
void draw_overlay_circle(square square, Color color);
square get_hovered_square(Vector2 mousePos);
void draw_hovered_box();
void render_piece_to_pos(piece piece, Vector2 pos, float size = 0.25f, float rotation = 0.0f);
void move_handler();