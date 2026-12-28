// pad_impl.h -- see pad.h. Joystick.cpp includes this file.
//
// Modern build only (KISSSRC_MODERN).

#include <math.h>
#include "pad.h"
#include "../../engine/client/m17_padread.h"
#include "../../game/ClientShellDLL/ClientShell.h"
#include "../../game/ClientShellDLL/PamphletViewer.h"
#include "../../game/ClientShellDLL/Settings.h"
#include "../../game/ClientShellDLL/ShellParts.h"

static char *s_PadBindings[] =
{
	"enabledevice \"##gamepad\"",
	// The shell reads the sticks itself: these variables have no effect.
	"rangebind \"##gamepad\" \"Left Stick X\" 0 0 \"AxisLeftRight\"",
	"rangebind \"##gamepad\" \"Left Stick Y\" 0 0 \"AxisForwardBackward\"",
	"rangebind \"##gamepad\" \"Right Trigger\" 0 0 \"Fire\"",
	"rangebind \"##gamepad\" \"Left Trigger\" 0 0 \"Use\"",
	"rangebind \"##gamepad\" \"A Button\" 0 0 \"Jump\"",
	"rangebind \"##gamepad\" \"B Button\" 0 0 \"Duck\"",
	"rangebind \"##gamepad\" \"X Button\" 0 0 \"Use_Inventory_Item\"",
	"rangebind \"##gamepad\" \"Y Button\" 0 0 \"UseHawkEyes\"",
	"rangebind \"##gamepad\" \"Left Bumper\" 0 0 \"PrevWeapon\"",
	"rangebind \"##gamepad\" \"Right Bumper\" 0 0 \"NextWeapon\"",
	"rangebind \"##gamepad\" \"D-Pad Left\" 0 0 \"PrevInv\"",
	"rangebind \"##gamepad\" \"D-Pad Right\" 0 0 \"NextInv\"",
	"rangebind \"##gamepad\" \"D-Pad Up\" 0 0 \"UseCrystalBall\"",
	"rangebind \"##gamepad\" \"D-Pad Down\" 0 0 \"UseJackInTheBox\"",
	"rangebind \"##gamepad\" \"Left Stick Click\" 0 0 \"MoveUp\"",
	"rangebind \"##gamepad\" \"Right Stick Click\" 0 0 \"UseRageOrb\"",
	"rangebind \"##gamepad\" \"Back\" 0 0 \"Scoreboard\"",
	"\"+PadLayout\" \"1\"",
	0
};

enum PadKey
{
	PADKEY_UP,
	PADKEY_DOWN,
	PADKEY_LEFT,
	PADKEY_RIGHT,
	PADKEY_A,
	PADKEY_B,
	PADKEY_START,
	NUM_PADKEYS
};

#define PAD_REPEAT_FIRST	400			// milliseconds
#define PAD_REPEAT_NEXT		120
#define PAD_MENU_STICK		16384

static int		s_nPadMenuKeys[NUM_PADKEYS] = {VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT, VK_RETURN, VK_ESCAPE, VK_ESCAPE};
static int		s_nPadPlayKeys[NUM_PADKEYS] = {0, 0, 0, 0, 0, 0, VK_ESCAPE};
static int		s_nPadSkipKeys[NUM_PADKEYS] = {0, 0, 0, 0, VK_SPACE, 0, VK_ESCAPE};

static M17PadState	s_Pad;
static bool		s_bPad = false;			// a controller is connected
static bool		s_bPadLayout = false;	// the bindings had their test
static DWORD	s_dwPadHeld = 0;		// the keys of the last frame
static DWORD	s_nPadRepeat[NUM_PADKEYS];


static float PadVar(char *pName, float fDefault, float fMin, float fMax)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		return fDefault;
	float fValue = g_pCommonLT->GetVarValueFloat(hVar);
	return fValue >= fMin && fValue <= fMax ? fValue : fDefault;
}


// The travel of a stick after the dead zone, 0 to 1. The direction is in pX and pY.
static float PadStick(SHORT x, SHORT y, float fDeadZone, float *pX, float *pY)
{
	float fX = x * (1.0f/32767.0f);
	float fY = y * (1.0f/32767.0f);
	float fMag = (float)sqrt(fX*fX + fY*fY);
	if(!s_bPad || fMag <= fDeadZone)
		return 0.0f;
	*pX = fX / fMag;
	*pY = fY / fMag;
	if(fMag > 1.0f)
		fMag = 1.0f;
	return (fMag - fDeadZone) / (1.0f - fDeadZone);
}


