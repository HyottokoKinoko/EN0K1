#pragma once
#include <SDL3/SDL.h>
#include "Tile.h"
#include <vector>

class TileMap {
public:
	TileMap();
	void Render(SDL_Renderer* renderer) const;
	void SetTile(int tileX, int tileY, TileType tile);

	bool IsSolid(int tileX, int tileY) const;
	TileType GetTile(int tileX, int tileY) const;
	static constexpr int TILE_SIZE = 32;
private:
	int GetIndex(int x, int y) const { return y * WIDTH + x; }

	static constexpr int WIDTH = 40;
	static constexpr int HEIGHT = 25;

	std::vector<Tile> grid;
};