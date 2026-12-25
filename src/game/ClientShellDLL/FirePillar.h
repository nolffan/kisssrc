// FirePillar.h -- a tube of polygons with a texture of fire.
//
// cshell.dll 0x20074f90 to 0x20075950. The names are ours.

#ifndef __FIREPILLAR_H__
#define __FIREPILLAR_H__

#include "Effect.h"
#include "StrCopy.h"

#define NUM_PILLAR_SIDES	32

// The size is 0x120.
class FirePillar : public Effect
{
	public:

						FirePillar();								// 0x20074f90
		virtual			~FirePillar();								// 0x20075080
		virtual void	Update(float fTime);						// 0x20075120
		virtual bool	IsDone();									// 0x20075130

		void			Create();									// 0x20074fd0
		void			Remove();									// 0x200750d0
		void			SetSprite(char *pName);						// 0x20075140
		void			SetTextureWidth(float fWidth);				// 0x20075180
		void			SetAlpha(float fTop, float fBottom);		// 0x200751d0
		void			SetHeight(float fHeight);					// 0x20075260
		void			SetRadii(float fTop, float fBottom);		// 0x200752b0
		void			SetPosRotation(DVector *pPos, DRotation *pRot);	// 0x20075390
		void			SetPos(DVector *pPos);						// 0x200753d0
		void			Draw(DVector *pViewPos);					// 0x200753f0

		FixedString<0x100>	m_Sprite;			// +0x004
		float			m_fTextureWidth;			// +0x104: 0.01 to 1000
		float			m_fTopAlpha;				// +0x108
		float			m_fBottomAlpha;				// +0x10c
		float			m_fTopRadius;				// +0x110: 1 to 2000
		float			m_fBottomRadius;			// +0x114
		float			m_fHeight;					// +0x118: 1 to 1000
		ObjectRef		m_Lines;					// +0x11c
};

#endif  // __FIREPILLAR_H__
