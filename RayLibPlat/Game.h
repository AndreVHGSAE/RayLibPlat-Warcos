#pragma once
#include <raylib.h>
#include "Tile.h"
#include "Character.h"
#include <vector>
#include "Brick.h"
#include "Wall.h"
#include "Stairs.h"
#include "Gold.h"
#include "Enemy.h"

class Game
{
private:
	Tile* Tile1;
	Character* Player;
	Enemy* Enemy1;

	bool playing = false;
	const int screenWidth = 800;
	const int screenHeight = 600;

	Vector2 ballPos;

	std::vector<Tile*> map;
	std::vector<Gold*> coins;
	std::vector<Enemy*> enemy;

	bool runGame = false;

	int points = 0;
	int HP = 1000000;
public:
	Game();
	~Game();

	void InitGame();
	void Update();
	void Draw();
	bool IsPlaying() { return WindowShouldClose(); }
};

