// MapErrors.h -- the errors of the level, which the client writes on the screen.
//
// cshell.dll 0x200b82a0 to 0x200b86f0. The names are ours, but for the
// variable "ShowMapErrors".

#ifndef __MAPERRORS_H__
#define __MAPERRORS_H__

#include "ClientGlobals.h"

void	InitMapErrors();					// 0x200b83a0
void	AddMapError(char *pText);			// 0x200b84a0
void	UpdateMapErrors(float fTime);		// 0x200b8500
void	DrawMapErrors();					// 0x200b8590
void	TermMapErrors();					// 0x200b8680

#endif  // __MAPERRORS_H__
