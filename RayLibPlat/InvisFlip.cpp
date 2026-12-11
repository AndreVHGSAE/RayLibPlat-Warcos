#include "InvisFlip.h"

InvisFlip::InvisFlip(float x, float y, float size) :
	Tile(x, y, size)
{
	SetType(TileType::InvisFlip);
}

InvisFlip::~InvisFlip(){}

void InvisFlip::Draw() const
{
	//DrawRectangle(position.x, position.y, size, size, GREEN);
}
