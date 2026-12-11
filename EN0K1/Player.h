#pragma once
#include <SDL3/SDL.h>
#include "InputManager.h"
#include "TileMap.h"

class Player {
public:
	Player(float width, float height, float x, float y);
	void Update(float dt, const InputManager& input, const TileMap& map);
	void Render(SDL_Renderer* renderer);

	float GetPositionX() const { return x; }
	float GetPositionY() const { return y; }
	float GetVelocityX() const { return vx; }
	float GetVelocityY() const { return vy; }
	float GetWidth() const { return width; }
	float GetHeight() const { return height; }
	bool IsGrounded() const { return isGrounded; }
private:
	float width = 31.0f, height = 31.0f;
	float x = 0.0f, y = 0.0f;
	float vx = 0.0f, vy = 0.0f;
	bool isGrounded = false;
	bool jumpCutApplied = false;
};