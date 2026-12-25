// ViewSize.h -- the part of the screen that shows the world, and its field of view.
//
// cshell.dll 0x200d3250 to 0x200d3780. The names are ours.

#ifndef __VIEWSIZE_H__
#define __VIEWSIZE_H__

#include "ClientGlobals.h"

void	StartLetterbox();								// 0x200d3250: a view of 16 to 9 with black bars
void	StopLetterbox();								// 0x200d3290
void	SetViewFOV(float fFov, HLOCALOBJ *phCamera);	// 0x200d32d0: in radians. An angle of 90 degrees has no effect
float	GetDefaultFOV();								// 0x200d33b0
void	UpdateViewRect(HLOCALOBJ *phCamera);			// 0x200d33c0
void	DrawBlackBars();								// 0x200d3540

#endif  // __VIEWSIZE_H__
