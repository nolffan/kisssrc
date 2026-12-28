// ViewSize.cpp -- the part of the screen that shows the world, and its field of view.
//
// cshell.dll 0x200d3250 to 0x200d3780. The names are ours.

#include "ViewSize.h"
#include "CameraStates.h"
#include "ClientShell.h"
#include "DisplayMgr.h"
#include "FogMgr.h"
#ifdef KISSSRC_MODERN
#include "ConVar.h"
#include <math.h>
#endif

#define MIN_FOV		(MATH_PI / 180.0f)
#define MAX_FOV		(MATH_PI * 179.0f / 180.0f)

static float	s_fFovY;				// 0x201d16f0
static float	s_fFovX;				// 0x201d16f4
static int		s_nBottom;				// 0x201d16f8
static int		s_nRight;				// 0x201d16fc
static int		s_nTop;					// 0x201d1700
static int		s_nLeft;				// 0x201d1704
static DDWORD	s_nScreenHeight;		// 0x201d1708
static DDWORD	s_nScreenWidth;			// 0x201d170c
static bool		s_bLetterbox;			// 0x201d1710

float			g_fViewFOV = MATH_HALFPI;	// 0x2011baec
#ifdef KISSSRC_MODERN

// M-9: the field of view of the settings is that of a screen of 4:3. On a
// wider screen the view is wider, with the same height. (Retail keeps the
// width, and cuts the top and the bottom.) M-12: the view of a cinematic
// has 16:9 already.
static void GetModernView(DDWORD nWidth, DDWORD nHeight, float *pFovX, float *pFovY)
{
	if(s_bLetterbox || nWidth * 3 <= nHeight * 4)
	{
		*pFovY = *pFovX / nWidth * nHeight;
		return;
	}

	*pFovY = *pFovX * (3.0f/4.0f);
	*pFovX = 2.0f * (float)atan(tan(*pFovX * 0.5f) * nWidth * 3.0f / (nHeight * 4.0f));
	if(*pFovX > MAX_FOV)
		*pFovX = MAX_FOV;
}
#endif


void StartLetterbox()
{
	s_bLetterbox = true;
	g_pClientShell->m_pDisplay->RequestClear();
}


void StopLetterbox()
{
	s_bLetterbox = false;
	g_pClientShell->m_pDisplay->RequestClear();
}


void SetViewFOV(float fFov, HLOCALOBJ *phCamera)
{
	if(fFov < MIN_FOV)
		fFov = MIN_FOV;
	else if(fFov > MAX_FOV)
		fFov = MAX_FOV;

	if(fFov != g_fViewFOV)
	{
		g_fViewFOV = fFov;
		g_pClientShell->m_pDisplay->RequestClear();

		DisplayMgr *pDisplay = g_pClientShell->m_pDisplay;
		DDWORD nWidth = pDisplay->m_nWidth;
		DDWORD nHeight = pDisplay->m_nHeight;
#ifdef KISSSRC_MODERN
		float fFovY;
		GetModernView(nWidth, nHeight, &fFov, &fFovY);
		g_pClientDE->SetCameraFOV(*phCamera, fFov, fFovY);
#else
		g_pClientDE->SetCameraFOV(*phCamera, fFov, fFov / nWidth * nHeight);
#endif
	}
}


float GetDefaultFOV()
{
	return MATH_HALFPI;
}


static inline void GetLetterboxSize(DDWORD *pWidth, DDWORD *pHeight)
{
#ifdef KISSSRC_MODERN
	// M-12: the 4:3 option gives the picture of a 4:3 screen, with its bars.
	*pWidth = s_nScreenWidth;
	if(GetVarFloat("RestrictCinematicsTo4x3") != 0.0f && *pWidth * 3 > s_nScreenHeight * 4)
		*pWidth = s_nScreenHeight * 4 / 3;
	*pHeight = (DDWORD)(*pWidth * (9.0f/16.0f));
#else
	*pWidth = s_nScreenWidth;
	*pHeight = (DDWORD)(s_nScreenWidth * (9.0f/16.0f));
#endif
	if(*pHeight > s_nScreenHeight)
	{
		*pHeight = s_nScreenHeight;
		*pWidth = (DDWORD)(s_nScreenHeight * (16.0f/9.0f));
	}
}


