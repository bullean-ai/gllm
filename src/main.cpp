#include "GameEngine.h"
#include <iostream>

int main() {
    std::cout << "Starting 3D Game Engine..." << std::endl;

    Engine::Engine engine;

    if (engine.Initialize()) {
        engine.Run();
    } else {
        std::cerr << "Failed to initialize the game engine!" << std::endl;
        return -1;
    }

    std::cout << "Game Engine terminated." << std::endl;
    return 0;
}