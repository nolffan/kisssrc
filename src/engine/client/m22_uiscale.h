// ----------------------------------------------------------------------- //
//
// MODULE  : m22_uiscale.h
//
// PURPOSE : The modern build's HUD and menus scaled to the screen
//           (docs/MODERN.md, M-22). Shared by the games of this
//           engine (from shogosrc): a game's client shell includes it.
//
//           The game draws its 2D interface in screen pixels at the size
//           of its art, for 640x480. On a large screen the HUD and the
//           menus are thus small (a third of the height at 1440 lines).
//
//           Here the game draws each part on a smaller "virtual screen"
//           (a space) that the engine scales up onto the real screen.
//           While the game is in a space:
//
//           - GetSurfaceDims of the screen surface gives the size of the
//             space;
//           - each draw onto the screen surface has its destination
//             scaled by the factor of the space: DrawSurfaceToSurface,
//             DrawSurfaceToSurfaceTransparent and DrawSurfaceSolidColor
//             become the Scale form of the same draw; the Scale, Warp and
//             Transform forms and FillRect get a scaled destination.
//
//           The game's own layout code does not change: a HUD item that
//           the game puts against the bottom-right corner of the screen
//           goes into that corner, at a larger size. The text of the game
//           is surfaces made from bitmap fonts, so it scales too.
//
//           The wrappers go into the ClientDE table one time (M22_Install)
//           and the engine's own functions go back at the end
//           (M22_Uninstall). Outside a space, for a destination that is
//           not the screen, and when the factor of the space is 1, a call
//           goes to the engine with no change. At 640x480 the factor is
//           always 1: the draws are those of retail.
//
//           The spaces:
//             M22_SPACE_HUD   "HUDScale"; 0 (the default) is automatic:
//                             the screen's height / 480, so the HUD is
//                             the same part of the height as at 480
//                             lines. 1 is the retail size. Any other
//                             value is the factor (1.5, 2, ...). The
//                             factor is never less than 1, and the space
//                             is never smaller than 640x480.
//             M22_SPACE_PAGE  a page of 640x480 in the middle of the
//                             screen, as large as the screen permits, for
//                             the menus and the pictures that fill the
//                             screen. KISS gives all of their positions
//                             for 640x480 and stretches them to the
//                             screen: on a wide screen they were too wide.
//
//           SetCameraRect gets the rectangle of the space too: a menu and
//           the HUD show models in a part of the screen.
//
//           The scale is smooth, not a whole number (as avp2src's M-15
//           and M-16, which this follows): at 1080 lines it is 2.25. The
//           space's size is a whole number of pixels and the two factors
//           are calculated from it, so the edges of the space are the
//           edges of the screen. The renderer does the scaled blit
//           (RenderStruct::BlitToScreen, which the engine already gives a
//           source and a destination rectangle of different sizes; d3d.ren
//           and soft.ren stretch them with DirectDraw). The solid-colour
//           draws use the engine's warp, a nearest-pixel scale. No
//           renderer change.
//
//           Not scaled: DrawSurfaceMasked and DrawStringToSurface onto the
//           screen (no Scale form; the games of this engine do not use
//           them for the HUD or the menus) and the engine's console.
//
//           One file of the game defines M22_UISCALE_IMPLEMENTATION before
//           it includes this file, and so holds the code. The game
//           includes its client_de.h first.
//
//           Modern build only (KISSSRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __M22_UISCALE_H__
#define __M22_UISCALE_H__

#include <stdio.h>
#include <stdlib.h>

// The console variables (saved with the settings).
#define M22_VAR_HUDSCALE		"HUDScale"

enum
{
	M22_SPACE_SCREEN	= 0,	// screen pixels (retail)
	M22_SPACE_HUD		= 1,
	M22_SPACE_PAGE		= 2,
	M22_NUM_SPACES		= 3
};

void	M22_Install(ClientDE* pClientDE);	// after the engine starts the client shell
void	M22_Uninstall();					// before the client shell stops
void	M22_Refresh();						// the spaces from the screen and the variables
int		M22_Enter(int nSpace);				// returns the space that it replaces
void	M22_Leave(int nPrevious);

