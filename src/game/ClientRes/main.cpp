// cres.dll: the only function that is not of the C runtime. It is the same as
// in Shogo (ClientRes/main.cpp).

#include <windows.h>

extern "C"
BOOL WINAPI DllMain( HINSTANCE hInstance, DWORD dwReason, LPVOID )
{
    return 1;
}
