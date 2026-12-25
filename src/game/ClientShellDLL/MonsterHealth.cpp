// MonsterHealth.cpp -- the bars with the health of the monsters near the player.
//
// cshell.dll 0x200b86f0 to 0x200b95d0. The names are ours.

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include "MonsterHealth.h"
#include "BitmapFont.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "DisplayMgr.h"
#include "StrCopy.h"

#define MAX_BARS			10
#define NUM_BAR_TYPES		3
#define BAR_NAME_LEN		0x20
#define BAR_TOP				100		// of the first bar on the screen
#define BAR_WAIT_TIME		3.0f	// a bar stays for this time
#define BAR_SLIDE_TIME		0.5f	// then it moves off the screen

enum BarState
{
	BAR_FREE,
	BAR_ON,
	BAR_WAIT,				// the server does not send it now
	BAR_SLIDE
};

// The name of a monster.
class BarName
{
	public:

		void			Set(char *pText)		{CopyString(m_Text, pText, BAR_NAME_LEN-1);}
		char*			Format(char *pFormat, ...);			// 0x200b95a0
						operator char*()		{return m_Text;}

		char			m_Text[BAR_NAME_LEN];
};

// The size is 0x38.
class HealthBar
{
	public:

						HealthBar();						// 0x200b93f0
		void			Hide();								// 0x200b9400
		void			Set(int nType, HLOCALOBJ hObject, char *pName, float fHealth);		// 0x200b9440
		void			Start(int nType, HLOCALOBJ hObject, char *pName, float fHealth);	// 0x200b9500

		int				m_nState;			// +0x00: BAR_
		float			m_fTime;			// +0x04: in this state
		int				m_nType;			// +0x08: for s_nBarWidths
		HLOCALOBJ		m_hObject;			// +0x0c
		BarName			m_Name;				// +0x10
		float			m_fHealth;			// +0x30: 0 to 1
		float			m_fNewHealth;		// +0x34
};

// A picture with its size.
class BarPicture
{
	public:

						BarPicture()		{m_hSurface = 0;}
						~BarPicture()		{Free();}
		void			Free()
		{
			if(m_hSurface)
				g_pClientDE->DeleteSurface(m_hSurface);
			m_hSurface = 0;
		}
		void			Load(char *pName)
		{
			m_hSurface = g_pClientDE->CreateSurfaceFromBitmap(pName);
			if(!m_hSurface)
				ConsolePrintf("Could not load %s for monster health bars.");	// RETAIL BUG: the name is not an argument
			else
			{
				g_pClientDE->GetSurfaceDims(m_hSurface, &m_nWidth, &m_nHeight);
				m_rRect.left = 0;
				m_rRect.right = m_nWidth;
				m_rRect.top = 0;
				m_rRect.bottom = m_nHeight;
			}
		}
		void			Draw(HSURFACE hDest, int x, int y)
		{
			DRect rDest, rSrc;
			rDest.left = x;
			rDest.top = y;
			rDest.right = x + m_nWidth;
			rDest.bottom = y + m_nHeight;
			rSrc = m_rRect;
			g_pClientDE->ScaleSurfaceToSurface(hDest, m_hSurface, &rDest, &rSrc);
		}

		HSURFACE		m_hSurface;			// +0x00
		DDWORD			m_nWidth;			// +0x04
		DDWORD			m_nHeight;			// +0x08
		DRect			m_rRect;			// +0x0c
};

static HealthBar	s_Bars[MAX_BARS];		// 0x201c5a28
static BarPicture	s_BarBack;				// 0x201c5a08
static BarPicture	s_BarLeft;				// 0x201c59e8
static BarPicture	s_BarRight;				// 0x201c59c8
static BarPicture	s_BarTop;				// 0x201c59a8
static BarPicture	s_BarBottom;			// 0x201c5988
static BarPicture	s_Bar;					// 0x201c5968
static BitmapFont	*s_pBarFont;			// 0x201c5c58

static const DDWORD	s_nBarWidths[NUM_BAR_TYPES] = {100, 130, 180};		// 0x200ff648


