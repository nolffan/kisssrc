// histogram.cpp -- the number of pixels of each color of an image.
//
// KISS d3d.ren 0x10011790: 1 function, 518 bytes. The names are ours.


// Includes...

#include "r_types.h"
#include <string.h>
#include "d3d_state.h"
#include "rgbimage.h"


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	CColorHistogram::Create   [KISS 0x10011790]
// ----------------------------------------------------------------------- //

void CColorHistogram::Create(void *pBits, DWORD nPixels, DWORD width, DWORD height, DWORD pitch,
	WORD rBits, WORD gBits, WORD bBits, WORD rShift, WORD gShift, WORD bShift, WORD nPixelBytes)
{
	DWORD x, y, n;
	int i;
	BYTE r, g, b;

	m_Image.Init(pBits, nPixels, width, height, pitch, rBits, gBits, bBits, rShift, gShift, bShift, nPixelBytes);

	m_nColors = 1;
	for(i=0; i < rBits + gBits + bBits; i++)
		m_nColors += m_nColors;

	n = m_nColors;
	m_pCounts = new WORD[n];
	memset(m_pCounts, 0, n * sizeof(WORD));

	for(y=0; y < height; y++)
	{
		for(x=0; x < width; x++)
		{
			m_Image.GetRGB(x, y, r, g, b);
			m_pCounts[(r << rShift) | (g << gShift) | (b << bShift)]++;
		}
	}
}