// The factor and the size of a space (after M22_Refresh).
float	M22_Scale(int nSpace);
void	M22_GetSpaceDims(int nSpace, DDWORD* pWidth, DDWORD* pHeight);

// Draws a surface with its corner at a position that is not a whole number:
// the cursor moves by pixels of the screen, not of the space.
DRESULT	M22_DrawAt(HSURFACE hDest, HSURFACE hSrc, float fX, float fY, HDECOLOR hColor);

// The value of a scale variable: 0 automatic, else 1 or more.
float	M22_GetSetting(const char* pName);

// A scope: the space is active until the end of the block.
class CM22Space
{
public:
	CM22Space(int nSpace)	{ m_nPrevious = M22_Enter(nSpace); }
	~CM22Space()			{ M22_Leave(m_nPrevious); }

private:
	int		m_nPrevious;
};

#ifdef M22_UISCALE_IMPLEMENTATION

struct M22SpaceDims
{
	float	fSX, fSY;		// space -> screen
	float	fOX, fOY;		// the corner of the space on the screen
	float	fScale;			// the factor that was asked for
	DDWORD	nW, nH;			// the size of the space
	DBOOL	bScaled;
};

static M22SpaceDims	s_aM22Space[M22_NUM_SPACES];
static int			s_nM22Current = M22_SPACE_SCREEN;
static HSURFACE		s_hM22Screen = DNULL;
static ClientDE*	s_pM22Client = DNULL;

// The engine's own functions.
static void		(*s_pfnM22GetSurfaceDims)(HSURFACE, DDWORD*, DDWORD*);
static DRESULT	(*s_pfnM22DrawSurfaceSolidColor)(HSURFACE, HSURFACE, DRect*, int, int, HDECOLOR, HDECOLOR);
static DRESULT	(*s_pfnM22DrawSurfaceToSurface)(HSURFACE, HSURFACE, DRect*, int, int);
static DRESULT	(*s_pfnM22DrawSurfaceToSurfaceTransparent)(HSURFACE, HSURFACE, DRect*, int, int, HDECOLOR);
static DRESULT	(*s_pfnM22ScaleSurfaceToSurface)(HSURFACE, HSURFACE, DRect*, DRect*);
static DRESULT	(*s_pfnM22ScaleSurfaceToSurfaceTransparent)(HSURFACE, HSURFACE, DRect*, DRect*, HDECOLOR);
static DRESULT	(*s_pfnM22ScaleSurfaceToSurfaceSolidColor)(HSURFACE, HSURFACE, DRect*, DRect*, HDECOLOR, HDECOLOR);
static DRESULT	(*s_pfnM22WarpSurfaceToSurface)(HSURFACE, HSURFACE, DWarpPt*, int);
static DRESULT	(*s_pfnM22WarpSurfaceToSurfaceTransparent)(HSURFACE, HSURFACE, DWarpPt*, int, HDECOLOR);
static DRESULT	(*s_pfnM22WarpSurfaceToSurfaceSolidColor)(HSURFACE, HSURFACE, DWarpPt*, int, HDECOLOR, HDECOLOR);
static DRESULT	(*s_pfnM22TransformSurfaceToSurface)(HSURFACE, HSURFACE, DFloatPt*, int, int, float, float, float);
static DRESULT	(*s_pfnM22TransformSurfaceToSurfaceTransparent)(HSURFACE, HSURFACE, DFloatPt*, int, int, float, float, float, HDECOLOR);
static DRESULT	(*s_pfnM22FillRect)(HSURFACE, DRect*, HDECOLOR);
static void		(*s_pfnM22SetCameraRect)(HLOCALOBJ, DBOOL, int, int, int, int);

// The space that a draw onto hDest is scaled by, or none.
static const M22SpaceDims* M22_BlitSpace(HSURFACE hDest)
{
	if (!hDest || hDest != s_hM22Screen || s_nM22Current == M22_SPACE_SCREEN)
		return DNULL;

	const M22SpaceDims* pSpace = &s_aM22Space[s_nM22Current];
	return pSpace->bScaled ? pSpace : DNULL;
}

