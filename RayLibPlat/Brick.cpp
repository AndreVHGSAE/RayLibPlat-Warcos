#include "Brick.h"
Brick::Brick(float x, float y, float size):
	Tile(x,y,size)
{
	SetType(TileType::Brick);
}
Brick::~Brick() {}

void Brick::Update(float DT)
{
	if (!floor)
	{
		timer += DT;
		if (timer >= RespawnTime)
		{
			floor = true;
			timer = 0.0f;
		}
	}
}

void Brick::Draw() const
{

	if (floor)
	{
		DrawRectangle(position.x, position.y, size, size, RED);
	}
	else
	{
		DrawRectangleLines(position.x, position.y, size, size, DARKGRAY);
	}
}

void Brick::Dig()
{
	if (floor)
	{
		floor = false;
		timer = 0.0f;
	}
}