static DWORD PadHeldKeys()
{
	DWORD dwHeld = 0;
	WORD wButtons = s_Pad.wButtons;

	if((wButtons & M17PAD_DPAD_UP) || s_Pad.sThumbLY > PAD_MENU_STICK)
		dwHeld |= 1 << PADKEY_UP;
	if((wButtons & M17PAD_DPAD_DOWN) || s_Pad.sThumbLY < -PAD_MENU_STICK)
		dwHeld |= 1 << PADKEY_DOWN;
	if((wButtons & M17PAD_DPAD_LEFT) || s_Pad.sThumbLX < -PAD_MENU_STICK)
		dwHeld |= 1 << PADKEY_LEFT;
	if((wButtons & M17PAD_DPAD_RIGHT) || s_Pad.sThumbLX > PAD_MENU_STICK)
		dwHeld |= 1 << PADKEY_RIGHT;
	if(wButtons & M17PAD_A)
		dwHeld |= 1 << PADKEY_A;
	if(wButtons & M17PAD_B)
		dwHeld |= 1 << PADKEY_B;
	if(wButtons & M17PAD_START)
		dwHeld |= 1 << PADKEY_START;
	return dwHeld;
}


void ModernPadUpdate(CClientShell *pShell)
{
	s_bPad = M17PadRead_State(&s_Pad) != 0;
	if(!s_bPadLayout)
	{
		s_bPadLayout = true;
		if(PadVar("PadLayout", 0.0f, 0.0f, 1.0f) == 0.0f)
		{
			for(int i=0; s_PadBindings[i]; i++)
				g_pCommonLT->RunConsoleString(s_PadBindings[i]);
		}
	}

	DWORD dwHeld = s_bPad ? PadHeldKeys() : 0;
	DWORD dwOld = s_dwPadHeld;
	DWORD nNow = GetTickCount();
	s_dwPadHeld = dwHeld;

	for(int i=0; i < NUM_PADKEYS; i++)
	{
		// A key can change the state of the shell.
		int *pKeys = s_nPadMenuKeys;
		if(pShell->m_nState == CLIENTSTATE_MOVIES || pShell->m_nState == CLIENTSTATE_ENDMOVIE)
			pKeys = s_nPadSkipKeys;
		else if(pShell->m_nState == CLIENTSTATE_PLAY && !g_PamphletViewer.m_bOpen && !pShell->m_Messages.IsOpen())
			pKeys = IsSceneOn() ? s_nPadSkipKeys : s_nPadPlayKeys;

		DWORD dwBit = 1 << i;
		int nKey = pKeys[i];
		if((dwHeld & dwBit) && !(dwOld & dwBit))
		{
			s_nPadRepeat[i] = nNow + PAD_REPEAT_FIRST;
			if(nKey)
				pShell->OnKeyDown(nKey, 0);
		}
		else if((dwHeld & dwBit) && i <= PADKEY_RIGHT && (long)(nNow - s_nPadRepeat[i]) >= 0)
		{
			s_nPadRepeat[i] = nNow + PAD_REPEAT_NEXT;
			if(nKey)
				pShell->OnKeyDown(nKey, 1);
		}
		else if(!(dwHeld & dwBit) && (dwOld & dwBit) && nKey)
			pShell->OnKeyUp(nKey);
	}
}


void ModernPadLook(float *pYaw, float *pPitch, float fFrameTime)
{
	float x, y;

	*pYaw = *pPitch = 0.0f;
	float fTravel = PadStick(s_Pad.sThumbRX, s_Pad.sThumbRY, PadVar("PadLookDeadZone", 0.2f, 0.0f, 0.9f), &x, &y);
	if(fTravel <= 0.0f)
		return;
	if(fFrameTime < 0.0f)
		fFrameTime = 0.0f;
	else if(fFrameTime > 0.1f)
		fFrameTime = 0.1f;

	fTravel = (float)pow(fTravel, PadVar("PadLookCurve", 2.0f, 1.0f, 4.0f));
	fTravel *= PadVar("PadLookSpeed", 1.0f, 0.1f, 5.0f) * fFrameTime;
	*pYaw = x * fTravel * 3.0f;
	*pPitch = y * fTravel * -2.0f;
	if(g_pSettings->m_Group0[5].m_fValue != 0.0f)
		*pPitch = -*pPitch;
}


bool ModernPadMove(float *pRight, float *pForward, float *pSpeed)
{
	*pSpeed = PadStick(s_Pad.sThumbLX, s_Pad.sThumbLY, PadVar("PadMoveDeadZone", 0.2f, 0.0f, 0.9f), pRight, pForward);
	return *pSpeed > 0.0f;
}
