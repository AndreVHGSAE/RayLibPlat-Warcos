#include "Character.h"

Character::Character(Vector2 pos, float s) 
	: position(pos), size(s)
{ 

}

Character::~Character()
{
}

void Character::Update()
{

}

void Character::Draw()
{
	DrawRectangle(position.x, position.y, size, size, DARKGREEN);
}

void Character::CollisionCheck(Tile& t)
{
    Rectangle collider = { position.x,position.y,size,size };
    switch (t.GetType())
    {
    case TileType::Brick:
        if (t.GetIsActive())
        {
            if (CheckCollisionRecs(collider, t.GetBoxCollider()))
            {
                position.y = t.GetPosition().y - 25;
                velocity.y = 0;
                isGrounded = true;
            }
        }
        break;
    case TileType::Wall:
        if (t.GetIsActive())
        {
            if (CheckCollisionRecs(collider, t.GetBoxCollider()))
            {
                if (velocity.x < 0)
                {
                    position.x += 20;
                }
                else if (velocity.x > 0)
                {
                    position.x -= 10;
                }
            }
        }
        break;
    case TileType::Stairs:
        if (t.GetIsActive())
        {
            if (CheckCollisionRecs(collider, t.GetBoxCollider()))
            {
                isOnStairs = true;
            }
        }
        break;

    }
}

bool Character::CollectGold(Gold& g)
{
    return false;
}

bool Character::isAlive()
{
    return false;
}
void Character::ResetPos(Vector2 position)
{
    this->position = position;
    this->velocity = { 0, 0 };
}
