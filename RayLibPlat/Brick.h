#pragma once
#include "Tile.h"
class Brick :
    public Tile
{
private:
    float timer = 0.0f;
public:
    static constexpr float RespawnTime = 8.0f;
    bool floor = true;
    Brick(float x, float y, float size);
    ~Brick();
    void Update(float DT) override;
    void Draw() const override;
    void Dig();
    bool IsSolid() const override { return floor; }
    bool IsOpen() const { return !floor; }
};