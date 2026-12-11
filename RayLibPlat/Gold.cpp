#include "Gold.h"

Gold::Gold(float x, float y, float size)
{
	this->position.x = x;
	this->position.y = y;
	this->size = size;
	goldCollider = { x,y,size,size };
	isActive = true;
}

Gold::~Gold()
{
}

void Gold::Draw()
{
	if (isActive)
		//DrawRectangle(position.x, position.y, size, size, BLACK);
		DrawRectangle(position.x+7, position.y, size/2, size, YELLOW);
		DrawRectangle(position.x, position.y + 7, size, size/2, YELLOW);
		DrawRectangle(position.x + 3, position.y + 3, size-5, size-5, YELLOW);
		DrawRectangle(position.x + 10, position.y + 8, size-20, size-15, ORANGE);
}

void Gold::Update()
{
}

Rectangle Gold::GetGoldCollider()
{
	return goldCollider;
}

bool Gold::GetIsActive()
{
	return isActive;
}

void Gold::SetIsActive(bool value)
{
	this->isActive = value;
}