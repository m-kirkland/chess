#include "chess.h"

Texture2D pieceTextures[2][7];

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_TOPMOST); // important
    InitWindow(screenWidth, screenHeight, "chess");
    SetTargetFPS(60);

    pieceTextures[BLACK_PIECE][BISHOP] = LoadTexture("pieces/bishop-b.png"); // load textures
    pieceTextures[WHITE_PIECE][BISHOP] = LoadTexture("pieces/bishop-w.png");
    pieceTextures[BLACK_PIECE][KING] = LoadTexture("pieces/king-b.png");
    pieceTextures[WHITE_PIECE][KING] = LoadTexture("pieces/king-w.png");
    pieceTextures[BLACK_PIECE][KNIGHT] = LoadTexture("pieces/knight-b.png");
    pieceTextures[WHITE_PIECE][KNIGHT] = LoadTexture("pieces/knight-w.png");
    pieceTextures[BLACK_PIECE][PAWN] = LoadTexture("pieces/pawn-b.png");
    pieceTextures[WHITE_PIECE][PAWN] = LoadTexture("pieces/pawn-w.png");
    pieceTextures[BLACK_PIECE][QUEEN] = LoadTexture("pieces/queen-b.png");
    pieceTextures[WHITE_PIECE][QUEEN] = LoadTexture("pieces/queen-w.png");
    pieceTextures[BLACK_PIECE][ROOK] = LoadTexture("pieces/rook-b.png");
    pieceTextures[WHITE_PIECE][ROOK] = LoadTexture("pieces/rook-w.png");

    piece piece_layout[8][8] = {
        {{BLACK_PIECE, ROOK}, {BLACK_PIECE, KNIGHT}, {BLACK_PIECE, BISHOP}, {BLACK_PIECE, QUEEN}, {BLACK_PIECE, KING}, {BLACK_PIECE, BISHOP}, {BLACK_PIECE, KNIGHT}, {BLACK_PIECE, ROOK}},
        {{BLACK_PIECE, PAWN}, {BLACK_PIECE, PAWN}, {BLACK_PIECE, PAWN}, {BLACK_PIECE, PAWN}, {BLACK_PIECE, PAWN}, {BLACK_PIECE, PAWN}, {BLACK_PIECE, PAWN}, {BLACK_PIECE, PAWN}},
        {},
        {},
        {},
        {},
        {{WHITE_PIECE, PAWN}, {WHITE_PIECE, PAWN}, {WHITE_PIECE, PAWN}, {WHITE_PIECE, PAWN}, {WHITE_PIECE, PAWN}, {WHITE_PIECE, PAWN}, {WHITE_PIECE, PAWN}, {WHITE_PIECE, PAWN}},
        {{WHITE_PIECE, ROOK}, {WHITE_PIECE, KNIGHT}, {WHITE_PIECE, BISHOP}, {WHITE_PIECE, QUEEN}, {WHITE_PIECE, KING}, {WHITE_PIECE, BISHOP}, {WHITE_PIECE, KNIGHT}, {WHITE_PIECE, ROOK}}
    };

    while (!WindowShouldClose()) { // main loop
        BeginDrawing();

        draw_board_squares();
        draw_hovered_box();
        draw_board_pieces(piece_layout);

        EndDrawing();
    }

    for (int colour = 0; colour < 2; ++colour) { // unload textures
        for (int id = 0; id < 7; ++id) {
            UnloadTexture(pieceTextures[colour][id]);
        }
    }

    CloseWindow();

    return 0;
}
