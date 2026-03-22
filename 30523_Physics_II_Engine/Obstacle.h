#pragma once
class Obstacle
{
private:

	Vector2 sPos;
	Vector2 ePos;
	Vector2 u;
public:
	Obstacle();
	Obstacle(const Vector2& s, const Vector2& e);
#pragma region Properties
	Vector2 SetStartPosition(const Vector2& vv);
	Vector2 SetEndPosition(const Vector2& vv);
	Vector2 GetStartPosition() const;
	Vector2 GetEndPosition() const;

	Vector2 GetU() const;
#pragma endregion
private:
	void AdjustUVector();
};

