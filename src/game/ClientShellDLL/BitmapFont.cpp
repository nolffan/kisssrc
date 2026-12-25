// BitmapFont.cpp -- a font that is a picture with the characters in one row.
//
// cshell.dll 0x200b2410 to 0x200b36e0 and 0x200dae70 to 0x200dafb0. The names
// are ours. The scaled functions have a screen of 640 by 480 for x and y.

#include <stdio.h>
#include <stdlib.h>
#include "BitmapFont.h"
#include "DisplayMgr.h"

#define SCALE_X(display)	((float)(display)->m_nWidth * (1.0f/640.0f))
#define SCALE_Y(display)	((float)(display)->m_nHeight * (1.0f/480.0f))

static char	g_VPrintText[0x400];		// 0x201c4d30
static char	g_AlignedText[0x400];		// 0x201c5130
static char	g_PrintText[0x400];			// 0x201c5530


BitmapFont::BitmapFont()
{
	m_hSurface = 0;
	m_hTransparent = 0;
	m_pClientDE = 0;
	m_pDisplay = 0;
	m_nExtraSpace = 0;
}


BitmapFont::~BitmapFont()
{
	Term();
}


void BitmapFont::Term()
{
	if(m_hSurface)
		m_pClientDE->DeleteSurface(m_hSurface);
	if(m_hTransparent)
		m_pClientDE->DeleteColor(m_hTransparent);
	m_hSurface = 0;
	m_hTransparent = 0;
}


int BitmapFont::Read(char *pFilename)
{
	DStream *pStream;

	if(m_pClientDE->OpenFile(pFilename, &pStream) != DE_OK)
		return 0;
	if(pStream->Read(&m_Data, sizeof(m_Data)) != DE_OK)
		return 0;
	pStream->Release();
	return 1;
}


bool BitmapFont::Init(ClientDE *pClientDE, DisplayMgr *pDisplay, char *pName, bool bOptimize)
{
	char name[0x100];
	char dir[0x100];
	char path[0x104];

	if(!pClientDE || !pDisplay)
		return false;

	m_pDisplay = pDisplay;
	m_pClientDE = pClientDE;
	_splitpath(pName, 0, dir, name, 0);
	sprintf(path, "%s%s.pcf", dir, name);
	if(!Read(path))
		return false;

	sprintf(path, "%s%s", dir, m_Data.m_Picture);
	m_hSurface = g_pClientDE->CreateSurfaceFromBitmap(path);
	if(!m_hSurface)
		return false;

	m_pClientDE->GetSurfaceDims(m_hSurface, &m_nWidth, &m_nHeight);
	m_hTransparent = m_pClientDE->CreateColor(m_Data.m_fRed, m_Data.m_fGreen, m_Data.m_fBlue, DTRUE);
	if(bOptimize == true)
		m_pClientDE->OptimizeSurface(m_hSurface, m_hTransparent);
	return true;
}


bool BitmapFont::DrawChar(HSURFACE hDest, int x, int y, char c)
{
	DRect rect;

	rect.left = m_Data.m_Places[c];
	rect.right = m_Data.m_Widths[c] + rect.left;
	rect.top = 0;
	rect.bottom = m_nHeight;
	m_pClientDE->DrawSurfaceToSurface(hDest, m_hSurface, &rect, x, y);
	return true;
}


bool BitmapFont::Draw(HSURFACE hDest, int x, int y, char *pText)
{
	DRect rect;

	if(!pText)
		return false;
	if(!pText[0])
		return false;
	if(!hDest)
		return false;

	int nLen = strlen(pText);
	rect.top = 0;
	rect.bottom = m_nHeight;
	for(int i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c == ' ')
			x += m_Data.m_nSpaceWidth;
		else
		{
			int nWidth = m_Data.m_Widths[c];
			rect.left = m_Data.m_Places[c];
			rect.right = rect.left + nWidth;
			m_pClientDE->DrawSurfaceToSurfaceTransparent(hDest, m_hSurface, &rect, x, y, m_hTransparent);
			x += m_nExtraSpace + nWidth + 1;
		}
	}
	return true;
}


