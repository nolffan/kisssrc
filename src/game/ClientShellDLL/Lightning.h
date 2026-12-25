// Lightning.h -- a line of lightning between two points. Partial.
//
// The class (cshell.dll 0x200041f0 to 0x20005f00) belongs to another part: only
// what the effects use is here. The names are ours.

#ifndef __LIGHTNING_H__
#define __LIGHTNING_H__

#include "ClientGlobals.h"

// The size is 0x1e4.
class Lightning
{
	public:

						Lightning();						// 0x200041f0
						~Lightning();						// 0x200043b0

		bool			Create(DVector *pStart, DVector *pEnd);	// 0x20004580
		void			Remove();							// 0x20004b30
		void			Update(float fTime, DVector *pStart, DVector *pEnd);	// 0x200051b0
		void			ShowStartFlare(bool bShow, char *pSprite, float fSize);	// 0x200055f0
		void			ShowEndFlare(bool bShow, char *pSprite, float fSize);	// 0x20005870

		DBYTE			m_Unknown00[0x90];		// +0x00
		float			m_Unknown90;
		float			m_Unknown94;
		float			m_fMinDelay;			// +0x98: until the next shape
		float			m_fMaxDelay;			// +0x9c
		int				m_Unknowna0;
		float			m_Unknowna4;
		DBYTE			m_Unknowna8[0x13c];
};

#endif  // __LIGHTNING_H__
