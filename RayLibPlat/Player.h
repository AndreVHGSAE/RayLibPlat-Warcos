#pragma once
#include "Character.h"
class Player :
    public Character
{
public:
    Player(Vector2 pos, float s);
    ~Player();
};

