#pragma once
#include <SDL3/SDL.h>
#include "InputManager.h"

class Game {
public:
	bool Init(const char* title, int width, int height);
	void Run();
	~Game();
private:
	float deltaTime = 0.0f;
	bool isRunning = false;
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	InputManager input;

	void HandleEvents();
	void Update(float dt);
	void Render();
	void Clean();
};