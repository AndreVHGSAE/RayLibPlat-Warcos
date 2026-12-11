#include "Character.h"
#include <iostream>

Character::Character(Vector2 pos, float s)
    : position(pos), size(s)
{

}

Character::~Character()
{
}

void Character::Update()
{

    if (IsKeyDown(KEY_A))
    {
        velocity.x = -moveSpeed;
    }
    else if (IsKeyReleased(KEY_A))
    {
        velocity.x = 0;
    }
    if (IsKeyDown(KEY_D))
    {
        velocity.x = moveSpeed;
    }
    else if (IsKeyReleased(KEY_D))
    {
        velocity.x = 0;
    }
    if (isOnStairs == true)
    {
        if (IsKeyDown(KEY_W))
        {
            velocity.y = -moveSpeed;
        }
        else if (IsKeyReleased(KEY_W))
        {
            velocity.y = 0;
        }
        if (IsKeyDown(KEY_S))
        {
            velocity.y = moveSpeed;
        }
        else if (IsKeyReleased(KEY_S))
        {
            velocity.y = 0;
        }
    }
    else
    {
        velocity.y += gravity;
        isGrounded = false;
    }
    if (velocity.y >= 0 || ((IsKeyDown(KEY_W) && (IsKeyDown(KEY_D) || IsKeyDown(KEY_A)))))
    {
        isOnStairs = false;
    }
    position.x += velocity.x;
    position.y += velocity.y;
}

void Character::Draw()
{
    DrawRectangle(position.x, position.y, size, size, BLUE);
}

void Character::Collision(Tile& t)
{
    Rectangle collider = { position.x,position.y,size,size };
    switch (t.GetType())
    {
    case TileType::Brick:
        if (t.GetIsActive())
        {
            if (CheckCollisionRecs(collider, t.getBoxCollider()))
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
            if (CheckCollisionRecs(collider, t.getBoxCollider()))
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
            if (CheckCollisionRecs(collider, t.getBoxCollider()))
            {
                isOnStairs = true;
            }
        }
        break;
    case TileType::InvisFlip:
        if (CheckCollisionRecs(collider, t.getBoxCollider()))
        {
            
        }
        break;
    }

}

bool Character::CollectGold(Gold& g)
{
    Rectangle player = { position.x,position.y, size, size };
    if (CheckCollisionRecs(player, g.GetGoldCollider()))
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Character::isAlive()
{
    return false;
}

Rectangle Character::GetBoxCollider()
{
    return { position.x,position.y, size, size };
}

void Character::ResetPos(Vector2 position)
{
    this->position = position;
    this->velocity = { 0, 0 };
}

void Character::Dig(std::vector<Tile*>& map)
{
    int dir = 0;
    if (IsKeyPressed(KEY_Z)) dir = -1;
    if (IsKeyPressed(KEY_X)) dir = 1;
    if (dir == 0 || !isGrounded) return;

    Vector2 probe = { position.x + size / 2 + dir * size, position.y + size + size / 2 };
    for (Tile* t : map)
    {
        if (t->GetType() == TileType::Brick && CheckCollisionPointRec(probe, t->getBoxCollider()))
        {
            static_cast<Brick*>(t)->Dig();
        }
    }
}
