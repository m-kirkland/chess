#include <string>
#include "chess.h"

Texture2D pieceTextures[2][7];
Sound SFX_moveSelf;
Sound SFX_capture;
Sound SFX_promote;
Sound SFX_castle;

piece boardLayout[8][8];

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_TOPMOST); // important
    InitWindow(screenWidth, screenHeight, "chess");
    InitAudioDevice();
    SetTargetFPS(60);

    SFX_moveSelf = LoadSound("assets/audio/move-self.mp3"); // load
    SFX_capture = LoadSound("assets/audio/capture.mp3");
    SFX_promote = LoadSound("assets/audio/promote.mp3");
    SFX_castle = LoadSound("assets/audio/castle.mp3");

    int pieces_theme = 1;
    std::string pieces_theme_path = "assets/pieces/";
    switch (pieces_theme) {
        default:
            case 1: pieces_theme_path = pieces_theme_path + "original/"; break; // 1. original
        case 2: pieces_theme_path = pieces_theme_path + "caliente/"; break;     // 2. caliente
        case 3: pieces_theme_path = pieces_theme_path + "maestro/"; break;      // 3. maestro
        case 4: pieces_theme_path = pieces_theme_path + "pixel/"; break;        // 4. pixel
        case 5: pieces_theme_path = pieces_theme_path + "rhosgfx/"; break;      // 5. rhosgfx
        case 6: pieces_theme_path = pieces_theme_path + "staunty/"; break;      // 6. staunty
    }
    pieceTextures[BLACK_PIECE][BISHOP] = LoadTexture((pieces_theme_path + "bishop-b.png").c_str()); 
    pieceTextures[WHITE_PIECE][BISHOP] = LoadTexture((pieces_theme_path + "bishop-w.png").c_str());
    pieceTextures[BLACK_PIECE][KING] = LoadTexture((pieces_theme_path + "king-b.png").c_str());
    pieceTextures[WHITE_PIECE][KING] = LoadTexture((pieces_theme_path + "king-w.png").c_str());
    pieceTextures[BLACK_PIECE][KNIGHT] = LoadTexture((pieces_theme_path + "knight-b.png").c_str());
    pieceTextures[WHITE_PIECE][KNIGHT] = LoadTexture((pieces_theme_path + "knight-w.png").c_str());
    pieceTextures[BLACK_PIECE][PAWN] = LoadTexture((pieces_theme_path + "pawn-b.png").c_str());
    pieceTextures[WHITE_PIECE][PAWN] = LoadTexture((pieces_theme_path + "pawn-w.png").c_str());
    pieceTextures[BLACK_PIECE][QUEEN] = LoadTexture((pieces_theme_path + "queen-b.png").c_str());
    pieceTextures[WHITE_PIECE][QUEEN] = LoadTexture((pieces_theme_path + "queen-w.png").c_str());
    pieceTextures[BLACK_PIECE][ROOK] = LoadTexture((pieces_theme_path + "rook-b.png").c_str());
    pieceTextures[WHITE_PIECE][ROOK] = LoadTexture((pieces_theme_path + "rook-w.png").c_str());

    std::string FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR"; // base
    FEN = "r3r1k1/pp3pbp/1qp1b1p1/2B5/2BP4/Q1n2N2/P4PPP/3R1K1R"; // gotc
    FEN_to_board(FEN);

    for (auto &colour : pieceTextures) { // smooth downscaling
        for (Texture2D &texture : colour) {
            if (texture.id == 0) continue;
            GenTextureMipmaps(&texture);
            SetTextureFilter(texture, TEXTURE_FILTER_TRILINEAR);
        }
    }

    while (!WindowShouldClose()) { // main loop
        BeginDrawing();


        draw_board_squares();
        // draw_hovered_box();
        draw_last_move(last_move_to, last_move_from);

        handle_check();
        draw_check_helper();

        // overlay_these_squares(all_black_legal_moves, RED); //     ** debug
        // overlay_these_squares(all_white_legal_moves, BLUE); //     ** debug

        draw_board_pieces(boardLayout);

        move_handler();


        EndDrawing();
    }

    for (int colour = 0; colour < 2; ++colour) { // unload
        for (int id = 0; id < 7; ++id) {
            UnloadTexture(pieceTextures[colour][id]);
        }
    }
    UnloadSound(SFX_moveSelf);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
