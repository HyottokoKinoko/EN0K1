#include "Game.h"
#include <SDL3/SDL_main.h>
#include <iostream>

int main(int argc, char* argv[]) {
    Game game;
    if (game.Init("My Game", 1280, 960)) {
        game.Run();
    }

    return 0;
}