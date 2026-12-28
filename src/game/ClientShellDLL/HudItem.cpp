// HudItem.cpp -- one part of the HUD.
//
// cshell.dll 0x2009ff00 to 0x200a0bbb. The names are ours.

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "HudMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"
#include "Settings.h"

typedef char CheckHudItem[sizeof(HudItem) == 0xa0 ? 1 : -1];

#define HUD_SETTINGS		10			// the group of the settings
#define SLIDE_TIME			0.25f

#define STATE_PAUSED		6			// CLIENTSTATE_PAUSED

HudFont g_HudFontList[] =				// 0x20113560
{
	{"hud/numbers.pcx", -1},
	{"interface/fonthud_white_n.pcx", -1},
	{"interface/5x6_yellow2.pcx", -1},
	{"interface/5x6_grey.pcx", -1},
	{"interface/5x6_white.pcx", -1},
	{"interface/arial.pcx", -1},
	{0, 0}
};

static char s_Text[HUD_TEXT_SIZE];		// 0x201c0f98


HudItem::HudItem(int nID, HudMgr *pMgr)
{
	m_nID = nID;
	m_pMgr = pMgr;
	m_pShell = pMgr->m_pShell;
	m_pDisplay = m_pShell->m_pDisplay;
	m_hTransparent = 0;
	m_pSurfaces = 0;
	m_bEnabled = true;
	m_bOn = true;
	m_bAutoHide = false;
	m_nSlide = 0;
	m_fSlideY = 0.0f;
	m_fSlideX = 0.0f;
	m_fSlideStop = 0.0f;
	m_nCommand = 0;
}


HudItem::~HudItem()
{
	for(HudSurface *pSurface = m_pSurfaces; pSurface; pSurface++)
	{
		if(!pSurface->m_pFile)
			break;
		if(pSurface->m_hSurface)
		{
			g_pClientDE->DeleteSurface(pSurface->m_hSurface);
			pSurface->m_hSurface = 0;
		}
	}

	if(m_hTransparent)
	{
		g_pClientDE->DeleteColor(m_hTransparent);
		m_hTransparent = 0;
	}
}


void HudItem::LoadSurfaces()
{
	for(HudSurface *pSurface = m_pSurfaces; pSurface->m_pFile; pSurface++)
	{
		pSurface->m_hSurface = g_pClientDE->CreateSurfaceFromBitmap(pSurface->m_pFile);
		if(pSurface->m_hSurface)
		{
			// Each surface makes a new color. Only the last one gets a delete.
			m_hTransparent = g_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
			g_pClientDE->GetSurfaceDims(pSurface->m_hSurface, &pSurface->m_nWidth, &pSurface->m_nHeight);
			g_pClientDE->OptimizeSurface(pSurface->m_hSurface, m_hTransparent);
		}
	}

	for(HudFont *pFont = m_pFonts; pFont->m_pName; pFont++)
		pFont->m_nFont = g_HudFonts.Load(pFont->m_pName);

	GetSize(&m_nWidth, &m_nHeight);
}


void HudItem::SetPos(int x, int y, DDWORD nFlags)
{
	m_nPosFlags = 0;
	if(!(nFlags & (HUDPOS_SCALEX | HUDPOS_CENTER)))
		m_nPosFlags = (x < 320) ? HUDPOS_LEFT : HUDPOS_RIGHT;
	if(!(nFlags & HUDPOS_SCALEY))
	{
		if(y < 240)
			m_nPosFlags |= HUDPOS_TOP;
		else
			m_nPosFlags |= HUDPOS_BOTTOM;
	}

	m_nX = x;
	m_nY = y;
	m_nPosFlags |= nFlags;
	m_fScaleX = x * (1.0f/640.0f);
	m_fScaleY = y * (1.0f/480.0f);
}


void HudItem::GetPos(int *pX, int *pY)
{
	DDWORD nWidth = m_pDisplay->m_nWidth;
	DDWORD nHeight = m_pDisplay->m_nHeight;
	int x, y;

	if(m_nPosFlags & HUDPOS_SCALEX)
		x = (int)(nWidth * m_fScaleX);
	else if(m_nPosFlags & HUDPOS_RIGHT)
		x = m_nX + nWidth - 640;
	else if(m_nPosFlags & HUDPOS_CENTER)
		x = nWidth / 2 + m_nX - 320;
	else
		x = m_nX;

	if(m_nPosFlags & HUDPOS_SCALEY)
		y = (int)(nHeight * m_fScaleY);
	else if(m_nPosFlags & HUDPOS_BOTTOM)
		y = m_nY + nHeight - 480;
	else
		y = m_nY;

	*pX = x;
	*pY = y;
}


void HudItem::GetSize(int *pWidth, int *pHeight)
{
	*pWidth = m_pSurfaces[1].m_nWidth;
	*pHeight = m_pSurfaces[3].m_nHeight + m_pSurfaces[2].m_nHeight + m_pSurfaces[1].m_nHeight + m_pSurfaces[0].m_nHeight;
}


