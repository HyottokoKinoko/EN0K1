#include "InputManager.h"
#include "Player.h"
#include <cstring>

void InputManager::Update() {
	if (currentKeyboard != nullptr) {
		std::memcpy(lastKeyboard, currentKeyboard, sizeof(lastKeyboard));
	}
	currentKeyboard = SDL_GetKeyboardState(nullptr);

	lastMouse = currentMouse;
	currentMouse = SDL_GetMouseState(&mouseX, &mouseY);
}

bool InputManager::IsKeyHeld(SDL_Scancode key) const {
	if (!currentKeyboard || key < 0 || key >= SDL_SCANCODE_COUNT) return false;

	if (currentKeyboard[key] == true && lastKeyboard[key] == true) return true;

	return false;
}

bool InputManager::IsKeyPressed(SDL_Scancode key) const {
	if (!currentKeyboard || key < 0 || key >= SDL_SCANCODE_COUNT) return false;

	if (currentKeyboard[key] == true && lastKeyboard[key] == false) return true;

	return false;
}

bool InputManager::IsMouseHeld(int button) const {
	if ((currentMouse & SDL_BUTTON_MASK(button)) != 0 && (lastMouse & SDL_BUTTON_MASK(button)) != 0) return true;

	return false;
}

bool InputManager::IsMousePressed(int button) const {
	if ((currentMouse & SDL_BUTTON_MASK(button)) != 0 && (lastMouse & SDL_BUTTON_MASK(button)) == 0) return true;

	return false;
}