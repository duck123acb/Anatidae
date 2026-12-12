
#include "render.h"

const char* board[8][8] = {
        {"r", "n", "b", "q", "k", "b", "n", "r"},
        {"p", "p", "p", "p", "p", "p", "p", "p"},
        {"",  "",  "",  "",  "",  "",  "",  ""},
        {"",  "",  "",  "",  "",  "",  "",  ""},
        {"",  "",  "",  "",  "",  "",  "",  ""},
        {"",  "",  "",  "",  "",  "",  "",  ""},
        {"P", "P", "P", "P", "P", "P", "P", "P"},
        {"R", "N", "B", "Q", "K", "B", "N", "R"}
    };
    

void Render::DrawBoard() {
    int offsetX = (SCREEN_WIDTH - BOARD_SIZE) / 2;
    int offsetY = (SCREEN_HEIGHT - BOARD_SIZE) / 2;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {

            int x = offsetX + col * SQUARE_SIZE;
            int y = offsetY + row * SQUARE_SIZE;

            Color squareColor =
                (row + col) % 2 == 0
                ? LIGHT_SQUARE
                : DARK_SQUARE;

            DrawRectangle(
                x, y,
                SQUARE_SIZE, SQUARE_SIZE,
                squareColor
            );

            // Draw pieces
            if (board[row][col][0] != '\0') {

                bool white = board[row][col][0] >= 'A'
                          && board[row][col][0] <= 'Z';

                Color pieceColor = white
                    ? RAYWHITE
                    : BLACK;

                Color outlineColor = white
                    ? BLACK
                    : RAYWHITE;

                const char* piece = board[row][col];

                int fontSize = 52;

                int textWidth = MeasureText(piece, fontSize);

                DrawText(
                    piece,
                    x + (SQUARE_SIZE - textWidth) / 2,
                    y + (SQUARE_SIZE - fontSize) / 2,
                    fontSize,
                    outlineColor
                );

                DrawText(
                    piece,
                    x + (SQUARE_SIZE - textWidth) / 2 + 2,
                    y + (SQUARE_SIZE - fontSize) / 2 + 2,
                    fontSize - 4,
                    pieceColor
                );
            }
        }
    }
}

void Render::Window() {

    InitWindow(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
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