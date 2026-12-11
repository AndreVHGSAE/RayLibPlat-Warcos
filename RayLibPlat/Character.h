#pragma once
#include "raylib.h"
#include "Tile.h"
#include "Gold.h"
#include "Brick.h"
#include <vector>
class Character
{
protected:
	
	Vector3 velocity = { 0, 0 };
	float gravity = 0.2f;
	const float moveSpeed = 1.0f;
	const float jumpForce = -2;
	float size;
	bool isGrounded = false;
	bool isOnStairs = false;
	bool flip = false;

public:
	Vector2 position;

	Character(Vector2 pos, float s);
	~Character();

	void Update();
	void Draw();
	void Collision(Tile & t);
	bool CollectGold(Gold& g);

	bool isAlive();

	Rectangle GetBoxCollider();

	void ResetPos(Vector2 position);

	void Dig(std::vector<Tile*>& map);
};

