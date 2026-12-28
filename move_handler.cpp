#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "chess.h"

void draw_hovered_box() {
    Vector2 mousePos = GetMousePosition();
    bool isMouseButtonPressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    if (mousePos.x < boardWidth and mousePos.x > 0 and mousePos.y < boardHeight and mousePos.y > 0) {
        square hovered_square = get_hovered_square(mousePos);
        draw_overlay_square(hovered_square, (Color){255, 0, 0, 64});
    }
}