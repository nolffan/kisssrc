// Joystick.cpp -- tells if the engine has a joystick, and starts it.
//
// cshell.dll 0x200d44a0 to 0x200d4610. The names are ours.

#include <stdio.h>
#include "Joystick.h"

#define MAX_DEVICE_NAME		0x80

Joystick	g_Joystick;
#ifdef KISSSRC_MODERN

#include "../../modern/cshell/pad_impl.h"
#endif


Joystick::Joystick()
{
}


Joystick::~Joystick()
{
}


bool Joystick::IsOn()
{
	if(!g_pClientDE)
		return false;

	char sName[MAX_DEVICE_NAME];
	memset(sName, 0, sizeof(sName));
	if(g_pClientDE->GetDeviceName(DEVICETYPE_JOYSTICK, sName, MAX_DEVICE_NAME-1) != LT_OK)
		return false;

#ifdef KISSSRC_MODERN
	DBOOL bEnabled = DFALSE;
	g_pClientDE->IsDeviceEnabled(sName, &bEnabled);
	return bEnabled != DFALSE;
#else
	bool bEnabled = false;
	g_pClientDE->IsDeviceEnabled(sName, (DBOOL*)&bEnabled);
	return bEnabled;
#endif
}


bool Joystick::Enable()
{
	if(!g_pClientDE)
		return false;

	char sName[MAX_DEVICE_NAME];
	memset(sName, 0, sizeof(sName));
	if(g_pClientDE->GetDeviceName(DEVICETYPE_JOYSTICK, sName, MAX_DEVICE_NAME-1) != LT_OK)
		return false;

	char sCommand[0x100];
	sprintf(sCommand, "EnableDevice \"%s\"", sName);
	g_pCommonLT->RunConsoleString(sCommand);

	bool bEnabled = false;
	g_pClientDE->IsDeviceEnabled(sName, (DBOOL*)&bEnabled);
	return bEnabled;
}
