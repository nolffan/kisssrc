// spritecontrol_de.h -- the interface that ClientDE::GetSpriteControl gives:
// the animation, the frame and the flags of a sprite.
//
// The names of the class, GetNumFrames and SetCurPos are from the strings of
// client.exe (0x1d45158, 0x1d45174). The other names are ours.

#ifndef __SPRITECONTROL_DE_H__
#define __SPRITECONTROL_DE_H__

	#include "basedefs_de.h"

	// The flags of a sprite.
	#define SC_PLAY		(1<<0)	// The animation plays.
	#define SC_LOOP		(1<<1)	// The animation starts again at its end.

	class SpriteControl
	{
	public:

		virtual DRESULT		GetNumAnims(DDWORD &nAnims) = 0;					// +0x00
		virtual DRESULT		GetNumFrames(DDWORD iAnim, DDWORD &nFrames) = 0;	// +0x04
		virtual DRESULT		GetCurPos(DDWORD &iAnim, DDWORD &iFrame) = 0;		// +0x08
		virtual DRESULT		SetCurPos(DDWORD iAnim, DDWORD iFrame) = 0;			// +0x0c
		virtual DRESULT		GetFlags(DDWORD &flags) = 0;						// +0x10
		virtual DRESULT		SetFlags(DDWORD flags) = 0;							// +0x14
	};

#endif  // __SPRITECONTROL_DE_H__
