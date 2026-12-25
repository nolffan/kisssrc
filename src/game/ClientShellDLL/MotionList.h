// MotionList.h -- the list of the particles that follow an object.
//
// cshell.dll 0x2006b0f0 to 0x2006b330. The names are ours.

#ifndef __MOTIONLIST_H__
#define __MOTIONLIST_H__

#include "EffectObject.h"

class ObjectMotion;

void	AddObjectMotion(ObjectMotion *pMotion);			// 0x2006b210
void	RemoveObjectMotion(ObjectMotion *pMotion);		// 0x2006b250
bool	RemoveObjectMotion(ObjectRef &object);			// 0x2006b2a0: true if a motion followed the object
void	ClearObjectMotions();							// 0x2006b310
void	TermObjectMotions();							// 0x2006b320

#endif  // __MOTIONLIST_H__
