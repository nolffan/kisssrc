// ScreenText.h -- the text that the screen shows for some seconds.
//
// cshell.dll 0x200d4b80 to 0x200d67f0. The names are ours.

#ifndef __SCREENTEXT_H__
#define __SCREENTEXT_H__

#include <stdio.h>
#include "ClientGlobals.h"
#include "Pool.h"

class BitmapFont;

#define NUM_TEXT_COLORS		6		// grey, white, blue, green, red, yellow
#define MAX_SCREEN_LINES	24		// also the most lines of one text
#define MAX_SCREEN_TEXT		0x100

// Where a text goes, and more: bits.
#define SCREENTEXT_CENTER	0x001	// also in the center of the screen
#define SCREENTEXT_NOLIST	0x010	// not in the list
#define SCREENTEXT_NOCONSOLE	0x020	// not in the console
#define SCREENTEXT_CAPTION	0x100	// also at the bottom, for the scenes

// One text. The size is 0x140.
class ScreenLine : public PoolItem
{
	public:

						ScreenLine()							// 0x200d4c90
		{
			Reset();
			m_pNext = 0;
			m_pPrev = 0;
			m_nFont = 0;
		}
						~ScreenLine()		{Term();}			// 0x200d4d00

		virtual void	Init()									// slot 0: 0x200d4d20
		{
			Reset();
			m_pNext = 0;
			m_pPrev = 0;
			m_nFont = 0;
		}
		virtual void	Term()									// slot 1: 0x200d4d80
		{
			m_pNext = 0;
			m_pPrev = 0;
		}

		void			Set(char *pText, float fStart, float fLength, D_WORD nFlags, int nFont)	// 0x200d5980
		{
			m_fAlpha = 1.0f;
			m_fFadeLength = 1.0f;
			m_bFadeOut = false;
			m_fFadeStart = -1.0f;
			m_bShown = true;
			_snprintf(m_Text, MAX_SCREEN_TEXT - 1, "%s", pText);
			m_fStart = fStart;
			m_fLength = fLength;
			m_fEnd = fStart + fLength;
			m_nFlags = nFlags;
			m_nFont = nFont;
		}

		void			Reset()
		{
			m_fStart = -1.0f;
			m_fLength = -1.0f;
			m_fEnd = -1.0f;
			m_nFlags = 0;
			ResetFade();
			m_Text[0] = 0;
		}

		void			ResetFade()
		{
			m_bFadeIn = false;
			m_bFadeOut = false;
			m_fFadeStart = -1.0f;
			m_fAlpha = 1.0f;
			m_fFadeLength = 1.0f;
			m_bShown = true;
		}

		void			StartFadeIn(float fLength)
		{
			m_fFadeLength = fLength;
			m_fFadeStart = g_pClientDE->GetTime();
			m_bFadeIn = true;
			m_fAlpha = 0.0f;
		}

		void			StartFadeOut(float fLength)
		{
			m_fFadeLength = fLength;
			m_bFadeOut = true;
			m_fFadeStart = g_pClientDE->GetTime();
			m_fAlpha = 1.0f;
		}

		float			m_fStart;				// +0x00c
		float			m_fLength;				// +0x010
		float			m_fEnd;					// +0x014
		D_WORD			m_nFlags;				// +0x018: SCREENTEXT_
		char			m_Text[MAX_SCREEN_TEXT];	// +0x01a
		int				m_nLines;				// +0x11c: on the screen
		bool			m_bFadeIn;				// +0x120
		bool			m_bFadeOut;				// +0x121
		float			m_fFadeStart;			// +0x124
		float			m_fFadeLength;			// +0x128
		float			m_fAlpha;				// +0x12c
		bool			m_bShown;				// +0x130: a text of the list that the screen did not show goes away
		int				m_nFont;				// +0x134: the color
		ScreenLine		*m_pNext;				// +0x138
		ScreenLine		*m_pPrev;				// +0x13c
};

// A pool, and the list of the items in use. The size is 0x14.
template<class T>
class PoolList : public Pool<T>
{
	public:

						PoolList()								// 0x200d4bc0
		{
			Create(MAX_SCREEN_LINES);
			m_pFirst = 0;
			m_pLast = 0;
		}
						~PoolList()								// 0x200d4d90
		{
			m_pFirst = 0;
			m_pLast = 0;
		}

		void			AddLast(T *pItem)
		{
			if(!m_pLast)
				m_pFirst = pItem;
			else
			{
				m_pLast->m_pNext = pItem;
				pItem->m_pPrev = m_pLast;
			}
			m_pLast = pItem;
		}

