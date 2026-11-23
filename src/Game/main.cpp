#include "pch.h"
#include "main.h"

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR cmdLine, int cmdShow)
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

    CPU_RUN(::GetSystemMetrics(SM_CXSCREEN), ::GetSystemMetrics(SM_CYSCREEN), true);
    return 0;

}