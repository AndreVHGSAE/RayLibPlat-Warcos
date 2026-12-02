#include "Enemy.h"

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


}

void Enemy::EnemyCollision(Tile& t)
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
                    position.x += 5;
                }
                else if (velocity.x > 0)
                {
                    position.x -= 5;
                }
            }
        }
        break;
    }
}

void Enemy::EnemyCollidesPlayer(Character& c)
{
    Rectangle collider = { position.x,position.y,size,size };
    if (CheckCollisionRecs(collider, c.GetBoxCollider()))
    {
        
    }
}
