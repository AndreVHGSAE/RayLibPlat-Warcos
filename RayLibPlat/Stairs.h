#pragma once
#include "Tile.h"
class Stairs :
    public Tile
{
private:

public:
    bool IsSolid() const override { return false; }
    Stairs(float x, float y, float size);
    ~Stairs();
    void Draw() const override;
};


