#pragma once


#include "raylib.h"
#include <string>

namespace Render {
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 800;

    const int BOARD_SIZE = 640;
    const int SQUARE_SIZE = BOARD_SIZE / 8;
    
    const Color LIGHT_SQUARE = {240, 217, 181, 255};
    const Color DARK_SQUARE  = {181, 136, 99, 255};
    
    void DrawBoard();
    
    void Window();
}


