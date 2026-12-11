#pragma once
#include "Tile.h"
class Brick :
    public Tile
{
private:
    float timer = 0.0f;
public:
    static constexpr float RespawnTime = 8.0f;
    Brick(float x, float y, float size);
    ~Brick();
    void Draw() const override;

    void Update(float DT) override;
    void Dig();
    bool IsOpen() const { return !isActive; }
};

