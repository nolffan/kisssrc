// FormatString.h -- text with a format in a buffer of 256 characters. (The names are ours.)

#ifndef __FORMATSTRING_H__
#define __FORMATSTRING_H__

#include <stdio.h>
#include <stdarg.h>

#define FORMATSTRING_LEN	256

// Retail has one copy, 0x1002df30. The buffer must have FORMATSTRING_LEN characters.
inline char* FormatString(char *pDest, char *pFormat, ...)
{
	va_list marker;
	va_start(marker, pFormat);
	_vsnprintf(pDest, FORMATSTRING_LEN, pFormat, marker);
	va_end(marker);
	pDest[FORMATSTRING_LEN-1] = 0;
	return pDest;
}

#ifdef CLIENTSHELL
// cshell.dll has a second function, 0x2009b790, which gives no result.
inline void FormatText(char *pDest, char *pFormat, ...)
{
	va_list marker;
	va_start(marker, pFormat);
	_vsnprintf(pDest, FORMATSTRING_LEN, pFormat, marker);
	va_end(marker);
	pDest[FORMATSTRING_LEN-1] = 0;
}
#endif

#endif  // __FORMATSTRING_H__
