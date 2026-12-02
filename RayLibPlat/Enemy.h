#pragma once
#include "Character.h"
class Enemy :
    public Character
{
private:

public:
    Enemy(Vector2 pos, float s);
    ~Enemy();

    void EnemyDraw();
    void EnemyUpdate();
    void EnemyCollision(Tile& t);
    void EnemyCollidesPlayer(Character& c);
};