// The command "toggle" with pData = 1 comes from a key of the player.
void HudItem::Command(char *pCommand, void *pData)
{
	if(stricmp(pCommand, "toggle") != 0)
		return;

	m_bOn ^= 1;
	m_nSlide = m_bOn ? -1 : 1;
	if(!m_SlideTimer.IsActive())
		m_SlideTimer.Start(SLIDE_TIME);
	else
		m_SlideTimer.Reverse();
	UpdateSlide(0.0f);

	switch(m_nID)
	{
		case HUD_HEALTH:
			g_pSettings->SetOn(HUD_SETTINGS, 7, m_bOn);
			break;
		case HUD_AMMO:
			g_pSettings->SetOn(HUD_SETTINGS, 8, m_bOn);
			break;
		case HUD_INVENTORY:
			g_pSettings->SetFloat(HUD_SETTINGS, 0, (float)!m_bOn);
			break;
		case HUD_WEAPONS:
			g_pSettings->SetOn(HUD_SETTINGS, 1, m_bOn);
			break;
		case HUD_ARMOR:
			g_pSettings->SetOn(HUD_SETTINGS, 2, m_bOn);
			break;
		case HUD_CHAOS:
			g_pSettings->SetOn(HUD_SETTINGS, 3, m_bOn);
			break;
		case HUD_CLUE:
			g_pSettings->SetOn(HUD_SETTINGS, 4, m_bOn);
			break;
		case HUD_SCORE:
			g_pSettings->SetOn(HUD_SETTINGS, 5, m_bOn);
			break;
		case HUD_TIME:
			g_pSettings->SetOn(HUD_SETTINGS, 6, m_bOn);
			break;
		case HUD_STATS:
		case HUD_TIMERS:
			g_pSettings->SetOn(HUD_SETTINGS, 9, m_bOn);
			break;
	}

	if(pData == (void*)1)
		m_pMgr->m_nLayout = -1;
}


// Moves an item to the side of the screen, or back.
void HudItem::UpdateSlide(float fTime)
{
	if(m_pShell->m_nState == STATE_PAUSED)
		return;

	float fMove;
	if(m_fSlideStop != 0.0f)
	{
		if(m_SlideTimer.GetFraction() < m_fSlideStop)
		{
			fMove = m_SlideTimer.GetFraction(fTime);
			if(fMove > m_fSlideStop)
			{
				m_SlideTimer.SetFraction(m_fSlideStop);
				fMove = m_fSlideStop;
			}
		}
		else
			fMove = m_fSlideStop;
	}
	else
		fMove = m_SlideTimer.GetFraction(fTime);

	float fDone = fMove;
	if(m_bOn)
		fMove = 1.0f - fMove;

	m_fSlideX = (m_nPosFlags & (HUDPOS_LEFT | HUDPOS_RIGHT)) ? m_nWidth * fMove : 0.0f;
	m_fSlideY = (m_nPosFlags & (HUDPOS_TOP | HUDPOS_BOTTOM)) ? m_nHeight * fMove : 0.0f;
	if(m_nPosFlags & (HUDPOS_LEFT | HUDPOS_TOP))
	{
		m_fSlideX *= -1.0f;
		m_fSlideY *= -1.0f;
	}

	if(fDone == 1.0f)
	{
		m_nSlide = 0;
		m_fSlideY = 0.0f;
		m_fSlideX = 0.0f;
		Command("slide_done", 0);
	}
}


void HudItem::Draw(float fTime)
{
}


void HudItem::ClipRect(DRect *pRect)
{
}


void HudItem::Unknown543(int p1, int p2)
{
}


HudSurface *HudItem::DrawSurface(int x, int y, DBYTE nFlags, int nSurface)
{
	HudSurface *pSurface = &m_pSurfaces[nSurface];
	if(nFlags & HUDDRAW_CENTER)
		x -= pSurface->m_nWidth / 2;
	if(nFlags & HUDDRAW_MIDDLE)
		y -= pSurface->m_nHeight / 2;

	DRect rect;
	rect.left = (int)m_fSlideX + x;
	rect.top = (int)m_fSlideY + y;
	rect.right = rect.left + pSurface->m_nWidth;
	rect.bottom = rect.top + pSurface->m_nHeight;
	ClipRect(&rect);
	g_pClientDE->ScaleSurfaceToSurfaceTransparent(m_hScreen, pSurface->m_hSurface, &rect, 0, m_hTransparent);
	return pSurface;
}


// pRect is the part of the surface.
HudSurface *HudItem::DrawSurface(int x, int y, DBYTE nFlags, int nSurface, DRect *pRect)
{
	HudSurface *pSurface = &m_pSurfaces[nSurface];
	if(nFlags & HUDDRAW_CENTER)
		x -= pSurface->m_nWidth / 2;
	if(nFlags & HUDDRAW_MIDDLE)
		y -= pSurface->m_nHeight / 2;
	x += (int)m_fSlideX;
	y += (int)m_fSlideY;

	DRect rect;
	rect.left = pRect->left + x;
	rect.top = pRect->top + y;
	rect.right = pRect->right + x;
	rect.bottom = pRect->bottom + y;
	ClipRect(&rect);
	g_pClientDE->ScaleSurfaceToSurfaceTransparent(m_hScreen, pSurface->m_hSurface, &rect, pRect, m_hTransparent);
	return pSurface;
}


