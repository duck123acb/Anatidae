#include "renderer.h"
#include "raylib.h"

Renderer::Renderer(const Board& board) : board(board) {}

Texture2D Renderer::spriteSheet;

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
        }
    }
}

void Renderer::DrawPieces() {
    for (int piece = 0; piece < 12; piece++) {

        Bitboard bitboard = board.getBitboard(static_cast<PieceType>(piece));

        while (bitboard) {
            int square = __builtin_ctzll(bitboard); // get the index of the least significant set bit

            int row = square / 8;
            int col = square % 8;
            float x = col * SQUARE_SIZE;
            float y = row * SQUARE_SIZE;
            Rectangle destRec = { x, y, (float)SQUARE_SIZE, (float)SQUARE_SIZE };

            int spriteColumn = piece % 5;
            int spriteRow = piece / 5;
            Rectangle spriteSourceRec { defaultSourceRec.x + defaultSourceRec.width * spriteColumn, defaultSourceRec.height * row, defaultSourceRec.width, defaultSourceRec.height }; // if piece is higher than 4, it is black (need to shift down 1 and adjust the x)

            DrawTexturePro(spriteSheet, defaultSourceRec, destRec, {0, 0}, 0.0f, WHITE);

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

    spriteSheet = LoadTexture("assets/3840px-Chess_Pieces_Sprite.svg.png");

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground({35, 35, 35, 255});

        DrawBoard();
        DrawPieces();

        EndDrawing();
    }
    
    UnloadTexture(spriteSheet);

    CloseWindow();
}