#pragma once
#include "raylib.h"
enum class TileType {
	Brick,
	Wall,
	Stairs,
	InvisFlip
};

class Tile
{
private:

protected:
	TileType type;
	Vector2 position;
	float size;
	bool isActive = true;
	Rectangle boxCollider;
	void SetType(TileType t) { type = t; }
public:
	Tile(float x, float y, float size);
	~Tile();

	virtual void Update(float DT);
	virtual void Draw() const = 0;

	TileType GetType() { return type; }
	void SetIsActive(bool activate) { isActive = activate; }
	bool GetIsActive() { return isActive; }
	Vector2 GetPosition() { return position; }
	Rectangle getBoxCollider() { return boxCollider; }
};