bool BitmapFont::DrawMaxWidth(HSURFACE hDest, int x, int y, char *pText, DDWORD nMax)
{
	DRect rect;
	DDWORD nUsed = 0;

	if(!pText)
		return false;
	if(!pText[0])
		return false;
	if(!hDest)
		return false;

	rect.top = 0;
	int nLen = strlen(pText);
	rect.bottom = m_nHeight;
	for(int i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c == ' ')
		{
			x += m_Data.m_nSpaceWidth;
			nUsed += m_Data.m_nSpaceWidth;
			if(nUsed > nMax)
				break;
		}
		else
		{
			int nWidth = m_Data.m_Widths[c];
			rect.left = m_Data.m_Places[c];
			rect.right = rect.left + nWidth;
			nUsed += nWidth + 1;
			if(nUsed > nMax)
				break;
			m_pClientDE->DrawSurfaceToSurfaceTransparent(hDest, m_hSurface, &rect, x, y, m_hTransparent);
			x += m_nExtraSpace + nWidth + 1;
		}
	}
	return true;
}


bool BitmapFont::DrawScaled(HSURFACE hDest, int x, int y, char *pText)
{
	DRect dest, src;

	if(!pText)
		return false;
	if(!pText[0])
		return false;
	if(!hDest)
		return false;

	int nLen = strlen(pText);
	src.top = 0;
	src.bottom = m_nHeight;
	float fScaleX = SCALE_X(m_pDisplay);
	float fScaleY = SCALE_Y(m_pDisplay);
	float fX = (float)(DDWORD)x * fScaleX;
	float fY = (float)(DDWORD)y * fScaleY;
	dest.top = (int)fY;
	dest.bottom = (int)((float)m_nHeight * fScaleY + fY);
	for(int i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c != ' ')
		{
			int nWidth = m_Data.m_Widths[c];
			src.left = m_Data.m_Places[c];
			src.right = src.left + nWidth;
			dest.left = (int)fX;
			dest.right = (int)((float)floor(fX) + (float)nWidth * fScaleX);
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hSurface, &dest, &src, m_hTransparent);
			fX += (float)(m_nExtraSpace + nWidth + 1) * fScaleX;
		}
		else
		{
			fX += (float)m_Data.m_nSpaceWidth * fScaleX;
		}
	}
	return true;
}


bool BitmapFont::DrawScaled(HSURFACE hDest, int x, int y, float fSizeX, float fSizeY, char *pText)
{
	DRect dest, src;

	if(!pText)
		return false;
	if(!pText[0])
		return false;
	if(!hDest)
		return false;

	int nLen = strlen(pText);
	src.top = 0;
	src.bottom = m_nHeight;
	float fScaleX = SCALE_X(m_pDisplay);
	float fScaleY = SCALE_Y(m_pDisplay);
	float fX = (float)(DDWORD)x * fScaleX;
	float fY = (float)(DDWORD)y * fScaleY;
	fSizeX *= fScaleX;
	dest.top = (int)fY;
	dest.bottom = (int)((float)m_nHeight * (fScaleY * fSizeY) + fY);
	for(int i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c != ' ')
		{
			int nWidth = m_Data.m_Widths[c];
			src.left = m_Data.m_Places[c];
			src.right = src.left + nWidth;
			dest.left = (int)fX;
			dest.right = (int)((float)floor(fX) + (float)nWidth * fScaleX);
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hSurface, &dest, &src, m_hTransparent);
			fX += (float)(m_nExtraSpace + nWidth + 1) * fSizeX;
		}
		else
		{
			fX += (float)m_Data.m_nSpaceWidth * fSizeX;
		}
	}
	return true;
}


