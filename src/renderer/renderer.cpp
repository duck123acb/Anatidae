#include "renderer.h"

Renderer::Renderer(const Board& board) : board(board) {}


void Renderer::DrawBoard() {

    // draw squares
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
        }
    }

    // draw pieces
    for (int piece = 0; piece < 12; piece++) {

        Bitboard bitboard = board.getBitboard(
            static_cast<PieceType>(piece)
        );

        while (bitboard) {
            int square = __builtin_ctzll(bitboard); // get the index of the least significant set bit

            int row = square / 8;
            int col = square % 8;

            int x = col * SQUARE_SIZE;
            int y = row * SQUARE_SIZE;

            // TODO: draw the appropriate piece sprite

            bitboard &= bitboard - 1; // remove the processed bit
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