#pragma once
class Obstacle;

class Object
{
private:
	Vector2 force;//합력

	Vector2 position;//위치
	Vector2 velocity;//속도
	Vector2 acceleration;//가속도

	float scale;//크기

	bool isActive;//활성화 여부

	float mass;//질량

	float inv_mass;//질량 역수
	
public:
	Object();
	Object(const float& xx, const float& yy);
	Object(const float& xx, const float& yy, const float& mm);

	Object(const Vector2& vv);
	~Object();
#pragma region MovementCalculation
	Vector2 GetForce() const;//현재 합력
	Vector2 SetForce(const float& xx, const float& yy);//힘 설정
	Vector2 SetForce(const Vector2& vv);//힘 설정
	Vector2 SetForceAlongAcceleration(const Vector2& vv);//가속도와 질량을 곱한 힘 설정
	Vector2 AddForce(const float& xx, const float& yy);//힘 가함
	Vector2 AddForce(const Vector2& vv);//힘 가함
	Vector2 AddForceAlongAcceleration(const Vector2& vv);//가속도와 질량을 곱한 힘 가함


	Vector2 GetPosition() const;//현재 위치
	Vector2 SetPosition(const float& xx, const float& yy);//위치 설정
	Vector2 SetPosition(const Vector2& vv);//위치 설정
	Vector2 AddPosition(const float& xx, const float& yy);//위치 증가
	Vector2 AddPosition(const Vector2& vv);//위치 증가
	Vector2 AddPositionByVelocity();//속도에 따라 위치 증가


	Vector2 GetVelocity() const;//현재 속도
	Vector2 SetVelocity(const float& xx, const float& yy);//속도 설정
	Vector2 SetVelocity(const Vector2& vv);//속도 설정
	Vector2 AddVelocity(const float& xx, const float& yy);//속도 증가
	Vector2 AddVelocity(const Vector2& vv);//속도 증가
	Vector2 AddVelocityByAcceleration();//가속도에따라 속도 증가

	Vector2 GetAcceleration() const;//현재 가속도
	Vector2 SetAcceleration(const float& xx, const float& yy);//가속도 설정
	Vector2 SetAcceleration(const Vector2& vv);//가속도 설정
	Vector2 AddAccelerationByForce();//합력에 따른 가속도 증가
	Vector2 AddAcceleration(const float& xx, const float& yy);//가속도 증가
	Vector2 AddAcceleration(const Vector2& vv);//가속도 증가

	float GetScale() const;
	float SetScale(const float& ff);
	float AddScale(const float& ff);

	float GetMass() const;
	float GetInvMass() const;
	float SetMass(const float& ff);
	float AddMass(const float& ff);

#pragma endregion

	bool GetActive() const;
	void SetActive(bool bb);

	float GetPenetrationDepth(const Object& obj);//충돌 깊이
	float GetPenetrationDepth(const Obstacle& ost);//충돌 깊이
	float GetDistanceSquare(const Obstacle& ost);

private:
	void InitializeVelocityAcceleration();

};

