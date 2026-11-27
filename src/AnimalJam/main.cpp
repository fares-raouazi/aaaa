#include "pch.h"

#include "main.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int cmdShow)
{
    //#ifdef _DEBUG
//    _CrtSetDbgFlag(
//        _CRTDBG_ALLOC_MEM_DF |
//        _CRTDBG_LEAK_CHECK_DF
//    );
//
//    _CrtSetBreakAlloc(623);
//
//#endif
    CPU_RUN(::GetSystemMetrics(SM_CXSCREEN), ::GetSystemMetrics(SM_CYSCREEN), false);
	return 0;
}