static int M22_Round(float f)
{
	return (f >= 0.0f) ? (int)(f + 0.5f) : -(int)(0.5f - f);
}

static void M22_MapRect(const M22SpaceDims* p, const DRect* pIn, DRect* pOut)
{
	pOut->left		= M22_Round(p->fOX + (float)pIn->left * p->fSX);
	pOut->top		= M22_Round(p->fOY + (float)pIn->top * p->fSY);
	pOut->right		= M22_Round(p->fOX + (float)pIn->right * p->fSX);
	pOut->bottom	= M22_Round(p->fOY + (float)pIn->bottom * p->fSY);
}

// The source rectangle of a Draw, clipped to the source as the engine
// clips it, and the scaled destination rectangle. FALSE: nothing to draw.
static DBOOL M22_DrawRects(const M22SpaceDims* p, HSURFACE hSrc, DRect* pSrcRect,
	int x, int y, DRect* pSrc, DRect* pDest)
{
	DDWORD nW = 0, nH = 0;
	s_pfnM22GetSurfaceDims(hSrc, &nW, &nH);

	if (pSrcRect)
	{
		*pSrc = *pSrcRect;
	}
	else
	{
		pSrc->left = pSrc->top = 0;
		pSrc->right = (int)nW;
		pSrc->bottom = (int)nH;
	}

	if (pSrc->left < 0)				{ x -= pSrc->left; pSrc->left = 0; }
	if (pSrc->top < 0)				{ y -= pSrc->top; pSrc->top = 0; }
	if (pSrc->right > (int)nW)		pSrc->right = (int)nW;
	if (pSrc->bottom > (int)nH)		pSrc->bottom = (int)nH;

	if (pSrc->right <= pSrc->left || pSrc->bottom <= pSrc->top)
		return DFALSE;

	DRect rcSpace;
	rcSpace.left = x;
	rcSpace.top = y;
	rcSpace.right = x + (pSrc->right - pSrc->left);
	rcSpace.bottom = y + (pSrc->bottom - pSrc->top);
	M22_MapRect(p, &rcSpace, pDest);

	return (pDest->right > pDest->left && pDest->bottom > pDest->top);
}

// ---------------------------------------------------------------------- //
// The wrappers

static void M22W_GetSurfaceDims(HSURFACE hSurf, DDWORD* pWidth, DDWORD* pHeight)
{
	const M22SpaceDims* p = M22_BlitSpace(hSurf);
	if (p)
	{
		if (pWidth)		*pWidth = p->nW;
		if (pHeight)	*pHeight = p->nH;
		return;
	}

	s_pfnM22GetSurfaceDims(hSurf, pWidth, pHeight);
}

static DRESULT M22W_DrawSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, DRect* pSrcRect, int x, int y)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !hSrc)
		return s_pfnM22DrawSurfaceToSurface(hDest, hSrc, pSrcRect, x, y);

	DRect rcSrc, rcDest;
	if (!M22_DrawRects(p, hSrc, pSrcRect, x, y, &rcSrc, &rcDest))
		return DE_OK;
	return s_pfnM22ScaleSurfaceToSurface(hDest, hSrc, &rcDest, &rcSrc);
}

static DRESULT M22W_DrawSurfaceToSurfaceTransparent(HSURFACE hDest, HSURFACE hSrc, DRect* pSrcRect,
	int x, int y, HDECOLOR hColor)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !hSrc)
		return s_pfnM22DrawSurfaceToSurfaceTransparent(hDest, hSrc, pSrcRect, x, y, hColor);

	DRect rcSrc, rcDest;
	if (!M22_DrawRects(p, hSrc, pSrcRect, x, y, &rcSrc, &rcDest))
		return DE_OK;
	return s_pfnM22ScaleSurfaceToSurfaceTransparent(hDest, hSrc, &rcDest, &rcSrc, hColor);
}

