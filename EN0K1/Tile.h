#pragma once

enum class TileType {
	Air = 0,
	Dirt = 1,
	Rock = 2,
	Bedrock = 3
};

struct Tile {
	TileType foreground = TileType::Air;
	TileType background = TileType::Air;
	int health = 0;
};