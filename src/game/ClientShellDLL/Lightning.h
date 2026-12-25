// Lightning.h -- a line of lightning between two points. Partial.
//
// The class (cshell.dll 0x200041f0 to 0x20005f00) belongs to another part: only
// what the effects use is here. The names are ours.

#ifndef __LIGHTNING_H__
#define __LIGHTNING_H__

#include "ClientGlobals.h"
#include "StrCopy.h"

// The size is 0x1e4.
class Lightning
{
	public:

						Lightning();						// 0x200041f0
						~Lightning();						// 0x200043b0

		void			Create(DVector *pStart, DVector *pEnd);	// 0x20004580: a new shape
		void			Remove();							// 0x20004b30
		void			Update(float fTime, DVector *pStart, DVector *pEnd);	// 0x200051b0
		void			ShowFlareAtEnd(bool bShow, char *pSprite, DDWORD dwFlags);	// 0x200055f0
		void			ShowFlareAtStart(bool bShow, char *pSprite, DDWORD dwFlags);	// 0x20005870

		void			SetSprite(char *pSprite, int nWidth, int nHeight)
		{
			if(!pSprite)
				return;
			CopyPathName(m_Sprite, pSprite);
			m_nWidth = nWidth;
			m_nHeight = nHeight;
			m_fMinUV = 1.0f / nWidth;
			m_fMaxUV = 1.0f - 1.0f / nWidth;
		}

		char			m_Sprite[0x80];			// +0x00
		int				m_nWidth;				// +0x80
		int				m_nHeight;				// +0x84
		float			m_fMinUV;				// +0x88
		float			m_fMaxUV;				// +0x8c
		float			m_Unknown90;
		float			m_Unknown94;
		float			m_fMinDelay;			// +0x98: until the next shape
		float			m_fMaxDelay;			// +0x9c
		int				m_Unknowna0;
		float			m_Unknowna4;
		DBYTE			m_Unknowna8[0x13c];
};

#endif  // __LIGHTNING_H__