static DRESULT M22W_DrawSurfaceSolidColor(HSURFACE hDest, HSURFACE hSrc, DRect* pSrcRect,
	int x, int y, HDECOLOR hTransColor, HDECOLOR hFillColor)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !hSrc)
		return s_pfnM22DrawSurfaceSolidColor(hDest, hSrc, pSrcRect, x, y, hTransColor, hFillColor);

	DRect rcSrc, rcDest;
	if (!M22_DrawRects(p, hSrc, pSrcRect, x, y, &rcSrc, &rcDest))
		return DE_OK;
	return s_pfnM22ScaleSurfaceToSurfaceSolidColor(hDest, hSrc, &rcDest, &rcSrc, hTransColor, hFillColor);
}

static DRESULT M22W_ScaleSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, DRect* pDestRect, DRect* pSrcRect)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !pDestRect)
		return s_pfnM22ScaleSurfaceToSurface(hDest, hSrc, pDestRect, pSrcRect);

	DRect rcDest;
	M22_MapRect(p, pDestRect, &rcDest);
	return s_pfnM22ScaleSurfaceToSurface(hDest, hSrc, &rcDest, pSrcRect);
}

static DRESULT M22W_ScaleSurfaceToSurfaceTransparent(HSURFACE hDest, HSURFACE hSrc, DRect* pDestRect,
	DRect* pSrcRect, HDECOLOR hColor)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !pDestRect)
		return s_pfnM22ScaleSurfaceToSurfaceTransparent(hDest, hSrc, pDestRect, pSrcRect, hColor);

	DRect rcDest;
	M22_MapRect(p, pDestRect, &rcDest);
	return s_pfnM22ScaleSurfaceToSurfaceTransparent(hDest, hSrc, &rcDest, pSrcRect, hColor);
}

static DRESULT M22W_ScaleSurfaceToSurfaceSolidColor(HSURFACE hDest, HSURFACE hSrc, DRect* pDestRect,
	DRect* pSrcRect, HDECOLOR hTransColor, HDECOLOR hFillColor)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !pDestRect)
		return s_pfnM22ScaleSurfaceToSurfaceSolidColor(hDest, hSrc, pDestRect, pSrcRect, hTransColor, hFillColor);

	DRect rcDest;
	M22_MapRect(p, pDestRect, &rcDest);
	return s_pfnM22ScaleSurfaceToSurfaceSolidColor(hDest, hSrc, &rcDest, pSrcRect, hTransColor, hFillColor);
}

// The engine takes 3 to 10 points.
static DBOOL M22_MapWarp(const M22SpaceDims* p, DWarpPt* pIn, int nCoords, DWarpPt* pOut)
{
	if (!pIn || nCoords < 1 || nCoords > 10)
		return DFALSE;

	for (int i = 0; i < nCoords; i++)
	{
		pOut[i] = pIn[i];
		pOut[i].dest_x = p->fOX + pIn[i].dest_x * p->fSX;
		pOut[i].dest_y = p->fOY + pIn[i].dest_y * p->fSY;
	}

	return DTRUE;
}

static DRESULT M22W_WarpSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, DWarpPt* pCoords, int nCoords)
{
	DWarpPt aPts[10];
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !M22_MapWarp(p, pCoords, nCoords, aPts))
		return s_pfnM22WarpSurfaceToSurface(hDest, hSrc, pCoords, nCoords);
	return s_pfnM22WarpSurfaceToSurface(hDest, hSrc, aPts, nCoords);
}

static DRESULT M22W_WarpSurfaceToSurfaceTransparent(HSURFACE hDest, HSURFACE hSrc, DWarpPt* pCoords,
	int nCoords, HDECOLOR hColor)
{
	DWarpPt aPts[10];
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !M22_MapWarp(p, pCoords, nCoords, aPts))
		return s_pfnM22WarpSurfaceToSurfaceTransparent(hDest, hSrc, pCoords, nCoords, hColor);
	return s_pfnM22WarpSurfaceToSurfaceTransparent(hDest, hSrc, aPts, nCoords, hColor);
}