void InitMonsterHealth()
{
	for(HealthBar *pBar = s_Bars; pBar < &s_Bars[MAX_BARS]; pBar++)
		pBar->m_nState = BAR_FREE;

	if(!s_pBarFont)
	{
		s_pBarFont = new BitmapFont;
		s_pBarFont->Init(g_pClientDE, g_pClientShell->m_pDisplay, "interface/fonthud_white_n.pcf", true);
	}

	s_BarBack.Load("hud/monsterhealth/monsterhealth_bg.pcx");
	s_Bar.Load("hud/monsterhealth/monsterhealth_bar.pcx");
	s_BarLeft.Load("hud/monsterhealth/monsterhealth_bg_left.pcx");
	s_BarRight.Load("hud/monsterhealth/monsterhealth_bg_right.pcx");
	s_BarTop.Load("hud/monsterhealth/monsterhealth_bg_top.pcx");
	s_BarBottom.Load("hud/monsterhealth/monsterhealth_bg_bottom.pcx");
}


void ReadMonsterHealth(HMESSAGEREAD hRead)
{
	DDWORD nBars = g_pClientDE->ReadFromMessageByte(hRead);
	if(nBars > MAX_BARS)
		nBars = MAX_BARS;

	for(DDWORD i=0; i < nBars; i++)
	{
		if(!g_pClientDE->ReadFromMessageByte(hRead))
			s_Bars[i].Hide();
		else
		{
			BarName name;
			DBYTE nType = g_pClientDE->ReadFromMessageByte(hRead);
			HLOCALOBJ hObject = g_pClientDE->ReadFromMessageObject(hRead);
			name.Format(g_pClientDE->ReadFromMessageString(hRead));
			float fHealth = g_pClientDE->ReadFromMessageFloat(hRead);
			s_Bars[i].Set(nType, hObject, name, fHealth);
		}
	}
}


void UpdateMonsterHealth(float fTime)
{
	for(HealthBar *pBar = s_Bars; pBar < &s_Bars[MAX_BARS]; pBar++)
	{
		if(pBar->m_nState == BAR_FREE)
			continue;

		pBar->m_fHealth = pBar->m_fNewHealth;
		if(pBar->m_nState == BAR_SLIDE)
		{
			pBar->m_fTime += fTime;
			if(pBar->m_fTime >= BAR_SLIDE_TIME)
				pBar->m_nState = BAR_FREE;
		}
		else if(pBar->m_nState == BAR_WAIT)
		{
			pBar->m_fTime += fTime;
			if(pBar->m_fTime >= BAR_WAIT_TIME)
			{
				pBar->m_nState = BAR_SLIDE;
				pBar->m_fTime = 0.0f;
			}
		}
	}
}


