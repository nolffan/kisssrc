//------------------------------------------------------------------
//
//	FILE	  : spritecontrolimpl.h
//
//	PURPOSE	  : The SpriteControl of a sprite object. It is in the
//              object (SpriteInstance::m_SpriteControl_vfptr and
//              m_SpriteControl_pSprite).
//
//	NOTE	  : Names ours, after the string "spritecontrolimpl.cpp"
//              of LithTech 1.0.
//
//------------------------------------------------------------------

#ifndef __SPRITECONTROLIMPL_H__
#define __SPRITECONTROLIMPL_H__

	#include "spritecontrol_de.h"
	#include "de_objects.h"

	// Vtable: KISS client 0x1d38004.
	class SpriteControlImpl : public SpriteControl
	{
	public:

							~SpriteControlImpl() {}

		virtual DRESULT		GetNumAnims(DDWORD &nAnims);					// 0x1d15ac0
		virtual DRESULT		GetNumFrames(DDWORD iAnim, DDWORD &nFrames);	// 0x1d15ae0
		virtual DRESULT		GetCurPos(DDWORD &iAnim, DDWORD &iFrame);		// 0x1d15b50
		virtual DRESULT		SetCurPos(DDWORD iAnim, DDWORD iFrame);			// 0x1d15ba0
		virtual DRESULT		GetFlags(DDWORD &flags);						// 0x1d15c70
		virtual DRESULT		SetFlags(DDWORD flags);							// 0x1d15c90

	public:

		SpriteInstance		*m_pSprite;		// +0x04
	};

#endif  // __SPRITECONTROLIMPL_H__
