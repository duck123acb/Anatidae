#include <string>
#include "renderer.h"
#include "raylib.h"

Renderer::Renderer(const Board& board) : board(board) {}

Texture2D Renderer::spriteSheet;

void Renderer::DrawBoard() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {

            int x = col * SQUARE_SIZE;
            int y = row * SQUARE_SIZE;

            std::string sq_str;
            sq_str += files[col];
            sq_str += std::to_string(8 - row);
            const char* square = sq_str.c_str();

            bool isLightSquare = (row + col) % 2 == 0;
            Color squareColor = isLightSquare ? LIGHT_SQUARE : DARK_SQUARE;
            Color textColor = isLightSquare ? DARK_SQUARE : LIGHT_SQUARE;

            DrawRectangle(x, y, SQUARE_SIZE, SQUARE_SIZE, squareColor);
            DrawText(square, x + 5, y + 5, 16, textColor);
        }
    }
}

void Renderer::DrawPieces() {
    for (int piece = 0; piece < 12; piece++) {

        Bitboard bitboard = board.getBitboard(static_cast<PieceType>(piece));

        while (bitboard) {
            int square = __builtin_ctzll(bitboard); // get the index of the least significant set bit

            int row = 7 - (square / 8);
            int col = square % 8;
            float x = col * SQUARE_SIZE;
            float y = row * SQUARE_SIZE;
            Rectangle destRec = { x, y, (float)SQUARE_SIZE, (float)SQUARE_SIZE };

            int spriteColumn = piece % 6;
            int spriteRow = piece / 6;
            Rectangle spriteSourceRec = { defaultSourceRec.width * spriteColumn, defaultSourceRec.height * spriteRow, defaultSourceRec.width, defaultSourceRec.height };

            DrawTexturePro(spriteSheet, spriteSourceRec, destRec, { 0, 0 }, 0.0f, WHITE);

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
    GenTextureMipmaps(&spriteSheet);
    SetTextureFilter(spriteSheet, TEXTURE_FILTER_BILINEAR);

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground({ 35, 35, 35, 255 });

        DrawBoard();
        DrawPieces();

        EndDrawing();
    }
    
    UnloadTexture(spriteSheet);

    CloseWindow();
}