#pragma once
#include "Character.h"
#include "raylib.h"
#include "Brick.h"
#include <vector>
class Player :

    public Character
{
private:


public:
    Player(float x, float y, float size);
    ~Player();

    void Dig(std::vector<Tile*>& map);
    void Update() override;
    void Draw() override;
};

