#include "Player.h"
#include <cmath>

Player::Player(float width, float height, float x, float y) : width(width), height(height), x(x), y(y) {

}

void Player::Update(float dt, const InputManager& input, const TileMap& map) {
	const float SPEED = 150.0f;
	const float JUMP_POWER = -450.0f;
	const float FALL_SPEED = 980.0f;
	const float ABRUPT_COEFF = 0.5f;

	vx = 0;
	vy += FALL_SPEED * dt;

	if (!jumpCutApplied && vy < 0 && !input.IsKeyHeld(SDL_SCANCODE_W) ) {
		jumpCutApplied = true;
	}

	if (jumpCutApplied && vy < 0) {
		vy *= ABRUPT_COEFF;
	}

	if (input.IsKeyHeld(SDL_SCANCODE_A)) {
		vx -= SPEED;
	}

	if (input.IsKeyHeld(SDL_SCANCODE_D)) {
		vx += SPEED;
	}

	if (input.IsKeyPressed(SDL_SCANCODE_W) && isGrounded) {
		vy = JUMP_POWER;
		isGrounded = false;
		jumpCutApplied = false;
	}

	x += vx * dt;

	int leftTile = static_cast<int>(std::floor(x / TileMap::TILE_SIZE));
	int rightTile = static_cast<int>((x + width - 0.01f) / TileMap::TILE_SIZE);

	int topTile = static_cast<int>(std::floor(y / TileMap::TILE_SIZE));
	int bottomTile = static_cast<int>((y + height - 0.01f) / TileMap::TILE_SIZE);

	for (int ty = topTile; ty <= bottomTile; ty++) {
		for (int tx = leftTile; tx <= rightTile; tx++) {
			if (map.IsSolid(tx, ty)) {
				if (vx > 0) {
					x = tx * TileMap::TILE_SIZE - width;
				}
				else if (vx < 0) {
					x = (tx + 1) * TileMap::TILE_SIZE;
				}
			}
		}
	}

	isGrounded = false;
	y += vy * dt;

	leftTile = static_cast<int>(x / TileMap::TILE_SIZE);
	rightTile = static_cast<int>((x + width - 0.01f) / TileMap::TILE_SIZE);

	topTile = static_cast<int>(y / TileMap::TILE_SIZE);
	bottomTile = static_cast<int>((y + height - 0.01f) / TileMap::TILE_SIZE);

	for (int ty = topTile; ty <= bottomTile; ty++) {
		for (int tx = leftTile; tx <= rightTile; tx++) {
			if (map.IsSolid(tx, ty)) {
				if (vy > 0) {
					y = ty * TileMap::TILE_SIZE - height;
					vy = 0.0f;
					isGrounded = true;
				}
				else if (vy < 0) {
					y = (ty + 1) * TileMap::TILE_SIZE;
				}
			}
		}
	}
}

void Player::Render(SDL_Renderer* renderer) {
	SDL_FRect rect = {
		x, y,
		width, height
	};
	SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
	SDL_RenderFillRect(renderer, &rect);
}