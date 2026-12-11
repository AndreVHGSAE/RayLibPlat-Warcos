#pragma once
#include "Character.h"
class Enemy :
    public Character
{
private:

    bool Trapped(Vector2 tilePos);

public:
    Enemy(Vector2 pos, float s);
    ~Enemy();

    bool trapped;
    void EnemyDraw();
    void EnemyUpdate();
    void EnemyCollision(Tile& t);
    bool EnemyCollidesPlayer(Character& c);

};

