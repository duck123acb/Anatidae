#include <iostream>
#include "raylib.h"
#include "uci/uci.h"
#include "render/render.h"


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

    Render::Window();

    return 0;
}