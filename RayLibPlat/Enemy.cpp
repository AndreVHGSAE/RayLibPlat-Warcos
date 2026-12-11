#include "Enemy.h"

bool Enemy::Trapped(Vector2 tilePos)
{
    bool sameX = position.x == tilePos.x;
    bool sameY = position.y == tilePos.y;

    return sameX == sameY;
}

Enemy::Enemy(Vector2 pos, float s):Character(pos, s)
{
}

Enemy::~Enemy()
{
}

void Enemy::EnemyDraw()
{
	DrawRectangle(position.x, position.y, size, size, RED);
}

void Enemy::EnemyUpdate()
{
    
    
    velocity.y += gravity;
    position.x += velocity.x;
    position.y += velocity.y;

    if (!isGrounded)
    {
        flip = !flip;
    }
    
    if (flip)
    velocity.x = -moveSpeed;
    else
    velocity.x = moveSpeed;
}

void Enemy::EnemyCollision(Tile& t)
{
    Rectangle collider = { position.x,position.y,size,size };
    switch (t.GetType())
    {
    case TileType::Brick:
        if (CheckCollisionRecs(collider, t.getBoxCollider()))
        {
            if (t.GetIsActive())
            {
                position.y = t.GetPosition().y - 25;
                velocity.y = 0;
                isGrounded = true;
            }
            else
            {

                velocity.x = 0;
                position = t.GetPosition();
            }

            trapped = Trapped(t.GetPosition());
           
        }

        break;
    case TileType::Wall:
        if (t.GetIsActive())
        {
            if (CheckCollisionRecs(collider, t.getBoxCollider()))
            {
                if (velocity.x < 0)
                {
                    position.x += 10;
                    flip = !flip;
                }
                else if (velocity.x > 0)
                {
                    position.x -= 10;
                    flip = !flip;
                }
            }
        }
        break;
    case TileType::InvisFlip:
        if (CheckCollisionRecs(collider, t.getBoxCollider()))
        {
            if (velocity.x < 0)
            {
                position.x += 10;
                flip = !flip;
            }
            else if (velocity.x > 0)
            {
                position.x -= 10;
                flip = !flip;
            }
        }
        break;
    }
}

bool Enemy::EnemyCollidesPlayer(Character& c)
{
    Rectangle collider = { position.x,position.y,size,size };
    if (CheckCollisionRecs(collider, c.GetBoxCollider()))
    {
        return true;
    }
    else
    {
        return false;
    }
}