		bool			Remove(T *pItem)						// 0x200d52d0
		{
			if(pItem == m_pFirst && pItem == m_pLast)
			{
				m_pFirst = 0;
				m_pLast = 0;
			}
			else if(pItem != m_pFirst && pItem->m_pPrev)
			{
				if(pItem != m_pLast && pItem->m_pNext)
				{
					pItem->m_pPrev->m_pNext = pItem->m_pNext;
					pItem->m_pNext->m_pPrev = pItem->m_pPrev;
				}
				else
				{
					m_pLast = pItem->m_pPrev;
					m_pLast->m_pNext = 0;
				}
			}
			else
			{
				m_pFirst = pItem->m_pNext;
				m_pFirst->m_pPrev = 0;
			}
			Free(pItem);
			return true;
		}

		T				*m_pFirst;				// +0x0c
		T				*m_pLast;				// +0x10
};

// The size is 0x2cc.
class ScreenText
{
	public:

					ScreenText();										// 0x200d4de0
					~ScreenText();										// 0x200d4ef0
		void		Init(char *pFont, int x, int y, int nWidth, int nHeight, int nExtraSpace);	// 0x200d4f70
		void		Clear();											// 0x200d4fe0
		void		ClearCaption();										// 0x200d50b0
		void		Update();											// 0x200d50c0
		bool		Remove(ScreenLine *pLine)							// 0x200d52d0
		{
			return m_Lines.Remove(pLine);
		}
		void		LoadFonts(char *pName, int nExtraSpace);			// 0x200d5380
		void		FreeFonts();										// 0x200d5500
		void		SetArea(int x, int y, int nWidth, int nHeight);		// 0x200d5540
		bool		IsSeparator(char c);								// 0x200d5570
		void		FindBreak(BitmapFont *pFont, char *pText, bool bSkipSpaces, char **ppStart, char **ppEnd, DDWORD nWidth);	// 0x200d55a0
		int			CountLines(BitmapFont *pFont, char *pText, DDWORD nWidth);	// 0x200d5680
		void		Print(char *pText, float fTime, int nFlags, int nFont);	// 0x200d56d0: SCREENTEXT_
		bool		RemoveOldest();										// 0x200d5a00
		void		DrawCenter(HSURFACE hDest);							// 0x200d5af0
		void		DrawCaption(HSURFACE hDest);						// 0x200d5bf0
		void		Draw(HSURFACE hDest);								// 0x200d5d80
		void		DrawDown(HSURFACE hDest);							// 0x200d5ec0: from the first text
		void		DrawUp(HSURFACE hDest);								// 0x200d5f40: from the last text
		void		DrawLine(HSURFACE hDest, ScreenLine *pLine, int y, DDWORD nWidth);	// 0x200d5fe0
		void		DrawLineUp(HSURFACE hDest, ScreenLine *pLine, int y, DDWORD nWidth, int nMaxLines);	// 0x200d6150
		void		DrawCentered(HSURFACE hDest, ScreenLine *pLine, int y, DDWORD nWidth, BitmapFont *pFont);	// 0x200d6330

		// These put the names of the keys in a text: #command#.
		char*		FindKeyName(char *pCommand);						// 0x200d64d0
		void		ReplaceKey(char *pText, char *pMark, char *pOut);	// 0x200d6520
		void		ReplaceKeys(char *pText, char *pOut);				// 0x200d6600

	private:

		// The time of the next text starts now.
		void		StartFirst(float fTime)
		{
			if(m_Lines.m_pFirst)
				m_Lines.m_pFirst->m_fEnd = m_Lines.m_pFirst->m_fLength + fTime;
		}

		ScreenLine*	AddLine(char *pText, float fStart, float fLength, D_WORD nFlags, int nFont)
		{
			ScreenLine *pLine = GetFree();
			if(!pLine)
			{
				if(!RemoveOldest())
					return 0;
				pLine = GetFree();
				if(!pLine)
					return 0;
			}
			m_Lines.AddLast(pLine);
			pLine->Set(pText, fStart, fLength, nFlags, nFont);
			return pLine;
		}

		ScreenLine*	GetFree()
		{
			if(!m_Lines.m_pFree)
				return 0;
			return m_Lines.Alloc();
		}

		PoolList<ScreenLine>	m_Lines;		// +0x000
		BitmapFont	*m_pFonts[NUM_TEXT_COLORS];	// +0x014
		BitmapFont	*m_pCaptionFont;			// +0x02c
		DDWORD		m_nWidth;					// +0x030
		DDWORD		m_nHeight;					// +0x034
		DRect		m_rcArea;					// +0x038
		int			m_nMaxLines;				// +0x048
		ScreenLine	m_Center;					// +0x04c
		ScreenLine	m_Caption;					// +0x18c
};

extern ScreenText	g_ScreenText;		// 0x201d24b8

#endif  // __SCREENTEXT_H__