bool BitmapFont::DrawWrapped(HSURFACE hDest, int x, int y, int nWidth, char *pText)
{
	DRect dest, src;

	if(!pText)
		return false;
	if(!pText[0])
		return false;
	if(!hDest)
		return false;

	int nLen = strlen(pText);
	if(pText[nLen-1] == '\n')
	{
		DrawScaled(hDest, x, y, pText);
		return true;
	}

	int i, nTextWidth, nTextHeight;
	int nSpaces = 0;
	GetTextSize(pText, &nTextWidth, &nTextHeight);
	for(i=0; i < nLen; i++)
	{
		if(pText[i] == ' ')
			nSpaces++;
	}
	int nSpaceWidth = m_Data.m_nSpaceWidth;
	nTextWidth -= nSpaces * nSpaceWidth;
	if(nSpaces > 0)
		nSpaceWidth = (nWidth - nTextWidth) / nSpaces;

	src.top = 0;
	src.bottom = m_nHeight;
	float fScaleX = SCALE_X(m_pDisplay);
	float fScaleY = SCALE_Y(m_pDisplay);
	float fX = (float)(DDWORD)x * fScaleX;
	float fY = (float)(DDWORD)y * fScaleY;
	dest.top = (int)fY;
	dest.bottom = (int)((float)m_nHeight * fScaleY + fY);
	for(i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c != ' ')
		{
			int nCharWidth = m_Data.m_Widths[c];
			src.left = m_Data.m_Places[c];
			src.right = src.left + nCharWidth;
			dest.left = (int)fX;
			dest.right = (int)((float)floor(fX) + (float)nCharWidth * fScaleX);
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hSurface, &dest, &src, m_hTransparent);
			fX += (float)(nCharWidth + 1) * fScaleX;
		}
		else
		{
			fX += (float)nSpaceWidth * fScaleX;
		}
	}
	return true;
}


bool BitmapFont::DrawScaled2(HSURFACE hDest, int x, int y, char *pText, DDWORD nMax)
{
	DRect dest, src;

	if(!pText)
		return false;
	if(!pText[0])
		return false;
	if(!hDest)
		return false;

	int nLen = strlen(pText);
	DDWORD nUsed = 0;
	src.top = 0;
	src.bottom = m_nHeight;
	float fScaleX = SCALE_X(m_pDisplay);
	float fScaleY = SCALE_Y(m_pDisplay);
	float fX = (float)(DDWORD)x * fScaleX;
	float fY = (float)(DDWORD)y * fScaleY;
	nMax = (DDWORD)((float)nMax * fScaleX);
	dest.top = (int)fY;
	dest.bottom = (int)((float)m_nHeight * fScaleY + fY);
	for(int i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c != ' ')
		{
			int nWidth = m_Data.m_Widths[c];
			src.left = m_Data.m_Places[c];
			src.right = src.left + nWidth;
			dest.left = (int)fX;
			dest.right = (int)((float)floor(fX) + (float)nWidth * fScaleX);
			nUsed += (int)((float)(nWidth + 1) * fScaleX);
			if(nUsed > nMax)
				break;
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hSurface, &dest, &src, m_hTransparent);
			fX += (float)(m_nExtraSpace + nWidth + 1) * fScaleX;
		}
		else
		{
			float fSpace = (float)m_Data.m_nSpaceWidth * fScaleX;
			fX += fSpace;
			nUsed += (int)fSpace;
			if(nUsed > nMax)
				break;
		}
	}
	return true;
}


void BitmapFont::GetTextSize(char *pText, int *pWidth, int *pHeight)
{
	*pWidth = 0;
	*pHeight = 0;
	if(!pText || !pText[0])
		return;

	int nLen = strlen(pText);
	for(int i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c == ' ')
			*pWidth += m_Data.m_nSpaceWidth;
		else
			*pWidth += m_nExtraSpace + m_Data.m_Widths[c] + 1;
	}
	*pHeight = m_Data.m_nHeight;
}


// The size on the screen of a text of DrawScaled.
void BitmapFont::GetScaledTextSize(char *pText, int *pWidth, int *pHeight)
{
	*pWidth = 0;
	*pHeight = 0;
	if(!pText || !pText[0])
		return;

	float fScaleX = SCALE_X(m_pDisplay);
	float fScaleY = SCALE_Y(m_pDisplay);
	int nLen = strlen(pText);
	for(int i=0; i < nLen; i++)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c == ' ')
			*pWidth += m_Data.m_nSpaceWidth;
		else
			*pWidth += m_nExtraSpace + m_Data.m_Widths[c] + 1;
	}
	*pHeight = (int)((float)m_Data.m_nHeight * fScaleY);
	*pWidth = (int)((float)(DDWORD)*pWidth * fScaleX);
}


