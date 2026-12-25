// FontFile.cpp -- the file with the places of the characters of a font.
//
// cshell.dll 0x200dae70 to 0x200dafb0. The names are ours.

#include <stdio.h>
#include "BitmapFont.h"


FontFile::FontFile()
{
	memset(&m_Data, 0, sizeof(m_Data));
}


FontFile::~FontFile()
{
}


int FontFile::Write(char *pFilename)
{
	FindSpaceWidth();

	FILE *pFile = fopen(pFilename, "wb");
	if(!pFile)
		return 0;
	fwrite(&m_Data, sizeof(m_Data), 1, pFile);
	fclose(pFile);
	return 1;
}


int FontFile::Read(char *pFilename)
{
	FILE *pFile = fopen(pFilename, "rb");
	if(!pFile)
		return 0;
	fread(&m_Data, sizeof(m_Data), 1, pFile);
	fclose(pFile);
	return 1;
}


// The width of a space is half of the width of the largest character.
void FontFile::FindSpaceWidth()
{
	int nMax = 0;

	for(int i=0; i < 0x100; i++)
	{
		if(m_Data.m_Widths[i] > nMax)
			nMax = m_Data.m_Widths[i];
	}
	m_Data.m_nMaxWidth = nMax;
	m_Data.m_nSpaceWidth = nMax / 2;
}


short FontFile::GetWidth(char c)
{
	if(c == ' ')
		return m_Data.m_nSpaceWidth;
	return m_Data.m_Widths[(DBYTE)c];
}
