#include <iostream>
#include "uci/uci.h"
#include "raylib.h"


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

    //start raylib

    return 0;
}