void HudItem::DrawNumber(int nFont, int x, int y, int n, DBYTE nFlags)
{
	int nAlign = 0;
	if(nFlags & HUDDRAW_CENTER)
		nAlign = ALIGN_CENTER;
	g_HudFonts.m_Fonts[nFont].PrintAligned(m_hScreen, x + (int)m_fSlideX, y + (int)m_fSlideY, nAlign, "%d", n);
}


void HudItem::DrawText(int nFont, int x, int y, char *pText, DBYTE nFlags)
{
	if(!pText)
		return;

	int nAlign = 0;
	if(nFlags & HUDDRAW_CENTER)
		nAlign = ALIGN_CENTER;
	g_HudFonts.m_Fonts[nFont].PrintAligned(m_hScreen, x + (int)m_fSlideX, y + (int)m_fSlideY, nAlign, "%s", pText);
}


// This uses the text as a format. The function has no variable arguments, so
// a % in the text reads from the stack.
void HudItem::DrawMax(int nFont, int x, int y, int nMax, char *pFormat)
{
	if(!pFormat)
		return;

#ifdef KISSSRC_MODERN
	strncpy(s_Text, pFormat, HUD_TEXT_SIZE-1);
#else
	va_list marker;
	va_start(marker, pFormat);
	_vsnprintf(s_Text, HUD_TEXT_SIZE-1, pFormat, marker);
	va_end(marker);
#endif
	g_HudFonts.m_Fonts[nFont].DrawMaxWidth(m_hScreen, x + (int)m_fSlideX, y + (int)m_fSlideY, s_Text, nMax);
}


// The characters are one below the other. y is the middle.
void HudItem::DrawVertical(int nFont, int x, int y, char *pText, DBYTE nFlags)
{
	if(!pText)
		return;

	int nAlign = 0;
	if(nFlags & HUDDRAW_CENTER)
		nAlign = ALIGN_CENTER;
	x += (int)m_fSlideX;
	y += (int)m_fSlideY;
	int nLength = strlen(pText);
	BitmapFont *pFont = &g_HudFonts.m_Fonts[nFont];
	y -= nLength * pFont->GetHeight() / 2;

	char text[2];
	text[0] = 0;
	text[1] = 0;
	while(*pText)
	{
		text[0] = *pText;
		pFont->PrintAligned(m_hScreen, x, y, nAlign, text);
		pText++;
		y += pFont->GetHeight();
	}
}


void HudItem::DrawFormat(int nFont, int x, int y, int nFlags, char *pFormat, ...)
{
	va_list marker;
	va_start(marker, pFormat);
	g_HudFonts.m_Fonts[nFont].PrintAlignedV(m_hScreen, x + (int)m_fSlideX, y + (int)m_fSlideY, nFlags, pFormat, marker);
	va_end(marker);
}


void HudItem::Enable(bool bEnable)
{
	m_bEnabled = bEnable;
}


void HudItem::GetPointSize(float fDist, float *pX, float *pY)
{
	DDWORD nWidth = m_pDisplay->m_nWidth;
	DDWORD nHeight = m_pDisplay->m_nHeight;
	float fFov = GetDefaultFOV();
	float fHalf = fFov * 0.5f;
	float fHeight = (float)nHeight;
	float fWidth = (float)nWidth;

	*pY = (float)tan(fHeight * fFov / fWidth * -0.5f) * fDist * 2.0f / fHeight;
	*pY = (*pY < 0.0f) ? -*pY : *pY;
	*pX = (float)tan(fHalf) * fDist * 2.0f / fWidth;
	*pX = (*pX < 0.0f) ? -*pX : *pX;
}


void HudItem::Unknown5(int p1)
{
}


bool HudItem::CanAutoHide()
{
	return m_bAutoHide ? 1 : 0;
}


void HudItem::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageByte(hWrite, m_bEnabled);
	g_pClientDE->WriteToMessageByte(hWrite, m_bOn);
	g_pClientDE->WriteToMessageDWord(hWrite, m_nSlide);
	g_pClientDE->WriteToMessageFloat(hWrite, GetSlideX());
	g_pClientDE->WriteToMessageFloat(hWrite, GetSlideY());
	g_pClientDE->WriteToMessageFloat(hWrite, GetSlideStop());
	g_pClientDE->WriteToMessageByte(hWrite, m_Unknown74);
	g_pClientDE->WriteToMessageByte(hWrite, m_bAutoHide);
	m_SlideTimer.Save(hWrite);
	m_HideTimer.Save(hWrite);
}


void HudItem::Load(HMESSAGEREAD hRead)
{
	m_bEnabled = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_bOn = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_nSlide = g_pClientDE->ReadFromMessageDWord(hRead);
	m_fSlideX = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSlideY = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSlideStop = g_pClientDE->ReadFromMessageFloat(hRead);
	m_Unknown74 = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_bAutoHide = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_SlideTimer.Load(hRead);
	m_HideTimer.Load(hRead);
}
