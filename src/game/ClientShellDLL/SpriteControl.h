// SpriteControl.h -- the interface of the engine that ClientDE::GetSpriteControl gives.
//
// The slots are from the calls in cshell.dll. Slots 0 to 2 are not used there:
// their names and types are not sure.

#ifndef __SPRITECONTROL_H__
#define __SPRITECONTROL_H__

#include "GameEngine.h"

#define SPRITEFLAG_PLAY		(1<<0)
#define SPRITEFLAG_LOOP		(1<<1)

class SpriteControl
{
	public:

		virtual DRESULT		GetNumAnims(DDWORD &nAnims) = 0;					// +0x00
		virtual DRESULT		GetNumFrames(DDWORD nAnim, DDWORD &nFrames) = 0;	// +0x04
		virtual DRESULT		GetCurPos(DDWORD &nAnim, DDWORD &nFrame) = 0;		// +0x08
		virtual DRESULT		SetCurPos(DDWORD nAnim, DDWORD nFrame) = 0;			// +0x0c
		virtual DRESULT		GetFlags(DDWORD &dwFlags) = 0;						// +0x10
		virtual DRESULT		SetFlags(DDWORD dwFlags) = 0;						// +0x14
};

#endif  // __SPRITECONTROL_H__
