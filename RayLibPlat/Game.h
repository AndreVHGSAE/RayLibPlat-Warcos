#pragma once
#include <raylib.h>
#include "Tile.h"
#include "Character.h"
#include "Player.h"
#include <vector>
#include "Brick.h"
#include "Wall.h"
#include "Stairs.h"
#include "Gold.h"
#include "Enemy.h"
#include "InvisFlip.h"
#include <iostream>

class Game
{
private:
	Tile* Tile1;
	Character* m_Player;
	Enemy* Enemy1;

	bool playing = false;
	const int screenWidth = 800;
	const int screenHeight = 600;

	Vector2 ballPos;

	std::vector<Tile*> map;
	std::vector<Gold*> coins;
	std::vector<Enemy*> enemy;

	bool runGame = false;
	bool winGame = false;
	bool loseGame = false;

	int points = 0;
	int HP = 10;

	int coinCount = 0;
public:
	Game();
	~Game();

	void InitGame();
	void Update();
	void Draw();
	bool IsPlaying() { return WindowShouldClose(); }

	void ResetGame();
};

