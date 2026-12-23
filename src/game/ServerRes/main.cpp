// sres.dll: the only function that is not of the C runtime. It is the same as
// in Shogo (ServerRes/MAIN.CPP).

#include <windows.h>

extern "C"
BOOL WINAPI DllMain( HINSTANCE hInstance, DWORD dwReason, LPVOID )
{
    return 1;
}