static DRESULT M22W_WarpSurfaceToSurfaceSolidColor(HSURFACE hDest, HSURFACE hSrc, DWarpPt* pCoords,
	int nCoords, HDECOLOR hTransColor, HDECOLOR hFillColor)
{
	DWarpPt aPts[10];
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !M22_MapWarp(p, pCoords, nCoords, aPts))
		return s_pfnM22WarpSurfaceToSurfaceSolidColor(hDest, hSrc, pCoords, nCoords, hTransColor, hFillColor);
	return s_pfnM22WarpSurfaceToSurfaceSolidColor(hDest, hSrc, aPts, nCoords, hTransColor, hFillColor);
}

// The engine puts the corners of the source about the origin (in the
// coordinates of the destination; with no origin, the centre of the
// source at (x, y)), and scales and turns them about it. In a space the
// origin goes onto the screen and the scales get the factor of the space;
// the destination point keeps its offset from the origin.
static void M22_MapTransform(const M22SpaceDims* p, HSURFACE hSrc, DFloatPt* pOrigin,
	int* pX, int* pY, float* pScaleX, float* pScaleY, DFloatPt* pOut)
{
	if (pOrigin)
	{
		*pOut = *pOrigin;
	}
	else
	{
		DDWORD nW = 0, nH = 0;
		s_pfnM22GetSurfaceDims(hSrc, &nW, &nH);
		pOut->x = (float)nW * 0.5f + (float)*pX;
		pOut->y = (float)nH * 0.5f + (float)*pY;
	}

	float fOffX = (float)*pX - pOut->x;
	float fOffY = (float)*pY - pOut->y;

	*pX = M22_Round(p->fOX + pOut->x * p->fSX + fOffX);
	*pY = M22_Round(p->fOY + pOut->y * p->fSY + fOffY);
	pOut->x = (float)*pX - fOffX;
	pOut->y = (float)*pY - fOffY;

	*pScaleX *= p->fSX;
	*pScaleY *= p->fSY;
}

static DRESULT M22W_TransformSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, DFloatPt* pOrigin,
	int x, int y, float fAngle, float fScaleX, float fScaleY)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !hSrc)
		return s_pfnM22TransformSurfaceToSurface(hDest, hSrc, pOrigin, x, y, fAngle, fScaleX, fScaleY);

	DFloatPt origin;
	M22_MapTransform(p, hSrc, pOrigin, &x, &y, &fScaleX, &fScaleY, &origin);
	return s_pfnM22TransformSurfaceToSurface(hDest, hSrc, &origin, x, y, fAngle, fScaleX, fScaleY);
}

static DRESULT M22W_TransformSurfaceToSurfaceTransparent(HSURFACE hDest, HSURFACE hSrc, DFloatPt* pOrigin,
	int x, int y, float fAngle, float fScaleX, float fScaleY, HDECOLOR hColor)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !hSrc)
		return s_pfnM22TransformSurfaceToSurfaceTransparent(hDest, hSrc, pOrigin, x, y, fAngle, fScaleX, fScaleY, hColor);

	DFloatPt origin;
	M22_MapTransform(p, hSrc, pOrigin, &x, &y, &fScaleX, &fScaleY, &origin);
	return s_pfnM22TransformSurfaceToSurfaceTransparent(hDest, hSrc, &origin, x, y, fAngle, fScaleX, fScaleY, hColor);
}

static DRESULT M22W_FillRect(HSURFACE hDest, DRect* pRect, HDECOLOR hColor)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !pRect)
		return s_pfnM22FillRect(hDest, pRect, hColor);

	DRect rc;
	M22_MapRect(p, pRect, &rc);
	return s_pfnM22FillRect(hDest, &rc, hColor);
}

