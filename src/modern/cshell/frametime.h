// frametime.h -- amounts that the game adds in each frame, for each frame
// rate (docs/MODERN.md, M-10).
//
// Most of the code of the client shell uses the time of the frame. Some code
// adds a fixed amount in each frame: at 240 frames in a second it is 8 times
// as fast as at 30. The reference is 30 frames in a second, the usual rate
// of a computer of the year 2000.
//
// Modern build only (KISSSRC_MODERN).

#ifndef __MODERN_FRAMETIME_H__
#define __MODERN_FRAMETIME_H__

#include <math.h>

#define MODERN_REFERENCE_FPS	30.0f

// The number of reference frames in a time.
inline float ModernFrames(float fTime)
{
	if(fTime < 0.0f)
		fTime = 0.0f;
	else if(fTime > 0.1f)
		fTime = 0.1f;
	return fTime * MODERN_REFERENCE_FPS;
}

// For a part that goes away in each reference frame, or the chance of an
// event in it: the same for a time.
inline float ModernChance(float fChance, float fTime)
{
	return 1.0f - (float)pow(1.0f - fChance, ModernFrames(fTime));
}

#endif  // __MODERN_FRAMETIME_H__
