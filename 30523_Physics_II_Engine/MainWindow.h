#pragma once
#include <iostream>
#include <list>
using namespace std;

class CInput;
class Timer;
class Object;
class Obstacle;

class MainWindow : public Singleton<MainWindow>
{
private:
	HINSTANCE _hInstance;
	HWND _hWnd;

	WCHAR _szTitle[MAX_LOADSTRING];
	WCHAR _szWindowClass[MAX_LOADSTRING];

	CInput* _input;
	Timer* _timer;

	list<Object*> _objects;
	list<Obstacle*> _obstacles;

	Object* _selectedObj;
	Vector2 _prevMousePos;
	enum CONTROL_MODE { NONE, MLB, MRB };
	CONTROL_MODE _controlMode;
	
	float _gravityScale;

	bool _objectAllInitialized;
	
	bool _worldBorder;

	HWND _ckbxShowList;//오브젝트, 옵스터클 리스트 보기/끄기
	HWND _ckbxWorldBorder;
	HWND _listObjObs;//오브젝트, 옵스터클 리스트
public:
	MainWindow();
	~MainWindow();

	bool Initialize(HINSTANCE hInstance);
	int Run();

	LRESULT AppProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	void FrameTimer(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

private:
	void Shutdown();
	void Release();

	void ClassLoadString(HINSTANCE hInstance);
	void MyResisterClass(HINSTANCE hInstance);
	bool CreateSystemWindow(int sW, int sH);

	void InitializeControl(HWND hWnd);

	Vector2 Real2UVCoordination(const Vector2& vv);
	Vector2 UV2RealCoordination(const Vector2& vv);
	bool CheckCircleRadius(const float& xx, const float& yy, const float& mx, const float& my, const float& rr);

	void Simulating();

	bool ScreenClamp(Vector2& pos);
};

