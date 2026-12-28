// quantize.cpp -- finds the best 256 colors for an image (median cut).
//
// KISS d3d.ren 0x10015320 .. 0x10015c0f: 4 functions. The names are ours.
//
// Functions (retail address, name):
//   0x10015320  CColorQuantizer::Quantize
//   0x10015610  CColorQuantizer::ShrinkBox
//   0x10015710  CColorQuantizer::MakePalette
//   0x10015a80  CompareColors


// Includes...

#include "r_types.h"
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include "d3d_state.h"
#include "rgbimage.h"


// Globals...

static DWORD		g_iSortAxis;		// 0x101208ac
static CRGBImage	*g_pSortImage;		// 0x101208b0

int CompareColors(const void *p1, const void *p2);


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	CColorQuantizer::Quantize   [KISS 0x10015320]
//
//	PURPOSE:	Divides the colors of the image into boxes, and makes a
//				palette color of each box. Returns the number of boxes.
// ----------------------------------------------------------------------- //

// NEAR: 2 instructions. Retail sets box.m_nPixels from the register of
// nUsed, not from the register of i. Tried: all orders of the statements.
WORD CColorQuantizer::Quantize(CColorHistogram *pHistogram, BYTE *pPalette, DWORD nMaxColors)
{
	ColorBox box, box1, box2;
	DWORD nColors, nUsed, i, nBoxes, sum;
	int iBox, minLevel;
	BYTE rSize, gSize, bSize;
	WORD *pCounts;

	nColors = pHistogram->m_nColors;

	if(m_pColors)
	{
		delete m_pColors;
		m_pColors = NULL;
	}

	m_pColors = new WORD[nColors];
	memset(m_pColors, 0, nColors * sizeof(WORD));

	// The first box has all the colors.
	pCounts = pHistogram->m_pCounts;
	box.m_nPixels = nUsed = 0;
	for(i=0; i <= nColors-1; i++)
	{
		if(pCounts[i])
		{
			m_pColors[nUsed++] = (WORD)i;
			box.m_nPixels += pCounts[i];
		}
	}

	box.m_iFirst = 0;
	box.m_iLast = nUsed - 1;
	box.m_Level = 0;
	ShrinkBox(&box, pHistogram);
	m_Boxes[0] = box;
	nBoxes = 1;

	while(nBoxes < nMaxColors)
	{
		// The box with the smallest number of cuts.
		iBox = -1;
		minLevel = 255;
		for(i=0; i <= nBoxes-1; i++)
		{
			if(m_Boxes[i].m_iFirst != m_Boxes[i].m_iLast && m_Boxes[i].m_Level < minLevel)
			{
				minLevel = m_Boxes[i].m_Level;
				iBox = i;
			}
		}

		if(iBox == -1)
			break;

		box = m_Boxes[iBox];

		// The longest side.
		rSize = box.m_rMax - box.m_rMin;
		gSize = box.m_gMax - box.m_gMin;
		bSize = box.m_bMax - box.m_bMin;

		if(rSize >= gSize && rSize >= bSize)
			m_iAxis = 0;
		if(gSize >= rSize && gSize >= bSize)
			m_iAxis = 1;
		if(bSize >= rSize && bSize >= gSize)
			m_iAxis = 2;

		WORD *pFirst = m_pColors + box.m_iFirst;
		g_iSortAxis = m_iAxis;
		g_pSortImage = &pHistogram->m_Image;
		qsort(pFirst, box.m_iLast - box.m_iFirst + 1, sizeof(WORD), CompareColors);

		// Cut at half of the pixels.
		sum = 0;
		for(i=box.m_iFirst; i <= box.m_iLast-1; i++)
		{
			if(sum >= box.m_nPixels / 2)
				break;

			sum += pCounts[m_pColors[i]];
		}

		box1 = box;
		box1.m_iLast = i - 1;
		box1.m_nPixels = sum;
		box1.m_Level = box.m_Level + 1;
		ShrinkBox(&box1, pHistogram);
		m_Boxes[iBox] = box1;

		box2 = box;
		box2.m_iFirst = i;
		box2.m_nPixels = box.m_nPixels - sum;
		box2.m_Level = box.m_Level + 1;
		ShrinkBox(&box2, pHistogram);
		m_Boxes[nBoxes] = box2;
		nBoxes++;
	}

	MakePalette(pHistogram, pPalette, nBoxes);

	if(m_pColors)
	{
		delete m_pColors;
		m_pColors = NULL;
	}

	return((WORD)nBoxes);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CColorQuantizer::ShrinkBox   [KISS 0x10015610]
//
//	PURPOSE:	Makes the sides of the box as small as its colors permit.
// ----------------------------------------------------------------------- //

void CColorQuantizer::ShrinkBox(ColorBox *pBox, CColorHistogram *pHistogram)
{
	DWORD i, color;
	BYTE r, g, b;
	CRGBImage *pImage = &pHistogram->m_Image;

	pBox->m_bMin = pBox->m_gMin = pBox->m_rMin = 255;
	pBox->m_bMax = pBox->m_gMax = pBox->m_rMax = 0;

	for(i=pBox->m_iFirst; i <= pBox->m_iLast; i++)
	{
		color = m_pColors[i];

		r = pImage->RedOf(color);
		if(r > pBox->m_rMax)
			pBox->m_rMax = r;
		if(r < pBox->m_rMin)
			pBox->m_rMin = r;

		g = pImage->GreenOf(color);
		if(g > pBox->m_gMax)
			pBox->m_gMax = g;
		if(g < pBox->m_gMin)
			pBox->m_gMin = g;

		b = pImage->BlueOf(color);
		if(b > pBox->m_bMax)
			pBox->m_bMax = b;
		if(b < pBox->m_bMin)
			pBox->m_bMin = b;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CColorQuantizer::MakePalette   [KISS 0x10015710]
//
//	PURPOSE:	A palette color is the mean of the colors of its box. Then
//				each color gets the index of the nearest palette color.
// ----------------------------------------------------------------------- //

// NEAR: the same instructions, but the order of the loads of the three
// parts of a color is different.
void CColorQuantizer::MakePalette(CColorHistogram *pHistogram, BYTE *pPalette, DWORD nBoxes)
{
	ColorBox box;
	WORD *pCounts;
	CRGBImage *pImage = &pHistogram->m_Image;
	WORD iBox, i, iBest = 0;
	DWORD j;
	WORD color;
	float rSum, gSum, bSum, total, count, r, g, b, dr, dg, db, dist, minDist;
	BYTE red, green, blue;

	pCounts = pHistogram->m_pCounts;

	for(iBox=0; iBox <= nBoxes-1; iBox++)
	{
		rSum = gSum = bSum = 0.0f;
		box = m_Boxes[iBox];

		for(j=box.m_iFirst; j <= box.m_iLast; j++)
		{
			color = m_pColors[j];
			red = pImage->RedOf(color);
			count = (float)pCounts[color];
			rSum += (float)red * count;
			green = pImage->GreenOf(color);
			gSum += (float)green * count;
			blue = pImage->BlueOf(color);
			bSum += (float)blue * count;
		}

		total = (float)box.m_nPixels;
		pPalette[iBox*3] = (BYTE)(rSum / total);
		pPalette[iBox*3+1] = (BYTE)(gSum / total);
		pPalette[iBox*3+2] = (BYTE)(bSum / total);
	}

	for(iBox=0; iBox <= nBoxes-1; iBox++)
	{
		box = m_Boxes[iBox];

		for(j=box.m_iFirst; j <= box.m_iLast; j++)
		{
			color = m_pColors[j];
			red = pImage->RedOf(color);
			green = pImage->GreenOf(color);
			blue = pImage->BlueOf(color);
			r = (float)red;
			g = (float)green;
			b = (float)blue;

			minDist = FLT_MAX;
			for(i=0; i <= nBoxes-1; i++)
			{
				dr = (float)pPalette[i*3] - r;
				dg = (float)pPalette[i*3+1] - g;
				db = (float)pPalette[i*3+2] - b;
				dist = dr*dr + dg*dg + db*db;

				if(dist == 0.0f)
				{
					iBest = i;
					break;
				}

				if(dist < minDist)
				{
					minDist = dist;
					iBest = i;
				}
			}

			pCounts[color] = iBest;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CompareColors   [KISS 0x10015a80] (for qsort)
//
//	RETAIL BUG: for blue, the function compares color2 with itself. Thus
//				the colors are not in the order of their blue parts.
// ----------------------------------------------------------------------- //

int CompareColors(const void *p1, const void *p2)
{
	BYTE val1 = 0, val2 = 0;
	WORD color1 = *((WORD*)p1);
	WORD color2 = *((WORD*)p2);

	switch(g_iSortAxis)
	{
		case 2:
#ifdef KISSSRC_MODERN
			val1 = g_pSortImage->BlueOf(color1);
#else
			val1 = g_pSortImage->BlueOf(color2);
#endif
			val2 = g_pSortImage->BlueOf(color2);
			break;

		case 1:
			val1 = g_pSortImage->GreenOf(color1);
			val2 = g_pSortImage->GreenOf(color2);
			break;

		case 0:
			val1 = g_pSortImage->RedOf(color1);
			val2 = g_pSortImage->RedOf(color2);
			break;
	}

	return((int)val1 - (int)val2);
}
