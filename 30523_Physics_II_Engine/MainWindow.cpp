
#include "framework.h"
#include "Resource.h"

#include "CInput.h"
#include "Timer.h"
#include "Object.h"
#include "Obstacle.h"

#include "MainWindow.h"

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	return MainWindow::Instance()->AppProc(hWnd, message, wParam, lParam);
}


MainWindow::MainWindow()
{
	_hInstance = NULL;
	_hWnd = NULL;

	memset(_szTitle, 0, MAX_LOADSTRING);
	memset(_szWindowClass, 0, MAX_LOADSTRING);

	_input = NULL;
	_timer = NULL;

	_gravityScale = -9.8f;

	_selectedObj = NULL;
	_prevMousePos = VECTOR2_ZERO;
	_controlMode = NONE;

	_objectAllInitialized = false;

	_worldBorder = false;

}

bool MainWindow::Initialize(HINSTANCE hInstance)
{
	_hInstance = hInstance;


	ClassLoadString(hInstance);

	MyResisterClass(hInstance);

	if (!CreateSystemWindow(SCREEN_WIDTH, SCREEN_HEIGHT))
	{
		MessageBox(NULL, L"윈도우 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}

	_input = new CInput;
	if (!_input)
	{
		MessageBox(NULL, L"입력 기능 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}

	_timer = new Timer;
	if (!_timer)
	{
		MessageBox(NULL, L"타이머 기능 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}


	/*_objects.push_back(new Object(0, 0, 2));
	_objects.push_back(new Object(-100, 100, 3));
	_objects.push_back(new Object(-200, -100, 4));
	_objects.push_back(new Object(150, 75, 5));*/


	//
	/*_objects.push_back(new Object(0, 0, 5));
	_objects.push_back(new Object(-100, 100, 5));
	_objects.push_back(new Object(-200, -100, 5));
	_objects.push_back(new Object(150, 75, 5));*/
	_objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5));
	_objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5)); _objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5)); _objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5)); _objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5)); _objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5)); _objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5)); _objects.push_back(new Object(400, 50, 5));
	_objects.push_back(new Object(428, 50, 5));

	//

	_obstacles.push_back(new Obstacle(Vector2(-200, -200), Vector2(200, -200)));

	_objectAllInitialized = true;

	return true;
}

void MainWindow::Release()
{
	if (_timer)
	{
		delete _timer;
		_timer = NULL;
	}
	if (_input)
	{
		delete _input;
		_input = NULL;
	}
}

void MainWindow::InitializeControl(HWND hWnd)
{
	_ckbxShowList = CreateWindow(L"Button", L"Show List", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100, SCREEN_HEIGHT / 20 * 18 - 20, 100, 15, hWnd, (HMENU)CKBX_SHOWLIST, _hInstance, NULL);
	_ckbxWorldBorder = CreateWindow(L"Button", L"World Border", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100 + 110, SCREEN_HEIGHT / 20 * 18 - 20, 120, 15, hWnd, (HMENU)CKBX_WORLDBORDER, _hInstance, NULL);
	_listObjObs = CreateWindow(L"listbox", NULL, WS_CHILD | WS_BORDER | WS_VISIBLE | LBS_NOTIFY, SCREEN_WIDTH - 200, 50, 150, 500, hWnd, (HMENU)LIST_OBJOBS, _hInstance, NULL);
	ShowWindow(_listObjObs, SW_HIDE);
}

void MainWindow::FrameTimer(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (wParam)//타이머는 wParam에 들어옴
	{
		case SIMULATION_FRAME_TIMER:
		{
			RECT area;
			area.left = 0;
			area.right = SCREEN_WIDTH;
			area.top = 0;
			area.bottom = SCREEN_HEIGHT;


			InvalidateRect(hWnd, &area, FALSE);

			break;
		}
		case SIMULATION_INITIALIZATION_TIMER:
		{
			if (_objectAllInitialized)
			{
				SetTimer(hWnd, SIMULATION_FRAME_TIMER, FRAME_MS, NULL);
				KillTimer(_hWnd, SIMULATION_INITIALIZATION_TIMER);
			}
		}
		break;
	}
}

void MainWindow::Simulating()
{
}