static void M22W_SetCameraRect(HLOCALOBJ hObj, DBOOL bFullscreen, int left, int top, int right, int bottom)
{
	const M22SpaceDims* p = M22_BlitSpace(s_hM22Screen);
	if (!p)
	{
		s_pfnM22SetCameraRect(hObj, bFullscreen, left, top, right, bottom);
		return;
	}

	DRect rcSpace, rc;
	rcSpace.left = bFullscreen ? 0 : left;
	rcSpace.top = bFullscreen ? 0 : top;
	rcSpace.right = bFullscreen ? (int)p->nW : right;
	rcSpace.bottom = bFullscreen ? (int)p->nH : bottom;
	M22_MapRect(p, &rcSpace, &rc);
	s_pfnM22SetCameraRect(hObj, DFALSE, rc.left, rc.top, rc.right, rc.bottom);
}

DRESULT M22_DrawAt(HSURFACE hDest, HSURFACE hSrc, float fX, float fY, HDECOLOR hColor)
{
	const M22SpaceDims* p = M22_BlitSpace(hDest);
	if (!p || !hSrc)
		return s_pM22Client->DrawSurfaceToSurfaceTransparent(hDest, hSrc, DNULL, (int)fX, (int)fY, hColor);

	DDWORD nW = 0, nH = 0;
	s_pfnM22GetSurfaceDims(hSrc, &nW, &nH);
	DRect rcSrc, rcDest;
	rcSrc.left = rcSrc.top = 0;
	rcSrc.right = (int)nW;
	rcSrc.bottom = (int)nH;
	rcDest.left = M22_Round(p->fOX + fX * p->fSX);
	rcDest.top = M22_Round(p->fOY + fY * p->fSY);
	rcDest.right = rcDest.left + M22_Round((float)nW * p->fSX);
	rcDest.bottom = rcDest.top + M22_Round((float)nH * p->fSY);
	return s_pfnM22ScaleSurfaceToSurfaceTransparent(hDest, hSrc, &rcDest, &rcSrc, hColor);
}

// ---------------------------------------------------------------------- //

// A space of factor fScale on a screen of nW x nH.
static void M22_SetSpace(M22SpaceDims* pSpace, float fScale, DDWORD nW, DDWORD nH)
{
	pSpace->fScale = fScale;
	pSpace->fOX = pSpace->fOY = 0.0f;
	if (fScale <= 1.0f || nW == 0 || nH == 0)
	{
		pSpace->fSX = pSpace->fSY = 1.0f;
		pSpace->fScale = 1.0f;
		pSpace->nW = nW;
		pSpace->nH = nH;
		pSpace->bScaled = DFALSE;
		return;
	}

	pSpace->nW = (DDWORD)((float)nW / fScale + 0.5f);
	pSpace->nH = (DDWORD)((float)nH / fScale + 0.5f);
	if (pSpace->nW < 640) pSpace->nW = (nW < 640) ? nW : 640;
	if (pSpace->nH < 480) pSpace->nH = (nH < 480) ? nH : 480;

	// The edges of the space are the edges of the screen.
	pSpace->fSX = (float)nW / (float)pSpace->nW;
	pSpace->fSY = (float)nH / (float)pSpace->nH;
	pSpace->bScaled = (pSpace->nW != nW || pSpace->nH != nH);
}

// The page: 640x480, in the middle of the screen.
static void M22_SetPage(M22SpaceDims* pSpace, DDWORD nW, DDWORD nH)
{
	float fScale = (float)nH / 480.0f;
	if ((float)nW / 640.0f < fScale)
		fScale = (float)nW / 640.0f;
	if (nW == 0 || nH == 0)
		fScale = 1.0f;

	int nPageW = M22_Round(640.0f * fScale);
	int nPageH = M22_Round(480.0f * fScale);
	pSpace->fScale = pSpace->fSX = pSpace->fSY = fScale;
	pSpace->fOX = (float)(((int)nW - nPageW) / 2);
	pSpace->fOY = (float)(((int)nH - nPageH) / 2);
	pSpace->nW = 640;
	pSpace->nH = 480;
	pSpace->bScaled = (nW != 640 || nH != 480);
}

