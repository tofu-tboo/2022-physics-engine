#include "framework.h"

#include "Obstacle.h"

Obstacle::Obstacle()
{
	sPos = VECTOR2_ZERO;
	ePos = VECTOR2_ZERO;

	AdjustUVector();
}

Obstacle::Obstacle(const Vector2& s, const Vector2& e)
{
	sPos = s;
	ePos = e;
	AdjustUVector();

}

Vector2 Obstacle::SetStartPosition(const Vector2& vv)
{
	return sPos = vv;
	AdjustUVector();
}

Vector2 Obstacle::SetEndPosition(const Vector2& vv)
{
	return ePos = vv;
	AdjustUVector();

}

Vector2 Obstacle::GetStartPosition() const
{
	return sPos;
}

Vector2 Obstacle::GetEndPosition() const
{
	return ePos;
}

Vector2 Obstacle::GetU() const
{
	return u;
}

void Obstacle::AdjustUVector()
{
	u.x = ePos.x - sPos.x;
	u.y = ePos.y - sPos.y;
}