void DrawMonsterHealth()
{
	if(!s_pBarFont)
		return;

	HSURFACE hScreen = g_pClientDE->GetScreenSurface();
	if(!hScreen)
		return;

	DDWORD nTop = BAR_TOP;
	DDWORD nScreenWidth = g_pClientShell->m_pDisplay->m_nWidth;
	DDWORD nStep = s_BarBottom.m_nHeight + s_BarTop.m_nHeight + s_BarBack.m_nHeight;

	for(HealthBar *pBar = s_Bars; pBar < &s_Bars[MAX_BARS]; pBar++, nTop += nStep)
	{
		if(pBar->m_nState == BAR_FREE || pBar->m_nType < 0 || pBar->m_nType >= NUM_BAR_TYPES)
			continue;

		float fTime = pBar->m_fTime;
		DDWORD nWidth = s_nBarWidths[pBar->m_nType];
		int nSlide = 0;
		if(pBar->m_nState == BAR_SLIDE)
			nSlide = (int)(fTime * (1.0f / BAR_SLIDE_TIME) * nWidth);

		DDWORD nBarHeight = s_BarBack.m_nHeight;
		DDWORD x = nSlide - s_BarRight.m_nWidth - nWidth + nScreenWidth;
		DDWORD y = nTop + s_BarTop.m_nHeight;

		// The frame.
		s_BarLeft.Draw(hScreen, x - s_BarLeft.m_nWidth, y - s_BarTop.m_nHeight);
		s_BarRight.Draw(hScreen, x + nWidth, y - s_BarTop.m_nHeight);

		DRect rDest, rSrc;
		rDest.left = x;
		rDest.top = y - s_BarTop.m_nHeight;
		rDest.right = x + nWidth;
		rDest.bottom = rDest.top + s_BarTop.m_nHeight;
		rSrc = s_BarTop.m_rRect;
		g_pClientDE->ScaleSurfaceToSurface(hScreen, s_BarTop.m_hSurface, &rDest, &rSrc);

		rDest.left = x;
		rDest.top = y + s_BarBack.m_nHeight;
		rDest.right = x + nWidth;
		rDest.bottom = rDest.top + s_BarBottom.m_nHeight;
		rSrc = s_BarBottom.m_rRect;
		g_pClientDE->ScaleSurfaceToSurface(hScreen, s_BarBottom.m_hSurface, &rDest, &rSrc);

		// The health is on the right.
		DDWORD nHealth = (DDWORD)(int)((float)nWidth * pBar->m_fHealth);
		if(pBar->m_fHealth > 0.0f && nHealth < 1)
			nHealth = 1;
		float fLost = 1.0f - pBar->m_fHealth;
		DDWORD nMiddle = nWidth - nHealth + x;

		rDest.left = x;
		rDest.top = y;
		rDest.right = nMiddle;
		rDest.bottom = y + nBarHeight;
		rSrc.left = 0;
		rSrc.top = 0;
		rSrc.right = (int)((float)s_BarBack.m_nWidth * fLost);
		rSrc.bottom = s_BarBack.m_nHeight;
		g_pClientDE->ScaleSurfaceToSurface(hScreen, s_BarBack.m_hSurface, &rDest, &rSrc);

		rDest.left = nMiddle;
		rDest.top = y;
		rDest.right = nMiddle + nHealth;
		rDest.bottom = y + nBarHeight;
		rSrc.left = (int)((float)s_Bar.m_nWidth * fLost);
		rSrc.top = 0;
		rSrc.right = s_Bar.m_nWidth;
		rSrc.bottom = s_Bar.m_nHeight;
		g_pClientDE->ScaleSurfaceToSurface(hScreen, s_Bar.m_hSurface, &rDest, &rSrc);

		// The name flashes while the bar waits.
		if(pBar->m_nState != BAR_WAIT || fTime - floor(fTime * 4.0f) * 0.25f <= 0.125f)
		{
			DDWORD nDisplayHeight = g_pClientShell->m_pDisplay->m_nHeight;
			int xText = (nWidth >> 1) + x;
			int yText = ((nStep - s_pBarFont->GetHeight()) >> 1) - (int)((float)nDisplayHeight * (-1.0f/480.0f)) + nTop;
			s_pBarFont->PrintAligned(hScreen, xText, yText, ALIGN_CENTER, "%s", (char*)pBar->m_Name);
		}
	}
}


void TermMonsterHealth()
{
	if(s_pBarFont)
	{
		delete s_pBarFont;
		s_pBarFont = 0;
	}

	s_BarBack.Free();
	s_Bar.Free();
	s_BarLeft.Free();
	s_BarRight.Free();
}


HealthBar::HealthBar()
{
	m_Name.m_Text[0] = 0;
	m_nState = BAR_FREE;
}


void HealthBar::Hide()
{
	if(m_nState == BAR_SLIDE || m_nState == BAR_WAIT || m_nState == BAR_FREE)
		return;

	if(m_fNewHealth > 0.0f)
	{
		m_nState = BAR_WAIT;
		m_fTime = 0.0f;
	}
	else
	{
		m_nState = BAR_SLIDE;
		m_fTime = 0.0f;
	}
}


void HealthBar::Set(int nType, HLOCALOBJ hObject, char *pName, float fHealth)
{
	if(fHealth < 0.0f)
		fHealth = 0.0f;
	else if(fHealth > 1.0f)
		fHealth = 1.0f;

	if(m_nState == BAR_FREE || m_nState == BAR_SLIDE)
	{
		Start(nType, hObject, pName, fHealth);
		return;
	}

	if(hObject != m_hObject)
		Start(nType, hObject, pName, fHealth);
	m_Name.Set(pName);
	m_fNewHealth = fHealth;
}


void HealthBar::Start(int nType, HLOCALOBJ hObject, char *pName, float fHealth)
{
	if(fHealth < 0.0f)
		fHealth = 0.0f;
	else if(fHealth > 1.0f)
		fHealth = 1.0f;

	m_nState = BAR_ON;
	m_nType = nType;
	m_hObject = hObject;
	m_Name.Set(pName);
	m_fHealth = m_fNewHealth = fHealth;
}


char* BarName::Format(char *pFormat, ...)
{
	va_list marker;
	va_start(marker, pFormat);
	_vsnprintf(m_Text, BAR_NAME_LEN, pFormat, marker);
	va_end(marker);
	m_Text[BAR_NAME_LEN-1] = 0;
	return m_Text;
}
