// StrCopy.h -- inline copies of strings. (The names are ours.)

#ifndef __STRCOPY_H__
#define __STRCOPY_H__

#include <string.h>

// Copies a string of at most nLen characters. The destination must have
// room for nLen+1 characters.
inline void CopyString(char *pDest, char *pSrc, int nLen)
{
	if(pSrc && pSrc[0])
	{
		strncpy(pDest, pSrc, nLen);
		pDest[nLen] = 0;
	}
	else
		pDest[0] = 0;
}

// A string with a fixed size. The destination of CopyString.
template<int SIZE>
class FixedString
{
	public:

					FixedString()				{m_Text[0] = 0;}

		void		Set(char *pText)			{CopyString(m_Text, pText, SIZE-1);}
					operator char*()			{return m_Text;}
		bool		IsEmpty()					{return m_Text[0] == 0;}

		void		ToLower()
		{
			for(int i=0; i < SIZE; i++)
			{
				if(m_Text[i] > '@' && m_Text[i] < '[')
					m_Text[i] += 'a' - 'A';
			}
		}

		char		m_Text[SIZE];
};

#define PATHNAME_LEN	0x7f

// Copies a name of at most PATHNAME_LEN-1 characters.
inline void CopyName(char *pDest, char *pSrc)
{
	strncpy(pDest, pSrc, PATHNAME_LEN-1);
	pDest[PATHNAME_LEN-1] = 0;
}

// Copies a path of at most PATHNAME_LEN-1 characters. Each '\', and each
// pair of them, becomes one '/'. pSrc is not NULL.
inline void CopyPathName(char *pDest, char *pSrc)
{
	unsigned int i, j;
	for(i=0, j=0; i < PATHNAME_LEN-1 && pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}

	if(i < PATHNAME_LEN-1)
		pDest[j] = 0;
	else
		pDest[PATHNAME_LEN-1] = 0;
}

// The same with room for one more character: the field has PATHNAME_LEN+1.
inline void CopyFullPath(char *pDest, char *pSrc)
{
	unsigned int i, j;
	for(i=0, j=0; i < PATHNAME_LEN && pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}

	if(i < PATHNAME_LEN)
		pDest[j] = 0;
	else
		pDest[PATHNAME_LEN] = 0;
}

// The same as CopyPathName, but pSrc can be NULL.
inline void CopyPath(char *pDest, char *pSrc)
{
	if(!pSrc)
	{
		pDest[0] = 0;
		return;
	}

	unsigned int i, j;
	for(i=0, j=0; i < PATHNAME_LEN-1 && pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}

	if(i < PATHNAME_LEN-1)
		pDest[j] = 0;
	else
		pDest[PATHNAME_LEN-1] = 0;
}

// Copies a string of at most nLen characters. NULL gives an empty string.
inline void CopyText(char *pDest, char *pSrc, int nLen)
{
	if(!pSrc)
		pDest[0] = 0;
	else
	{
		strncpy(pDest, pSrc, nLen);
		pDest[nLen] = 0;
	}
}

#define SPRITENAME_LEN	0x40

// The same as CopyPathName, for the name of a sprite.
inline void CopySpriteName(char *pDest, char *pSrc)
{
	unsigned int i, j;
	for(i=0, j=0; i < SPRITENAME_LEN-1 && pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}

	if(i < SPRITENAME_LEN-1)
		pDest[j] = 0;
	else
		pDest[SPRITENAME_LEN-1] = 0;
}

#define REQUESTNAME_LEN	100

// The same as CopyPathName, for the names of a StartGameRequest.
inline void CopyRequestName(char *pDest, char *pSrc)
{
	unsigned int i, j;

	for(i=0, j=0; i < REQUESTNAME_LEN-1 && pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}
	if(i < REQUESTNAME_LEN-1)
		pDest[j] = 0;
	else
		pDest[REQUESTNAME_LEN-1] = 0;
}

#endif  // __STRCOPY_H__
