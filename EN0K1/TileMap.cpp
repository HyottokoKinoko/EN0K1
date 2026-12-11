#include "TileMap.h"
#include "Tile.h"

TileMap::TileMap() : grid(WIDTH* HEIGHT) {
	for (int y = 10; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if (y <= 15) {
				Tile block;
				block.foreground = TileType::Dirt;
				block.health = 3;

				grid[GetIndex(x, y)] = block;
			}
			else if (y <= 23) {
				Tile block;
				block.foreground = TileType::Rock;
				block.health = 3;

				grid[GetIndex(x, y)] = block;
			}
			else if (y == HEIGHT - 1) {
				Tile block;
				block.foreground = TileType::Bedrock;
				block.health = -1;

				grid[GetIndex(x, y)] = block;
			}
		}
	}
	
	TileMap::SetTile(8, 7, TileType::Rock);
	TileMap::SetTile(8, 8, TileType::Rock);
	TileMap::SetTile(8, 9, TileType::Rock);

	TileMap::SetTile(12, 6, TileType::Rock);
	TileMap::SetTile(12, 7, TileType::Rock);
	TileMap::SetTile(12, 8, TileType::Rock);
	TileMap::SetTile(12, 9, TileType::Rock);

	TileMap::SetTile(17, 5, TileType::Rock);
	TileMap::SetTile(16, 6, TileType::Rock);
	TileMap::SetTile(15, 7, TileType::Rock);
}

void drawBlock(SDL_Renderer* renderer, int x, int y, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
	SDL_FRect block = {
		static_cast<float>(x * TileMap::TILE_SIZE),
		static_cast<float>(y * TileMap::TILE_SIZE),
		static_cast<float>(TileMap::TILE_SIZE),
		static_cast<float>(TileMap::TILE_SIZE)
	};

	SDL_SetRenderDrawColor(renderer, r, g, b, a);
	SDL_RenderFillRect(renderer, &block);

	SDL_SetRenderDrawColor(renderer, r / 2, g / 2, b / 2, a);
	SDL_RenderRect(renderer, &block);
}

void TileMap::Render(SDL_Renderer* renderer) const {
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			const Tile& block = grid[GetIndex(x, y)];

			if (block.foreground == TileType::Air) continue;

			switch (block.foreground) {
				case TileType::Dirt:
					//139, 69, 19, 255
					drawBlock(renderer, x, y, 139, 69, 19, 255);
					break;
				case TileType::Rock:
					//128, 128, 128, 255
					drawBlock(renderer, x, y, 128, 128, 128, 255);
					break;
				case TileType::Bedrock:
					//40, 40, 40, 255
					drawBlock(renderer, x, y, 40, 40, 40, 255);
					break;
			}
		}
	}
}

void TileMap::SetTile(int tileX, int tileY, TileType tile) {
	if (tileX < 0 || tileX >= WIDTH || tileY < 0 || tileY >= HEIGHT) return;

	grid[GetIndex(tileX, tileY)].foreground = tile;
	
	switch (tile) {
		case(TileType::Air):
			grid[GetIndex(tileX, tileY)].health = 0;
			break;
		case(TileType::Bedrock):
			grid[GetIndex(tileX, tileY)].health = -1;
			break;
		default:
			grid[GetIndex(tileX, tileY)].health = 3;
			break;
	}
}

bool TileMap::IsSolid(int tileX, int tileY) const {
	if (tileX < 0 || tileX >= WIDTH || tileY < 0 || tileY >= HEIGHT) return true;

	return grid[GetIndex(tileX, tileY)].foreground != TileType::Air;
}

TileType TileMap::GetTile(int tileX, int tileY) const {
	if (tileX < 0 || tileX >= WIDTH || tileY < 0 || tileY >= HEIGHT) return TileType::Air;
	return grid[GetIndex(tileX, tileY)].foreground;
}