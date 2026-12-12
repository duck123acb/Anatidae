#pragma once


#include "raylib.h"
#include "engine/board_representation/board.h"
#include <string>

const int BOARD_SIZE = 800;
const int SQUARE_SIZE = BOARD_SIZE / 8;

// Keeping in case of different UI
// const int SCREEN_WIDTH = 800;
// const int SCREEN_HEIGHT = 800;


const Color LIGHT_SQUARE = {240, 217, 181, 255};
const Color DARK_SQUARE  = {181, 136, 99, 255};
    
class Renderer {
public:
    Renderer(const Board& board);

    void Window();
    
private:
    void DrawBoard();
    const Board& board;
};
