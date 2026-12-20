#include <iostream>
#include "engine/board_representation/piecetype.h"
#include "raylib.h"
#include "uci/uci.h"
#include "engine/board_representation/board.h"
#include "renderer/renderer.h"


int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) { 
        std::string arg = argv[i];

        if (arg == "-u" || arg == "--uci") {
            UCI::loop();
            return 0;
        } else {
            std::cout << "Unknown argument: " << arg << "\n";
        }
    }

    Board board;
    Renderer renderer(board);

    board.print(WHITE_PAWN);

    renderer.Window();

    return 0;
}