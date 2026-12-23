// pcxfile.cpp -- reads and writes PCX files with 256 colors.
//
// KISS d3d.ren 0x10015c10 .. 0x10015f2f: 5 functions. The names are ours.
//
// Functions (retail address, name):
//   0x10015c10  CPCXFile::CPCXFile
//   0x10015c30  CPCXFile::~CPCXFile
//   0x10015c70  CPCXFile::Load
//   0x10015d30  CPCXFile::EncodeLine
//   0x10015e20  CPCXFile::Save


// Includes...

#include "r_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d3d_state.h"
#include "rgbimage.h"


// Functions...

CPCXFile::CPCXFile()
{
	m_pFile = NULL;
	m_pData = NULL;
	m_FileSize = 0;
	m_pBits = NULL;
	m_Unknown18 = 0;
}


CPCXFile::~CPCXFile()
{
	if(m_pFile)
	{
		free(m_pFile);
		m_pFile = NULL;
		m_FileSize = 0;
	}

	if(m_pBits)
	{
		free(m_pBits);
		m_pBits = NULL;
		m_Unknown18 = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPCXFile::Load   [KISS 0x10015c70] (nothing calls it)
// ----------------------------------------------------------------------- //

bool CPCXFile::Load(char *pFilename)
{
	FILE *fp;

	fp = fopen(pFilename, "rb");
	if(!fp)
	{
		m_pFile = NULL;
		return(false);
	}

	fseek(fp, 0, SEEK_END);
	m_FileSize = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	m_pFile = (BYTE*)malloc(m_FileSize);
	if(!m_pFile)
	{
		m_FileSize = 0;
		return(false);
	}

	if((long)fread(m_pFile, 1, m_FileSize, fp) < m_FileSize)
	{
		fclose(fp);
		free(m_pFile);
		m_pFile = NULL;
		m_pData = NULL;
		m_FileSize = 0;
		return(false);
	}

	m_pHeader = (PCXHeader*)m_pFile;
	m_pData = m_pFile + sizeof(PCXHeader);
	fclose(fp);
	return(true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	EncodeRun   (inline; from the PCX specification)
//
//	PURPOSE:	Writes nRun times the byte val. Returns the bytes written.
// ----------------------------------------------------------------------- //

static inline int EncodeRun(BYTE val, BYTE nRun, BYTE **ppDest)
{
	if(nRun)
	{
		if(nRun == 1 && (val & 0xC0) != 0xC0)
		{
			**ppDest = val;
			(*ppDest)++;
			return(1);
		}
		else
		{
			**ppDest = nRun | 0xC0;
			(*ppDest)++;
			**ppDest = val;
			(*ppDest)++;
			return(2);
		}
	}

	return(0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPCXFile::EncodeLine   [KISS 0x10015d30]
// ----------------------------------------------------------------------- //

int CPCXFile::EncodeLine(BYTE *pLine, int len, BYTE **ppDest)
{
	BYTE cur, last, nRun;
	int total;
	DWORD i;

	total = 0;
	last = *pLine;
	nRun = 1;

	for(i=1; i < (DWORD)len; i++)
	{
		cur = *(++pLine);
		if(cur == last)
		{
			nRun++;
			if(nRun == 63)
			{
				total += EncodeRun(last, nRun, ppDest);
				nRun = 0;
			}
		}
		else
		{
			if(nRun)
				total += EncodeRun(last, nRun, ppDest);

			last = cur;
			nRun = 1;
		}
	}

	if(nRun)
		return(total + EncodeRun(last, nRun, ppDest));

	return(total);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPCXFile::Save   [KISS 0x10015e20]
// ----------------------------------------------------------------------- //

bool CPCXFile::Save(char *pFilename, BYTE *pBits, int width, int height, int pitch, BYTE *pPalette)
{
	PCXHeader *pHeader;
	BYTE *pDest;
	FILE *fp;
	int y;
	DWORD size, nWritten;

	pHeader = (PCXHeader*)malloc(width*height*2 + sizeof(PCXHeader));

	pHeader->m_Manufacturer = 10;
	pHeader->m_Version = 5;
	pHeader->m_Encoding = 1;
	pHeader->m_nBitsPerPixel = 8;
	pHeader->m_xMin = 0;
	pHeader->m_yMin = 0;
	pHeader->m_xMax = width - 1;
	pHeader->m_yMax = height - 1;
	pHeader->m_xDPI = width;
	pHeader->m_yDPI = height;
	pHeader->m_nPlanes = 1;
	pHeader->m_nBytesPerLine = width;
	pHeader->m_PaletteType = 2;

	pDest = (BYTE*)pHeader + sizeof(PCXHeader);
	for(y=0; y < height; y++)
	{
		EncodeLine(pBits, width, &pDest);
		pBits += pitch;
	}

	*pDest = 12;
	pDest++;
	memcpy(pDest, pPalette, 768);
	pDest += 768;

	fp = fopen(pFilename, "wb");
	if(!fp)
		return(false);

	size = pDest - (BYTE*)pHeader;
	nWritten = fwrite(pHeader, 1, size, fp);
	free(pHeader);
	fclose(fp);
	if(nWritten == size)
		return(true);

	return(false);
}
