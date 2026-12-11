#include "Game.h"
#include "Player.h"
#include "TileMap.h"
#include <string>

Player player{ 32.0f, 32.0f, 100.0f, 100.0f };
TileMap map;


// handler initialization
bool Game::Init(const char* title, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(title, width, height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Quit();
        return false;
    }

    if (!SDL_SetRenderVSync(renderer, 1)) {
        Clean();
        SDL_Quit();

        return false;
    }

    isRunning = true;
    return true;
}

// main loop [TAG:LOOP]
void Game::Run() {
    if (!isRunning) {
        return;
    }

    Uint64 lastTime = SDL_GetTicksNS();

    while (isRunning) {
        // delta calculation
        Uint64 currentTime = SDL_GetTicksNS();
        deltaTime = (currentTime - lastTime) / 1e9f;
        lastTime = currentTime;

        if (deltaTime > 0.05f) deltaTime = 0.05f;

        input.Update();
        HandleEvents();
        Update(deltaTime);
        Render();
    }
}

// handling events, such as keyboard, mouse, etc [TAG:EVENTS]
void Game::HandleEvents() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) isRunning = false;
    }
}

// game logic here, physics, calculations, etc [TAG:UPDATE]
void Game::Update(float dt) {
    player.Update(dt, input, map);

    float fps = 1.0f / dt;
    SDL_SetWindowTitle(window, ("FPS: " + std::to_string(fps)).c_str());
}

// graphics rendering [TAG:RENDER]
void Game::Render() {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    map.Render(renderer);
    player.Render(renderer);

    SDL_RenderPresent(renderer);
}

// safe exit and destructor
void Game::Clean() {
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
}

Game::~Game() {
    Clean();
    SDL_Quit();
}