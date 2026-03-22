// header.h: 표준 시스템 포함 파일
// 또는 프로젝트 특정 포함 파일이 들어 있는 포함 파일입니다.
//

#pragma once

#include "targetver.h"
#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용을 Windows 헤더에서 제외합니다.
// Windows 헤더 파일
#include <windows.h>
// C 런타임 헤더 파일입니다.
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>

#include <iostream>
#include <cmath>//삼각함수
#include <commdlg.h>
#include <fstream>

#include "Singleton.h"

#pragma comment(lib, "msimg32.lib")

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

struct Vector2
{
public:
	float x;
	float y;
	Vector2() { x = 0; y = 0; };
	Vector2(float xx, float yy) : x(xx), y(yy) {};
	Vector2(const Vector2& vv) : x(vv.x), y(vv.y) {};


	Vector2 Normalization()
	{
		float c2 = Magnitude();
		x /= c2;
		y /= c2;

		return *this;
	}
	Vector2 Equals(const float& xx, const float& yy)
	{
		x = xx;
		y = yy;
		return *this;
	}
	Vector2 Add(const float& xx, const float& yy)
	{
		x += xx;
		y += yy;
		return *this;
	}
	float Dot(const float& xx, const float& yy) const
	{
		return x * xx + y * yy;
		
	}
	float Dot(const Vector2& v) const
	{
		return x * v.x + y * v.y;
	}

	float Magnitude() const
	{
		return sqrt(x * x + y * y);
	}

	Vector2 operator=(const Vector2& vv)
	{
		x = vv.x;
		y = vv.y;

		return *this;
	}
	Vector2 operator+=(const Vector2& vv)
	{
		x += vv.x;
		y += vv.y;

		return *this;
	}
	Vector2 operator-=(const Vector2& vv)
	{
		x -= vv.x;
		y -= vv.y;

		return *this;
	}
	Vector2 operator+(const Vector2& vv) const
	{
		return Vector2(x + vv.x, y + vv.y);
	}
	Vector2 operator-(const Vector2& vv) const
	{
		return Vector2(x - vv.x, y - vv.y);
	}
	Vector2 operator*=(const float& ff)
	{
		x *= ff;
		y *= ff;

		return *this;
	}
	Vector2 operator*=(const Vector2& vv)//내적
	{
		x *= vv.x;
		y *= vv.y;

		return *this;
	}
	Vector2 operator*(const float& rr) const
	{
		return Vector2(x * rr, y * rr);
	}

};

#define SIMULATION_INITIALIZATION_TIMER			999
#define SIMULATION_FRAME_TIMER		1000
#define FRAME_MS					5
#define FRAME_MS_FLOAT				0.005f
#define IMAGE_RADIUS			28
#define IMAGE_DIAMETER				56

#define MAX_LOADSTRING				100
#define MAX_LENGTH					256
#define ALL_KEY_COUNT				256


#define SCREEN_WIDTH				1016
#define SCREEN_HEIGHT				659

#define CKBX_SHOWLIST				1
#define CKBX_WORLDBORDER			2
#define LIST_OBJOBS					10

#define PI							3.14159265f
#define TO_RADIAN					(PI/180)
#define TO_SEXAGES					(180/PI)
#define GROUND_Y					(-SCREEN_HEIGHT / 2 + 40)
#define VECTOR2_ZERO				Vector2(0, 0)