bool MainWindow::ScreenClamp(Vector2& pos)
{
	Vector2 border;
	bool isClamp = false;
	border.x = SCREEN_WIDTH / 2 - IMAGE_RADIUS;
	border.y = SCREEN_HEIGHT / 2 - IMAGE_RADIUS;
	if (pos.x > border.x)
	{
		pos.x = border.x;
		isClamp = true;
	}
	else if (pos.x < -border.x)
	{
		pos.x = -border.x;
	}
	if (pos.y > border.y)
	{
		pos.y = border.y;
	}
	else if (pos.y < -border.y)
	{
		pos.y = -border.y;
	}
	return true;
}

LRESULT MainWindow::AppProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_CREATE:
		SetTimer(hWnd, SIMULATION_INITIALIZATION_TIMER, 1, NULL);

		InitializeControl(hWnd);

		break;
	case WM_GETMINMAXINFO://윈도우의 최대 최소 크기 설정
		((MINMAXINFO*)lParam)->ptMinTrackSize.x = SCREEN_WIDTH;
		((MINMAXINFO*)lParam)->ptMinTrackSize.y = SCREEN_HEIGHT;
		((MINMAXINFO*)lParam)->ptMaxTrackSize.x = SCREEN_WIDTH;
		((MINMAXINFO*)lParam)->ptMaxTrackSize.y = SCREEN_HEIGHT;


		break;

	case WM_TIMER:
		FrameTimer(hWnd, message, wParam, lParam);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);//WM_QUIT 메세지 발생 -> Run에서 받음

		break;
	case WM_CLOSE:
		PostQuitMessage(0);//WM_QUIT 메세지 발생 -> Run에서 받음

		break;
	case WM_HSCROLL:
	{
		int pos = 0;
		int wmId = LOWORD(wParam);
		int scrollID = NULL;

		//if ((HWND)lParam == _scrArmLength)//HWND는 lPara에 들어옴
		//{
		//	pos = GetScrollPos(_scrArmLength, SB_CTL);
		//	scrollID = SCROLLBAR_ARML;
		//}
		switch (scrollID)
		{
			//스크롤
		}

		break;
	}

	case WM_COMMAND:
	{
		int wmId = LOWORD(wParam);
		switch (wmId)
		{
			case CKBX_SHOWLIST:
				if (SendMessage(_ckbxShowList, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
				{
					SendMessage(_ckbxShowList, BM_SETCHECK, BST_CHECKED, 0);
					ShowWindow(_listObjObs, SW_SHOW);
				}
				else
				{
					SendMessage(_ckbxShowList, BM_SETCHECK, BST_UNCHECKED, 0);
					ShowWindow(_listObjObs, SW_HIDE);

				}
			break;
			case CKBX_WORLDBORDER:
				if (SendMessage(_ckbxWorldBorder, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
				{
					SendMessage(_ckbxWorldBorder, BM_SETCHECK, BST_CHECKED, 0);
					_worldBorder = true;
				}
				else
				{
					SendMessage(_ckbxWorldBorder, BM_SETCHECK, BST_UNCHECKED, 0);
					_worldBorder = false;
				}
				break;
		}
	}
	break;
	case WM_PAINT:
	{

		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hWnd, &ps);//그리기 시작
		HDC memDC = CreateCompatibleDC(hdc);//메모리 DC 생성 (크기 (1, 1))
		HBITMAP memBit = CreateCompatibleBitmap(hdc, SCREEN_WIDTH, SCREEN_HEIGHT);//창 크기의 비트맵 생성
		HBITMAP oldBit = (HBITMAP)SelectObject(memDC, memBit);//비트맵과 메모리 DC를 연결하여 메모리 DC 비트맵 확장

		RECT wRect;

		GetClientRect(hWnd, &wRect);
		PatBlt(memDC, 0, 0, wRect.right, wRect.bottom, WHITENESS);//메모리 DC 배경 흰색

		list<Object*>::iterator objIter;
		list<Obstacle*>::iterator ostIter;
		list<Object*>::iterator objs;


		//
		HPEN newP, oldP;
		newP = CreatePen(PS_SOLID, 3, RGB(200, 0, 0));
		oldP = (HPEN)SelectObject(memDC, newP);


		//
		
		for (objIter = _objects.begin(); objIter != _objects.end(); objIter++)
		{
			
			if ((*objIter)->GetActive())//물리 연산
			{
				//(*objIter)->SetForceAlongAcceleration(Vector2(0, _gravityScale));//중력 추가
				
				objs = objIter;
				for (objs++; objs != _objects.end(); objs++)//충돌 검사, 물체의 충돌을 생성 순서로 검사, 충돌 당한 물체와 충돌한 물체를 모두 구현.
				{
					if ((*objs)->GetActive())
					{

						float depth = (*objIter)->GetPenetrationDepth(**objs);
						if (depth >= 0.1f)
						{
							Vector2 normal = ((*objIter)->GetPosition() - (*objs)->GetPosition()).Normalization();//자신 위치 - 대상 위치
							float mM = (*objIter)->GetMass();//자신 질량
							float tM = (*objs)->GetMass();//대상 질량
							if (mM == 0 && tM == 0)
							{
								mM = tM = 1;
							}

							//위치 += (자신 위치 - 대상 위치) * (자신 속도, 대상 속도 비례배분)
							(*objIter)->AddPosition(normal * depth * (tM / (mM + tM)));
							(*objs)->AddPosition(normal * -1 * depth * (mM / (mM + tM)));

							Vector2 vA = (*objIter)->GetVelocity();
							Vector2 vB = (*objs)->GetVelocity();

							float e = 0.5f;
							float invMA = (*objIter)->GetInvMass();
							float invMB = (*objs)->GetInvMass();

							float j = ((vA - vB) * -(1 + e)).Dot(normal) / normal.Dot(normal * (invMA + invMB));
							(*objIter)->SetVelocity(vA + normal * j * invMA);
							(*objs)->SetVelocity(vB - normal * j * invMB);
						}


					}
				}



				(*objIter)->AddAccelerationByForce();
				(*objIter)->AddVelocityByAcceleration();

				//for (ostIter = _obstacles.begin(); ostIter != _obstacles.end(); ostIter++)
				//{
				//	Vector2 objPos = (*objIter)->GetPosition();
				//	Vector2 ostSPos = (*ostIter)->GetStartPosition();
				//	Vector2 ostEPos = (*ostIter)->GetEndPosition();

				//	if ((*objIter)->GetDistanceSquare(*(*ostIter)) <= IMAGE_RADIUS * IMAGE_RADIUS && pow(objPos.x - ostSPos.x, 2) + pow(objPos.y - ostSPos.y, 2) <= IMAGE_RADIUS * IMAGE_RADIUS && pow(objPos.x - ostEPos.x, 2) + pow(objPos.y - ostEPos.y, 2) <= IMAGE_RADIUS * IMAGE_RADIUS)//충돌!
				//	{
				//		Vector2 normal = (*ostIter)->GetU();

				//		Vector2 velocity = (*objIter)->GetVelocity();

				//		float dotProd = velocity.Dot(normal);

				//		if (dotProd > 0)
				//		{
				//			normal = normal * -1;
				//		}

				//		(*objIter)->AddVelocity(normal.Normalization() * abs(dotProd)* (1 / normal.Magnitude()));
				//		//(*objIter)->AddAcceleration(normal.Normalization()* abs(dotProd)* (1 / normal.Magnitude()));

				//		(*objIter)->SetPosition(objPos + (normal.Normalization() * (*objIter)->GetPenetrationDepth(*(*ostIter))));
				//	}
				//}

				//
				Vector2 uvPos;
				Vector2 VV = (*objIter)->GetVelocity();
				Vector2 normalV = VV.Normalization();
				uvPos = Real2UVCoordination((*objIter)->GetPosition() - (*objIter)->GetVelocity() * 500);
				MoveToEx(memDC, (int)uvPos.x, (int)uvPos.y, nullptr);
				//

				(*objIter)->AddPositionByVelocity();

				//
				uvPos = Real2UVCoordination((*objIter)->GetPosition());
				LineTo(memDC, uvPos.x, uvPos.y);
				//

				if (_worldBorder)
				{
					Vector2 nextPos = (*objIter)->GetPosition();
					ScreenClamp(nextPos);
					(*objIter)->SetPosition(nextPos);
				}

				(*objIter)->SetForce(VECTOR2_ZERO);//힘 초기화
			}
				//if ((*objIter)->GetPosition().y < -SCREEN_HEIGHT / 2 + 100)//후에 물체 크기 적용
				//	(*objIter)->SetActive(false);

				Vector2 printPos = Real2UVCoordination((*objIter)->GetPosition());

				HDC buffDC = CreateCompatibleDC(memDC);//버퍼 DC 생성
				HBITMAP buffBit = NULL;
				HBITMAP oldBit = NULL;
				BITMAP bit;


				buffBit = (HBITMAP)LoadImage(_hInstance, MAKEINTRESOURCE(BMP_PENDULUM), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);//사진 비트맵 로드
				//oldBit = (HBITMAP)SelectObject(buffDC, buffBit);//버퍼 DC에 사진 비트맵 연결, 곧, 버퍼 DC 화면 = 사진

				if (buffBit == NULL)
				{
					MessageBox(NULL, L"이미지 로드에 실패했습니다.", L"에러", MB_OK);
				}
				else
				{
					
					oldBit = (HBITMAP)SelectObject(buffDC, buffBit);//버퍼 DC에 사진 비트맵 연결, 곧, 버퍼 DC 화면 = 사진
					GetObject(buffBit, sizeof(BITMAP), &bit);//사진 자체 정보 저장
					TransparentBlt(memDC, printPos.x - IMAGE_RADIUS, printPos.y - IMAGE_RADIUS, bit.bmWidth, bit.bmHeight, buffDC, 0, 0, bit.bmWidth, bit.bmHeight, RGB(255, 0, 255));
				}

				if(oldBit)
					SelectObject(buffDC, oldBit);
				if(buffBit)
					DeleteObject(buffBit);
				DeleteDC(buffDC);
			

			
			
			
		}

		SelectObject(memDC, oldP);
		DeleteObject(newP);

		for (ostIter = _obstacles.begin(); ostIter != _obstacles.end(); ostIter++)
		{
			
			HPEN oldPen, newPen = CreatePen(PS_SOLID, 3, RGB(0, 0, 0));
			Vector2 start = Real2UVCoordination((*ostIter)->GetStartPosition());
			Vector2 end = Real2UVCoordination((*ostIter)->GetEndPosition());


			oldPen = (HPEN)SelectObject(memDC, newPen);

			MoveToEx(memDC, start.x, start.y, NULL);
			LineTo(memDC, end.x, end.y);

			DeleteObject(SelectObject(memDC, oldPen));

		}

		BitBlt(hdc, 0, 0, wRect.right, wRect.bottom, memDC, 0, 0, SRCCOPY);


		SelectObject(memDC, oldBit);
		DeleteObject(memBit);

		DeleteDC(memDC);

		EndPaint(hWnd, &ps);




		break;
	}
	case WM_LBUTTONDOWN:
		if (!_selectedObj)
		{
			Vector2 mPos;
			mPos.x = LOWORD(lParam);
			mPos.y = HIWORD(lParam);

			list<Object*>::iterator objIter;
			for (objIter = _objects.begin(); objIter != _objects.end(); objIter++)
			{
				Vector2 pos = Real2UVCoordination((*objIter)->GetPosition());
				if (CheckCircleRadius(pos.x, pos.y, mPos.x, mPos.y, IMAGE_RADIUS))
				{
					_controlMode = MLB;
					_selectedObj = *objIter;
					_selectedObj->SetActive(false);

					break;
				}
			}
		}
	case WM_RBUTTONDOWN:
		if (!_selectedObj)
		{
			Vector2 mPos;
			mPos.x = LOWORD(lParam);
			mPos.y = HIWORD(lParam);

			list<Object*>::iterator objIter;
			for (objIter = _objects.begin(); objIter != _objects.end(); objIter++)
			{
				Vector2 pos = Real2UVCoordination((*objIter)->GetPosition());
				if (CheckCircleRadius(pos.x, pos.y, mPos.x, mPos.y, IMAGE_RADIUS))
				{
					_controlMode = MRB;

					_selectedObj = *objIter;
					_selectedObj->SetActive(false);

					_prevMousePos = mPos;
					break;
				}
			}
		}
		break;
	case WM_MOUSEMOVE:
		if (_selectedObj)
		{
			
			Vector2 mPos;
			mPos.x = LOWORD(lParam);
			mPos.y = HIWORD(lParam);

			switch (_controlMode)
			{
			case MLB:
				_selectedObj->SetPosition(UV2RealCoordination(mPos));
				_selectedObj->SetAcceleration(0, 0);
				break;
			}
		}
		break;
	case WM_LBUTTONUP:
		if (_selectedObj)
		{
			_controlMode = NONE;
			_selectedObj->SetActive(true);

			_selectedObj = NULL;
		}
		break;
	case WM_RBUTTONUP:
		if (_selectedObj)
		{
			Vector2 mPos;
			mPos.x = LOWORD(lParam);
			mPos.y = HIWORD(lParam);

			_controlMode = NONE;

			_selectedObj->SetVelocity((UV2RealCoordination(mPos) - UV2RealCoordination(_prevMousePos)) * 0.005f);

			//
			//Vector2 gapVec = UV2RealCoordination(mPos) - UV2RealCoordination(_prevMousePos);
			//float gap = gapVec.Magnitude();
			//_selectedObj->SetVelocity(Vector2(0.005f * gap, 0));
			//

			_selectedObj->SetActive(true);

			_selectedObj = NULL;
		}
		break;
	case WM_KEYDOWN:
		_input->KeyDown(wParam);

		switch (wParam)
		{
		case VK_DOWN:
		{
			list<Object*>::iterator iter;

			int i = 0;
			for (iter = _objects.begin(); iter != _objects.end(); iter++)
			{
				
				(*iter)->SetVelocity(0, 0);
				(*iter)->SetPosition(Vector2(i * 100 - 200, i*100 - 200));
				i++;
			}
		}
			break;
		default:
			break;
		}
		break;
	case WM_KEYUP:
		_input->KeyUp(wParam);
		break;
	}

	return DefWindowProc(hWnd, message, wParam, lParam);
}

MainWindow::~MainWindow()
{
	_CrtDumpMemoryLeaks();

}

Vector2 MainWindow::Real2UVCoordination(const Vector2& vv)//화면 중심 기준
{
	return Vector2(round(SCREEN_WIDTH / 2 + vv.x), round(SCREEN_HEIGHT / 2 - vv.y));
}

Vector2 MainWindow::UV2RealCoordination(const Vector2& vv)
{
	return Vector2(round(vv.x - SCREEN_WIDTH / 2), round(SCREEN_HEIGHT / 2 - vv.y));
}

bool MainWindow::CheckCircleRadius(const float& xx, const float& yy, const float& mx, const float& my, const float& rr)
{
	if ((xx - mx) * (xx - mx) + (yy - my) * (yy - my) <= rr * rr)
		return true;
	return false;
}

int MainWindow::Run()
{
	MSG msg;
	while (true)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
				break;
			else if (_input->IsKeyDowned(VK_ESCAPE))
				Shutdown();


			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	Shutdown();

	return (int)msg.wParam;
}

void MainWindow::Shutdown()
{
	KillTimer(_hWnd, SIMULATION_FRAME_TIMER);

	Release();

	DestroyWindow(_hWnd);
	_hWnd = NULL;

	UnregisterClass(_szWindowClass, _hInstance);

	_hInstance = NULL;

}

void MainWindow::ClassLoadString(HINSTANCE hInstance)
{
	LoadStringW(hInstance, IDS_APP_TITLE, _szTitle, MAX_LOADSTRING);
	LoadStringW(hInstance, IDC_MY30523PHYSICSIIENGINE, _szWindowClass, MAX_LOADSTRING);
}

void MainWindow::MyResisterClass(HINSTANCE hInstance)
{
	WNDCLASSEX wcex;

	wcex.cbSize = sizeof(WNDCLASSEX);

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MY30523PHYSICSIIENGINE));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDI_MY30523PHYSICSIIENGINE);
	wcex.lpszClassName = _szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

	RegisterClassExW(&wcex);
}

bool MainWindow::CreateSystemWindow(int sW, int sH)
{

	_hWnd = CreateWindowW(_szWindowClass, _szTitle, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX, CW_USEDEFAULT, 0, sW, sH, nullptr, nullptr, _hInstance, nullptr);//최대화 금지

	if (!_hWnd)
		return false;

	ShowWindow(_hWnd, SW_SHOW);
	UpdateWindow(_hWnd);

	return true;
}