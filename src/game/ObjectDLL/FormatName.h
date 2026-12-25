// FormatName.h -- makes the name of a script. (The name is ours.)

#ifndef __FORMATNAME_H__
#define __FORMATNAME_H__

#include <stdarg.h>
#include <stdio.h>

// Retail has one copy, 0x10029ba0. The buffer must have 64 characters.
inline char* FormatName(char *pBuf, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(pBuf, 64, pFormat, args);
	va_end(args);
	pBuf[63] = 0;
	return pBuf;
}

#endif  // __FORMATNAME_H__
