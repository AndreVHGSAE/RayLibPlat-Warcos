#pragma once
#include "Tile.h"
class InvisFlip :
    public Tile
{
private:
public:
    InvisFlip(float x, float y, float size);
    ~InvisFlip();
    void Draw() const override;
};

