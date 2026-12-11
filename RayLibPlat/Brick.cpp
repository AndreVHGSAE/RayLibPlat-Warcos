#include "Brick.h"
Brick::Brick(float x, float y, float size) :
	Tile(x, y, size)
{
	SetType(TileType::Brick);
}
Brick::~Brick() {}

void Brick::Draw() const
{
	if (isActive == true)
	{
		DrawRectangle(position.x, position.y, size, size, RED);
		DrawRectangle(position.x, position.y, size, size - 23, BROWN);
		DrawRectangle(position.x, position.y + 12, size, size - 23, BROWN);
		DrawRectangle(position.x, position.y, size - 23, size - 12, BROWN);
		DrawRectangle(position.x + 12, position.y + 12, size - 23, size - 12, BROWN);
	}
}

void Brick::Update(float DT)
{
	if (!isActive)
	{
		timer += DT;
		if (timer >= RespawnTime)
		{
			isActive = true;
			timer = 0.0f;
		}
	}

}

void Brick::Dig()
{
	if (isActive)
	{
		isActive = false;
		timer = 0.0f;
	}
}

