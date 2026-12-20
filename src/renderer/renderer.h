#pragma once

#include <string>
#include "raylib.h"
#include "engine/board_representation/board.h"

const int BOARD_SIZE = 800;
const int SQUARE_SIZE = BOARD_SIZE / 8;

// Keeping in case of different UI
// const int SCREEN_WIDTH = 800;
// const int SCREEN_HEIGHT = 800;


const Color LIGHT_SQUARE = { 240, 217, 181, 255 };
const Color DARK_SQUARE  = { 181, 136, 99, 255 };

// spritesheet is 3840x1280
// 3840/6, 1280/2
const Rectangle defaultSourceRec { 0.0f, 0.0f, 640.0f, 640.0f};
static const char* files = "ABCDEFGH"; 

class Renderer {
public:
    Renderer(const Board& board);

    void Window();
    
private:
    static Texture2D spriteSheet;
    void DrawBoard();
    void DrawPieces();
    const Board& board;
};