bool BitmapFont::DrawRight(HSURFACE hDest, int x, int y, char *pText)
{
	DRect dest, src;

	if(!pText)
		return false;
	if(!pText[0])
		return false;
	if(!hDest)
		return false;

	int nLen = strlen(pText);
	src.top = 0;
	src.bottom = m_nHeight;
	float fScaleX = SCALE_X(m_pDisplay);
	float fScaleY = SCALE_Y(m_pDisplay);
	float fY = (float)(DDWORD)y * fScaleY;
	dest.top = (int)fY;
	dest.bottom = (int)((float)m_nHeight * fScaleY + fY);
	int nLast = m_nExtraSpace + m_Data.m_Widths[pText[nLen-1]] + 1;
	float fX = (float)(DDWORD)x * fScaleX - (float)nLast * fScaleX;
	for(int i=nLen-1; i >= 0; i--)
	{
		DBYTE c = pText[i];
		if(c == '\n')
			continue;
		if(c != ' ')
		{
			int nWidth = m_Data.m_Widths[c];
			src.left = m_Data.m_Places[c];
			src.right = src.left + nWidth;
			dest.left = (int)(fX - (float)nWidth * fScaleX);
			dest.right = (int)fX;
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hSurface, &dest, &src, m_hTransparent);
			fX -= (float)(m_nExtraSpace + nWidth + 1) * fScaleX;
		}
		else
			fX -= (float)m_Data.m_nSpaceWidth * fScaleX;
	}
	return true;
}


void BitmapFont::Print(HSURFACE hDest, int x, int y, char *pFormat, ...)
{
	va_list marker;
	va_start(marker, pFormat);
	_vsnprintf(g_PrintText, 0x3ff, pFormat, marker);
	va_end(marker);
	Draw(hDest, x, y, g_PrintText);
}


void BitmapFont::PrintAligned(HSURFACE hDest, int x, int y, int nFlags, char *pFormat, ...)
{
	va_list marker;
	va_start(marker, pFormat);
	_vsnprintf(g_AlignedText, 0x3ff, pFormat, marker);
	va_end(marker);
	if(nFlags & ALIGN_SCALED)
		DrawAlignedScaled(hDest, x, y, g_AlignedText, nFlags);
	else
		DrawAligned(hDest, x, y, g_AlignedText, nFlags);
}


void BitmapFont::PrintAlignedV(HSURFACE hDest, int x, int y, int nFlags, char *pFormat, va_list marker)
{
	_vsnprintf(g_VPrintText, 0x3ff, pFormat, marker);
	if(nFlags & ALIGN_SCALED)
		DrawAlignedScaled(hDest, x, y, g_VPrintText, nFlags);
	else
		DrawAligned(hDest, x, y, g_VPrintText, nFlags);
}


void BitmapFont::DrawAligned(HSURFACE hDest, int x, int y, char *pText, int nFlags)
{
	DDWORD nWidth, nHeight;

	GetTextSize(pText, (int*)&nWidth, (int*)&nHeight);
	if(nFlags & ALIGN_CENTER)
		x -= nWidth / 2;
	else if(nFlags & ALIGN_RIGHT)
		x -= nWidth;
	if(nFlags & ALIGN_MIDDLE)
		y -= nHeight / 2;
	Draw(hDest, x, y, pText);
}


void BitmapFont::DrawAlignedScaled(HSURFACE hDest, int x, int y, char *pText, int nFlags)
{
	DDWORD nWidth, nHeight;

	GetTextSize(pText, (int*)&nWidth, (int*)&nHeight);
	if(nFlags & ALIGN_CENTER)
		x -= nWidth / 2;
	else if(nFlags & ALIGN_RIGHT)
		x -= nWidth;
	if(nFlags & ALIGN_MIDDLE)
		y -= nHeight / 2;
	DrawScaled(hDest, x, y, pText);
}


short BitmapFont::GetWidth(char c)
{
	if(c == ' ')
		return FontFile::GetWidth(' ');
	return FontFile::GetWidth(c) + m_nExtraSpace;
}
