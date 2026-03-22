// 30523_Physics_II_Engine.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "30523_Physics_II_Engine.h"
#include "MainWindow.h"



int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);



    if (!MainWindow::Instance()->Initialize(hInstance))
        return false;

    return MainWindow::Instance()->Run();
}