// The factor for a setting: 0 automatic (height / 480), else the value;
// never less than 1, never more than width / 640 or height / 480.
static float M22_ScaleFor(float fSetting, DDWORD nW, DDWORD nH)
{
	float fMax = (float)nH / 480.0f;
	float fWide = (float)nW / 640.0f;
	if (fWide < fMax) fMax = fWide;

	float fScale = (fSetting <= 0.0f) ? fMax : fSetting;
	if (fScale > fMax) fScale = fMax;
	return (fScale < 1.0f) ? 1.0f : fScale;
}

float M22_GetSetting(const char* pName)
{
	if (!s_pM22Client)
		return 0.0f;

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar((char*)pName);
	float fValue = hVar ? g_pCommonLT->GetVarValueFloat(hVar) : 0.0f;
	if (fValue < 0.0f) fValue = 0.0f;
	return fValue;
}

void M22_Refresh()
{
	if (!s_pM22Client || !s_pfnM22GetSurfaceDims)
		return;

	// The screen surface is the renderer's: none until it starts.
	s_hM22Screen = s_pM22Client->GetScreenSurface();
	if (!s_hM22Screen)
		return;

	DDWORD nW = 640, nH = 480;
	s_pfnM22GetSurfaceDims(s_hM22Screen, &nW, &nH);

	M22_SetSpace(&s_aM22Space[M22_SPACE_SCREEN], 1.0f, nW, nH);
	M22_SetSpace(&s_aM22Space[M22_SPACE_HUD],
		M22_ScaleFor(M22_GetSetting(M22_VAR_HUDSCALE), nW, nH), nW, nH);
	M22_SetPage(&s_aM22Space[M22_SPACE_PAGE], nW, nH);
}

void M22_Install(ClientDE* pClientDE)
{
	if (!pClientDE || s_pM22Client)
		return;

	s_pM22Client = pClientDE;
	s_nM22Current = M22_SPACE_SCREEN;

	s_pfnM22GetSurfaceDims						= pClientDE->GetSurfaceDims;
	s_pfnM22DrawSurfaceSolidColor				= pClientDE->DrawSurfaceSolidColor;
	s_pfnM22DrawSurfaceToSurface				= pClientDE->DrawSurfaceToSurface;
	s_pfnM22DrawSurfaceToSurfaceTransparent		= pClientDE->DrawSurfaceToSurfaceTransparent;
	s_pfnM22ScaleSurfaceToSurface				= pClientDE->ScaleSurfaceToSurface;
	s_pfnM22ScaleSurfaceToSurfaceTransparent	= pClientDE->ScaleSurfaceToSurfaceTransparent;
	s_pfnM22ScaleSurfaceToSurfaceSolidColor		= pClientDE->ScaleSurfaceToSurfaceSolidColor;
	s_pfnM22WarpSurfaceToSurface				= pClientDE->WarpSurfaceToSurface;
	s_pfnM22WarpSurfaceToSurfaceTransparent		= pClientDE->WarpSurfaceToSurfaceTransparent;
	s_pfnM22WarpSurfaceToSurfaceSolidColor		= pClientDE->WarpSurfaceToSurfaceSolidColor;
	s_pfnM22TransformSurfaceToSurface			= pClientDE->TransformSurfaceToSurface;
	s_pfnM22TransformSurfaceToSurfaceTransparent	= pClientDE->TransformSurfaceToSurfaceTransparent;
	s_pfnM22FillRect							= pClientDE->FillRect;
	s_pfnM22SetCameraRect						= pClientDE->SetCameraRect;

	pClientDE->GetSurfaceDims						= M22W_GetSurfaceDims;
	pClientDE->DrawSurfaceSolidColor				= M22W_DrawSurfaceSolidColor;
	pClientDE->DrawSurfaceToSurface					= M22W_DrawSurfaceToSurface;
	pClientDE->DrawSurfaceToSurfaceTransparent		= M22W_DrawSurfaceToSurfaceTransparent;
	pClientDE->ScaleSurfaceToSurface				= M22W_ScaleSurfaceToSurface;
	pClientDE->ScaleSurfaceToSurfaceTransparent		= M22W_ScaleSurfaceToSurfaceTransparent;
	pClientDE->ScaleSurfaceToSurfaceSolidColor		= M22W_ScaleSurfaceToSurfaceSolidColor;
	pClientDE->WarpSurfaceToSurface					= M22W_WarpSurfaceToSurface;
	pClientDE->WarpSurfaceToSurfaceTransparent		= M22W_WarpSurfaceToSurfaceTransparent;
	pClientDE->WarpSurfaceToSurfaceSolidColor		= M22W_WarpSurfaceToSurfaceSolidColor;
	pClientDE->TransformSurfaceToSurface			= M22W_TransformSurfaceToSurface;
	pClientDE->TransformSurfaceToSurfaceTransparent	= M22W_TransformSurfaceToSurfaceTransparent;
	pClientDE->FillRect								= M22W_FillRect;
	pClientDE->SetCameraRect						= M22W_SetCameraRect;

	M22_Refresh();
}