void UpdateViewRect(HLOCALOBJ *phCamera)
{
	HSURFACE hScreen = g_pClientDE->GetScreenSurface();
	DisplayMgr *pDisplay = g_pClientShell->m_pDisplay;

	if(!hScreen || !pDisplay)
		return;

	if(pDisplay->m_bClear == true)
	{
		DDWORD nWidth, nHeight;

		g_pClientDE->GetSurfaceDims(hScreen, &s_nScreenWidth, &s_nScreenHeight);
		if(!s_bLetterbox)
		{
			nWidth = s_nScreenWidth;
			nHeight = s_nScreenHeight;
		}
		else
			GetLetterboxSize(&nWidth, &nHeight);

		s_nLeft = (s_nScreenWidth - nWidth) / 2;
		s_nTop = (s_nScreenHeight - nHeight) / 2;
		s_nRight = s_nLeft + nWidth;
		s_nBottom = s_nTop + nHeight;

		GetCameraStateFOV(&s_fFovX, &s_fFovY);
#ifdef KISSSRC_MODERN
		GetModernView(nWidth, nHeight, &s_fFovX, &s_fFovY);
#else
		s_fFovY = s_fFovX / nWidth * nHeight;
#endif
	}

	g_pClientDE->SetCameraRect(*phCamera, DFALSE, s_nLeft, s_nTop, s_nRight, s_nBottom);
	g_pClientDE->SetCameraFOV(*phCamera, s_fFovX, s_fFovY);
}


#define BLACK	g_pClientDE->SetupColor2(g_vZero.x, g_vZero.y, g_vZero.z, DFALSE)

void DrawBlackBars()
{
	if(s_bLetterbox != true)
		return;

	HSURFACE hScreen = g_pClientDE->GetScreenSurface();

	if(g_pClientShell->m_pDisplay->m_bClear == true ||
		(g_FogMgr.m_Current.m_bFog != 1 && g_FogMgr.m_Current.m_bClipping != 1))
	{
		DDWORD nWidth, nHeight;
		DRect rc;

		g_pClientDE->GetSurfaceDims(hScreen, &s_nScreenWidth, &s_nScreenHeight);
		GetLetterboxSize(&nWidth, &nHeight);

		s_nLeft = (s_nScreenWidth - nWidth) / 2;
		s_nRight = s_nLeft + nWidth;
		s_nTop = (s_nScreenHeight - nHeight) / 2;
		s_nBottom = s_nTop + nHeight;

		rc.left = 0;
		rc.top = 0;
		rc.right = s_nScreenWidth;
		rc.bottom = s_nTop;
		g_pClientDE->FillRect(hScreen, &rc, BLACK);

		rc.left = 0;
		rc.top = s_nBottom;
		rc.right = s_nScreenWidth;
		rc.bottom = s_nBottom + s_nTop;
		g_pClientDE->FillRect(hScreen, &rc, BLACK);

		if(s_nLeft > 0)
		{
			rc.left = 0;
			rc.top = s_nTop;
			rc.right = s_nLeft;
			rc.bottom = s_nTop + nHeight;
			g_pClientDE->FillRect(hScreen, &rc, BLACK);
		}
		if(s_nRight < (int)s_nScreenWidth)
		{
			rc.left = s_nRight;
			rc.top = s_nTop;
			rc.right = s_nScreenWidth;
			rc.bottom = s_nTop + nHeight;
			g_pClientDE->FillRect(hScreen, &rc, BLACK);
		}
	}
}
