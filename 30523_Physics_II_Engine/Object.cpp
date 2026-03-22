#include "framework.h"

#include "Object.h"
#include "Obstacle.h"

Object::Object()
{
	SetPosition(0, 0);
	InitializeVelocityAcceleration();

	force = VECTOR2_ZERO;
}

Object::Object(const float& xx, const float& yy)
{
	SetPosition(xx, yy);
	InitializeVelocityAcceleration();

	force = VECTOR2_ZERO;
}

Object::Object(const float& xx, const float& yy, const float& mm)
{
	SetPosition(xx, yy);
	InitializeVelocityAcceleration();

	SetMass(mm);
	force = VECTOR2_ZERO;

}

Object::Object(const Vector2& vv)
{
	SetPosition(vv);
	InitializeVelocityAcceleration();
	force = VECTOR2_ZERO;

}

Object::~Object()
{
}

#pragma region MovementCalculation
Vector2 Object::GetForce() const
{
	return force;
}

Vector2 Object::SetForce(const float& xx, const float& yy)
{

	return force.Equals(xx * mass, yy * mass);
}

Vector2 Object::SetForce(const Vector2& vv)
{
	return force = vv * mass;
}

Vector2 Object::SetForceAlongAcceleration(const Vector2& vv)
{
	return force = vv;
}

Vector2 Object::AddForce(const float& xx, const float& yy)
{
	return force.Add(xx * mass, yy * mass);
}

Vector2 Object::AddForce(const Vector2& vv)
{
	return force += vv * mass;
}

Vector2 Object::AddForceAlongAcceleration(const Vector2& vv)
{
	return force += vv;
}

Vector2 Object::GetPosition() const
{
	return position;
}

Vector2 Object::SetPosition(const float& xx, const float& yy)
{
	return position.Equals(xx, yy);
}

Vector2 Object::SetPosition(const Vector2& vv)
{
	return position = vv;
}

Vector2 Object::AddPosition(const float& xx, const float& yy)
{
	return position.Add(xx, yy);
}

Vector2 Object::AddPosition(const Vector2& vv)
{
	return position += vv;
}

Vector2 Object::AddPositionByVelocity()
{
	return position += velocity * FRAME_MS;
}

Vector2 Object::GetVelocity() const
{
	return velocity;
}

Vector2 Object::SetVelocity(const float& xx, const float& yy)
{
	return velocity.Equals(xx, yy);
}

Vector2 Object::SetVelocity(const Vector2& vv)
{
	return velocity = vv;
}

Vector2 Object::AddVelocity(const float& xx, const float& yy)
{
	return velocity.Add(xx, yy);
}

Vector2 Object::AddVelocity(const Vector2& vv)
{
	return velocity += vv;
}

Vector2 Object::AddVelocityByAcceleration()
{
	return velocity += acceleration * FRAME_MS;
}

Vector2 Object::GetAcceleration() const
{
	return acceleration;
}

Vector2 Object::SetAcceleration(const float& xx, const float& yy)
{
	return acceleration.Equals(xx, yy);
}

Vector2 Object::SetAcceleration(const Vector2& vv)
{
	return acceleration = vv;
}

Vector2 Object::AddAccelerationByForce()
{
	return AddAcceleration(force * FRAME_MS_FLOAT * inv_mass);
}

Vector2 Object::AddAcceleration(const float& xx, const float& yy)
{
	return acceleration.Add(xx, yy);
}

Vector2 Object::AddAcceleration(const Vector2& vv)
{
	return acceleration += vv;
}

float Object::GetScale() const
{
	return scale;
}
float Object::SetScale(const float& ff)
{
	return scale = ff;
}
float Object::AddScale(const float& ff)
{
	return scale += ff;
}

float Object::GetMass() const
{
	return mass;
}
float Object::GetInvMass() const
{
	return inv_mass;
}
float Object::SetMass(const float& ff)
{
	if (ff != 0)
		inv_mass = 1 / ff;
	else
		inv_mass = 0;
	return mass = ff;
}
float Object::AddMass(const float& ff)
{
	if (ff != -mass)
		inv_mass = 1 / (mass + ff);
	else
		inv_mass = 0;
	return mass += ff;
}
#pragma endregion

bool Object::GetActive() const
{
	return isActive;
}
void Object::SetActive(bool bb)
{
	isActive = bb;
}

float Object::GetPenetrationDepth(const Object& obj)
{


	return IMAGE_DIAMETER - sqrt((position.x - obj.position.x) * (position.x - obj.position.x) + (position.y - obj.position.y) * (position.y - obj.position.y));
}

float Object::GetPenetrationDepth(const Obstacle& ost)
{
	Vector2 sPos = ost.GetStartPosition();
	Vector2 ePos = ost.GetEndPosition();
	float decl = (ePos.y - sPos.y) / (ePos.x - sPos.x);
	return IMAGE_RADIUS - abs(decl * position.x - position.y - decl * ePos.x + ePos.y) / sqrt(decl * decl + 1);
}

float Object::GetDistanceSquare(const Obstacle& ost)
{
	Vector2 sPos = ost.GetStartPosition();
	Vector2 ePos = ost.GetEndPosition();
	float decl = (ePos.y - sPos.y) / (ePos.x - sPos.x);
	return pow(decl * position.x - position.y - decl * ePos.x + ePos.y, 2) / (decl * decl + 1);
}

void Object::InitializeVelocityAcceleration()
{
	SetVelocity(0, 0);
	SetAcceleration(0, 0);
}