void M22_Uninstall()
{
	ClientDE* pClientDE = s_pM22Client;
	if (!pClientDE)
		return;

	pClientDE->GetSurfaceDims						= s_pfnM22GetSurfaceDims;
	pClientDE->DrawSurfaceSolidColor				= s_pfnM22DrawSurfaceSolidColor;
	pClientDE->DrawSurfaceToSurface					= s_pfnM22DrawSurfaceToSurface;
	pClientDE->DrawSurfaceToSurfaceTransparent		= s_pfnM22DrawSurfaceToSurfaceTransparent;
	pClientDE->ScaleSurfaceToSurface				= s_pfnM22ScaleSurfaceToSurface;
	pClientDE->ScaleSurfaceToSurfaceTransparent		= s_pfnM22ScaleSurfaceToSurfaceTransparent;
	pClientDE->ScaleSurfaceToSurfaceSolidColor		= s_pfnM22ScaleSurfaceToSurfaceSolidColor;
	pClientDE->WarpSurfaceToSurface					= s_pfnM22WarpSurfaceToSurface;
	pClientDE->WarpSurfaceToSurfaceTransparent		= s_pfnM22WarpSurfaceToSurfaceTransparent;
	pClientDE->WarpSurfaceToSurfaceSolidColor		= s_pfnM22WarpSurfaceToSurfaceSolidColor;
	pClientDE->TransformSurfaceToSurface			= s_pfnM22TransformSurfaceToSurface;
	pClientDE->TransformSurfaceToSurfaceTransparent	= s_pfnM22TransformSurfaceToSurfaceTransparent;
	pClientDE->FillRect								= s_pfnM22FillRect;
	pClientDE->SetCameraRect						= s_pfnM22SetCameraRect;

	s_pM22Client = DNULL;
	s_hM22Screen = DNULL;
	s_nM22Current = M22_SPACE_SCREEN;
}

// Each entry into a space reads the screen and the variables again: a
// new screen mode or setting applies in the same frame.
int M22_Enter(int nSpace)
{
	int nPrevious = s_nM22Current;
	if (nSpace < 0 || nSpace >= M22_NUM_SPACES)
		nSpace = M22_SPACE_SCREEN;

	if (nSpace != M22_SPACE_SCREEN)
		M22_Refresh();

	s_nM22Current = nSpace;
	return nPrevious;
}

void M22_Leave(int nPrevious)
{
	s_nM22Current = nPrevious;
}

float M22_Scale(int nSpace)
{
	if (nSpace < 0 || nSpace >= M22_NUM_SPACES)
		return 1.0f;
	return s_aM22Space[nSpace].bScaled ? s_aM22Space[nSpace].fSY : 1.0f;
}

void M22_GetSpaceDims(int nSpace, DDWORD* pWidth, DDWORD* pHeight)
{
	if (nSpace < 0 || nSpace >= M22_NUM_SPACES)
		nSpace = M22_SPACE_SCREEN;

	if (pWidth)		*pWidth = s_aM22Space[nSpace].nW;
	if (pHeight)	*pHeight = s_aM22Space[nSpace].nH;
}

#endif // M22_UISCALE_IMPLEMENTATION

#endif // __M22_UISCALE_H__
