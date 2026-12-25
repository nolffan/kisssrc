// MapErrors.cpp -- the errors of the level, which the client writes on the screen.
//
// cshell.dll 0x200b82a0 to 0x200b86f0. The names are ours.

#include "MapErrors.h"
#include "BitmapFont.h"
#include "ClientShell.h"
#include "PtrList.h"
#include "Settings.h"
#include "StrCopy.h"

#define MAX_MAP_ERRORS		18
#define MAP_ERROR_TIME		30.0f
#define MAP_ERROR_LEN		0x100
#define MAP_ERROR_TOP		200
#define MAP_ERROR_HEIGHT	14

// The size is 0x104.
struct MapError
{
				MapError(char *pText);		// 0x200b82a0

	char		m_Text[MAP_ERROR_LEN];		// +0x000
	float		m_fTime;					// +0x100: on the screen
};

static OwnerPtrList<MapError>	s_MapErrors;		// 0x201c5950
static BitmapFont	*s_pErrorFont;					// 0x201c595c
static bool			s_bMapErrors;					// 0x201c5960: the font and the list are ready


MapError::MapError(char *pText)
{
	m_Text[0] = 0;
	CopyString(m_Text, pText, MAP_ERROR_LEN-1);
	m_fTime = 0.0f;
}


void InitMapErrors()
{
	if(s_bMapErrors == true)
		return;

	s_MapErrors.Create(MAX_MAP_ERRORS);
	if(!s_pErrorFont)
	{
		s_pErrorFont = new BitmapFont;
		s_pErrorFont->Init(g_pClientDE, g_pClientShell->m_pDisplay, "Interface/5x6_white.pcf", true);
	}
	g_pCommonLT->RunConsoleString("ShowMapErrors 1");
	s_bMapErrors = true;
}


void AddMapError(char *pText)
{
	if(!s_bMapErrors)
		InitMapErrors();

	if(s_MapErrors.m_nItems < MAX_MAP_ERRORS)
		s_MapErrors.AddItem(new MapError(pText));
}


void UpdateMapErrors(float fTime)
{
	for(int i=0; i < s_MapErrors.m_nItems; i++)
	{
		MapError *pError = s_MapErrors.Get(i);
		pError->m_fTime += fTime;
		if(pError->m_fTime >= MAP_ERROR_TIME)
		{
			s_MapErrors.DeleteItem(i);
			i--;
		}
	}
}


void DrawMapErrors()
{
	if(!s_pErrorFont || !(DBYTE)(int)g_pSettings->m_Group0ccc[1].m_fValue)
		return;

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("ShowMapErrors");
	if(hVar && g_pCommonLT->GetVarValueFloat(hVar) == 0.0f)
		return;

	HSURFACE hScreen = g_pClientDE->GetScreenSurface();
	if(!hScreen)
		return;

	DDWORD nWidth = -1;
	DDWORD nHeight = -1;
	g_pClientDE->GetSurfaceDims(hScreen, &nWidth, &nHeight);
	if(nWidth == -1 || nHeight == -1)
		return;

	int y = MAP_ERROR_TOP;
	for(int i=0; i < s_MapErrors.m_nItems; i++)
	{
		s_pErrorFont->PrintAligned(hScreen, 0, y, 0, "%s", s_MapErrors.Get(i)->m_Text);
		y += MAP_ERROR_HEIGHT;
	}
}


void TermMapErrors()
{
	s_MapErrors.DeleteAll();
	if(s_pErrorFont)
	{
		delete s_pErrorFont;
		s_pErrorFont = 0;
	}
	s_bMapErrors = false;
}
