#pragma once
#include <SDL3/SDL.h>

class InputManager {
public:
	void Update();

	bool IsKeyHeld(SDL_Scancode key) const;
	bool IsKeyPressed(SDL_Scancode key) const;

	bool IsMouseHeld(int button) const;
	bool IsMousePressed(int button) const;

	float GetMouseX() const { return mouseX; }
	float GetMouseY() const { return mouseY; }
private:
	const bool* currentKeyboard = nullptr;
	bool lastKeyboard[SDL_SCANCODE_COUNT] = { false };

	float mouseX = 0.0f;
	float mouseY = 0.0f;
	SDL_MouseButtonFlags currentMouse = 0;
	SDL_MouseButtonFlags lastMouse = 0;
};