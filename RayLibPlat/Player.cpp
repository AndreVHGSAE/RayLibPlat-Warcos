#include "Player.h"

Player::Player(float x, float y, float size)
:Character({x, y}, size)
{


}

Player::~Player()
{
}


void Player::Dig(std::vector<Tile*>& map)
{
	int dir = 0;
	if (IsKeyPressed(KEY_Z)) dir = -1;
	if (IsKeyPressed(KEY_X)) dir = 1;
	if (dir == 0 || !isGrounded) return;

	Vector2 probe = { position.x + size / 2 + dir * size, position.y + size + size / 2 };
	for (Tile* t : map)
	{
		if (t->GetType() == TileType::Brick && CheckCollisionPointRec(probe, t->GetBoxCollider()))
		{
			static_cast<Brick*>(t)->Dig();
		}
	}
}

void Player::Update()
{
	isGrounded = false;
	if (IsKeyDown(KEY_A))
	{
		velocity.x = -moveSpeed;
	}
	else if (IsKeyReleased(KEY_A))
	{
		velocity.x = 0;
	}
	velocity.y += gravity;
	if (IsKeyDown(KEY_D))
	{
		velocity.x = moveSpeed;
	}
	else if (IsKeyReleased(KEY_D))
	{
		velocity.x = 0;
	}
	position.x += velocity.x;
	position.y += velocity.y;
}

void Player:: Draw()
{
	DrawRectangle(position.x, position.y, size, size, DARKPURPLE);
}

