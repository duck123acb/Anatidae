#include "renderer.h"

Renderer::Renderer(const Board& board) : board(board) {}


void Renderer::DrawBoard() {

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {

            int x = col * SQUARE_SIZE;
            int y = row * SQUARE_SIZE;

            Color squareColor =
                (row + col) % 2 == 0
                ? LIGHT_SQUARE
                : DARK_SQUARE;

            DrawRectangle(
                x, y,
                SQUARE_SIZE, SQUARE_SIZE,
                squareColor
            );

            // TODO: Draw pieces
            
        }
    }
}

void Renderer::Window() {

    InitWindow(
        BOARD_SIZE, // SCREEN_WIDTH
        BOARD_SIZE, // SCREEN_HEIGHT
        "Anatidae - Chess Engine"
    );

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground({35, 35, 35, 255});

        DrawBoard();

        EndDrawing();
    }

    CloseWindow();
}