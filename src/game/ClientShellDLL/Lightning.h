// Lightning.h -- a line of lightning between two points.
//
// cshell.dll 0x200041f0 to 0x20005f30. The names are ours. The line is a chain
// of segments. Create cuts the chain in two again and again, and moves each cut
// by a random offset. Rebuild makes the same shape again between new points.

#ifndef __LIGHTNING_H__
#define __LIGHTNING_H__

#include <math.h>
#include "ClientGlobals.h"
#include "ObjectCreate.h"
#include "StrCopy.h"

// A corner of a line. The data is the same as DELinePt. The size is 0x28.
struct LightningCorner
{
					LightningCorner()		{}				// 0x20005f30

	void			SetUV(float u, float v)
	{
		m_fU = u;
		m_fV = v;
	}

	DVector			m_vPos;					// +0x00
	float			m_fU;					// +0x0c
	float			m_fV;					// +0x10
	float			m_Unknown14;
	float			m_fRed;					// +0x18
	float			m_fGreen;				// +0x1c
	float			m_fBlue;				// +0x20
	float			m_fAlpha;				// +0x24
};

// The data is the same as DELine. The size is 0xa4.
struct LightningPoly
{
	DDWORD			m_dwFlags;				// +0x00
	LightningCorner	m_Corners[4];			// +0x04: 0 and 1 are the start, 2 and 3 the end
};

// The size is 0x24.
struct LightningSegment
{
	LightningSegment()
	{
		VEC_INIT(m_vStart);
		VEC_INIT(m_vEnd);
		m_hLine = 0;
		m_pPrev = 0;
		m_pNext = 0;
	}

	// Gives the length. pDir gets the same length: it is not a unit vector.
	float GetDir(DVector *pDir)								// 0x20004a10
	{
		VEC_SUB(*pDir, m_vEnd, m_vStart);
		return VEC_MAG(*pDir);
	}

	float GetLength()
	{
		DVector vDir;
		VEC_SUB(vDir, m_vEnd, m_vStart);
		return VEC_MAG(vDir);
	}

	DVector			m_vStart;				// +0x00
	DVector			m_vEnd;					// +0x0c
	HDELINE			m_hLine;				// +0x18
	LightningSegment	*m_pPrev;			// +0x1c
	LightningSegment	*m_pNext;			// +0x20
};

// The size is 0x0c.
class LightningSegments
{
	public:

		LightningSegments()
		{
			m_pFirst = 0;
			m_pLast = 0;
			m_nSegments = 0;
		}

		~LightningSegments()			{RemoveAll();}		// 0x20004510: not sure which of the two

		bool		IsEmpty()			{return !m_pFirst && !m_pLast;}

		void Remove(LightningSegment *pSegment)				// 0x20005de0
		{
			if(pSegment == m_pFirst)
				m_pFirst = pSegment->m_pNext;
			if(pSegment == m_pLast)
				m_pLast = pSegment->m_pPrev;
			if(pSegment->m_pPrev)
				pSegment->m_pPrev->m_pNext = pSegment->m_pNext;
			if(pSegment->m_pNext)
				pSegment->m_pNext->m_pPrev = pSegment->m_pPrev;
			delete pSegment;
			m_nSegments--;
		}

		void RemoveAll()
		{
			LightningSegment *pSegment = m_pFirst;
			while(pSegment)
			{
				LightningSegment *pNext = pSegment->m_pNext;
				Remove(pSegment);
				pSegment = pNext;
			}
			m_pFirst = 0;
			m_pLast = 0;
			m_nSegments = 0;
		}

		LightningSegment* AddFirst(DVector *pStart, DVector *pEnd)	// 0x20004a50
		{
			LightningSegment *pSegment = new LightningSegment;
			if(!pSegment)
				return 0;

			VEC_COPY(pSegment->m_vStart, *pStart);
			VEC_COPY(pSegment->m_vEnd, *pEnd);
			m_nSegments++;
			if(IsEmpty())
			{
				m_pFirst = pSegment;
				m_pLast = pSegment;
				return pSegment;
			}
			m_pFirst->m_pPrev = pSegment;
			pSegment->m_pNext = m_pFirst;
			m_pFirst = pSegment;
			return pSegment;
		}

		LightningSegment* InsertAfter(LightningSegment *pSegment, LightningSegment *pNew)
		{
			if(IsEmpty())
				return 0;

			if(pSegment == m_pLast)
				m_pLast = pNew;
			if(pSegment->m_pNext)
				pSegment->m_pNext->m_pPrev = pNew;
			pNew->m_pNext = pSegment->m_pNext;
			pSegment->m_pNext = pNew;
			pNew->m_pPrev = pSegment;
			m_nSegments++;
			return pNew;
		}

		// Cuts a segment in two, and gives the second.
		LightningSegment* Split(LightningSegment *pSegment, float fPlace)	// 0x20004e70
		{
			DVector vPlace, vDir;

			VEC_SUB(vDir, pSegment->m_vEnd, pSegment->m_vStart);
			VEC_MULSCALAR(vDir, vDir, fPlace);
			VEC_ADD(vPlace, vDir, pSegment->m_vStart);

			LightningSegment *pNew = new LightningSegment;
			if(!pNew)
				return 0;
			VEC_COPY(pNew->m_vStart, vPlace);
			VEC_COPY(pNew->m_vEnd, pSegment->m_vEnd);
			VEC_COPY(pSegment->m_vEnd, vPlace);
			if(!IsEmpty())
				return InsertAfter(pSegment, pNew);
			return 0;
		}

		LightningSegment	*m_pFirst;		// +0x00
		LightningSegment	*m_pLast;		// +0x04
		int			m_nSegments;			// +0x08
};

// The size is 0x10.
struct LightningOffset
{
	LightningOffset()
	{
		VEC_INIT(m_vOffset);
		m_pNext = 0;
	}

	DVector			m_vOffset;				// +0x00
	LightningOffset	*m_pNext;				// +0x0c
};

// The offsets of the cuts, in the order of Split. The size is 0x08.
class LightningOffsets
{
	public:

		LightningOffsets()
		{
			m_pFirst = 0;
			m_pLast = 0;
		}

		~LightningOffsets()				{RemoveAll();}		// 0x200044c0

		void Remove(LightningOffset *pOffset, LightningOffset *pNext)
		{
			if(!pOffset)
				return;
			if(pOffset == m_pFirst)
				m_pFirst = pNext;
			if(pOffset == m_pLast)
				m_pLast = 0;
			delete pOffset;
		}

		void RemoveAll()
		{
			LightningOffset *pOffset = m_pFirst;
			while(pOffset)
			{
				LightningOffset *pNext = pOffset->m_pNext;
				Remove(pOffset, pNext);
				pOffset = pNext;
			}
			m_pFirst = 0;
			m_pLast = 0;
		}

		LightningOffset* Add(DVector *pVector)				// 0x20004e20
		{
			LightningOffset *pOffset = new LightningOffset;
			if(!pOffset)
				return 0;
			if(!m_pFirst)
				m_pFirst = pOffset;
			else
				m_pLast->m_pNext = pOffset;
			m_pLast = pOffset;
			VEC_COPY(pOffset->m_vOffset, *pVector);
			return pOffset;
		}

		LightningOffset	*m_pFirst;			// +0x00
		LightningOffset	*m_pLast;			// +0x04
};

// The size is 0x1e4.
class Lightning
{
	public:

						Lightning();						// 0x200041f0
						~Lightning();						// 0x200043b0

		void			Create(DVector *pStart, DVector *pEnd);	// 0x20004580: a new shape
		void			Remove();							// 0x20004b30
		void			Term();								// 0x20004b40
		void			Split(LightningSegment *pSegment, LightningOffset *pOffset);	// 0x20004c70: random offsets if pOffset is NULL
		void			Move(DVector *pStart, DVector *pEnd);	// 0x20004f90: only the first and the last segment
		void			Update(float fTime, DVector *pStart, DVector *pEnd);	// 0x200051b0
		void			ShowFlareAtEnd(bool bShow, char *pSprite, DDWORD dwFlags);	// 0x200055f0
		void			ShowFlareAtStart(bool bShow, char *pSprite, DDWORD dwFlags);	// 0x20005870
		void			Rebuild(DVector *pStart, DVector *pEnd);	// 0x20005af0: the same shape
		void			Show(bool bShow);					// 0x20005e30

		void			SetOffset(float fMin, float fMax)	{m_fMinOffset = fMin; m_fMaxOffset = fMax;}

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

		void			InitLine(LightningPoly *pLine)
		{
			pLine->m_dwFlags = 0x13;
			pLine->m_Corners[0].SetUV(m_fMinUV, m_fMaxUV);
			pLine->m_Corners[1].SetUV(m_fMaxUV, m_fMaxUV);
			pLine->m_Corners[2].SetUV(m_fMinUV, m_fMinUV);
			pLine->m_Corners[3].SetUV(m_fMaxUV, m_fMinUV);
			pLine->m_Corners[0].m_fRed = 1.0f;
			pLine->m_Corners[0].m_fGreen = 1.0f;
			pLine->m_Corners[0].m_fBlue = 1.0f;
			pLine->m_Corners[0].m_fAlpha = 0.9f;
			pLine->m_Corners[1].m_fRed = 1.0f;
			pLine->m_Corners[1].m_fGreen = 1.0f;
			pLine->m_Corners[1].m_fBlue = 1.0f;
			pLine->m_Corners[1].m_fAlpha = 0.9f;
			pLine->m_Corners[2].m_fRed = 1.0f;
			pLine->m_Corners[2].m_fGreen = 1.0f;
			pLine->m_Corners[2].m_fBlue = 1.0f;
			pLine->m_Corners[2].m_fAlpha = 0.9f;
			pLine->m_Corners[3].m_fRed = 1.0f;
			pLine->m_Corners[3].m_fGreen = 1.0f;
			pLine->m_Corners[3].m_fBlue = 1.0f;
			pLine->m_Corners[3].m_fAlpha = 0.9f;
			pLine->m_Corners[0].m_Unknown14 = 0.0f;
			pLine->m_Corners[1].m_Unknown14 = 0.0f;
			pLine->m_Corners[2].m_Unknown14 = 0.0f;
			pLine->m_Corners[3].m_Unknown14 = 0.0f;
		}

		void			SetFlarePos(DVector *pStart, DVector *pEnd)	// 0x20004ae0
		{
			if(m_hEndFlare)
				g_pClientDE->SetObjectPos(m_hEndFlare, pEnd);
			if(m_hStartFlare)
				g_pClientDE->SetObjectPos(m_hStartFlare, pStart);
		}

		// Retail uses the sprite and the place of the end also for the flare at the start.
		void			CreateFlare(HLOCALOBJ *phFlare, DDWORD dwFlags)	// 0x20005440
		{
			if(!m_Segments.m_pFirst)
				return;
			LightningSegment *pLast = m_Segments.m_pLast;
			if(!pLast)
				return;

			ObjectCreate create(OT_SPRITE);
			create.SetFilename(m_EndSprite);
			*create.m_pFlags = dwFlags | FLAG_VISIBLE;
			*create.m_pPos = pLast->m_vEnd;
			*phFlare = CreateObject(&create);
			if(*phFlare)
			{
				DVector vScale;

				g_pClientDE->SetObjectColor(*phFlare, 1.0f, 1.0f, 1.0f, 0.75f);
				VEC_SET(vScale, 0.5f, 0.5f, 0.5f);
				g_pClientDE->SetObjectScale(*phFlare, &vScale);
			}
		}

		// Makes the corners of a segment. If it is not the first, it starts at the end of the last one.
		void			MakeLine(LightningSegment *pSegment, LightningPoly *pLine, bool bFirst)	// 0x200052a0
		{
			DVector vDir, vSide, vOther;

			float fScale = 1.0f / pSegment->GetDir(&vDir);
			VEC_MULSCALAR(vDir, vDir, fScale);
			if(vDir.y < 0.95f && vDir.y > -0.95f)
			{
				vSide.z = -vDir.x;
				vSide.x = m_fWidth * vDir.z;
				vSide.y = 0.0f;
				vSide.z = m_fWidth * vSide.z;
			}
			else
			{
				VEC_SET(vSide, m_fWidth, 0.0f, 0.0f);
			}
			VEC_MULSCALAR(vOther, vSide, -1.0f);

			if(bFirst == true)
			{
				VEC_ADD(pLine->m_Corners[0].m_vPos, vSide, pSegment->m_vStart);
				VEC_ADD(pLine->m_Corners[1].m_vPos, vOther, pSegment->m_vStart);
			}
			else
			{
				VEC_COPY(pLine->m_Corners[0].m_vPos, pLine->m_Corners[2].m_vPos);
				VEC_COPY(pLine->m_Corners[1].m_vPos, pLine->m_Corners[3].m_vPos);
			}
			VEC_ADD(pLine->m_Corners[2].m_vPos, vSide, pSegment->m_vEnd);
			VEC_ADD(pLine->m_Corners[3].m_vPos, vOther, pSegment->m_vEnd);
		}

		char			m_Sprite[0x80];			// +0x000
		int				m_nWidth;				// +0x080: of the texture. Not sure
		int				m_nHeight;				// +0x084: not sure
		float			m_fMinUV;				// +0x088
		float			m_fMaxUV;				// +0x08c
		float			m_fWidth;				// +0x090: half of the width of the line
		float			m_fMinLength;			// +0x094: Split does not cut shorter segments
		float			m_fMinOffset;			// +0x098: for a length of 1
		float			m_fMaxOffset;			// +0x09c
		int				m_Unknowna0;
		float			m_fDelay;				// +0x0a4: until the next shape
		float			m_fTime;				// +0x0a8: since the last shape
		HLOCALOBJ		m_hLines;				// +0x0ac
		DVector			m_vStart;				// +0x0b0
		DVector			m_vEnd;					// +0x0bc
		LightningSegments	m_Segments;			// +0x0c8
		LightningOffsets	m_Offsets;			// +0x0d4
		bool			m_bEndFlare;			// +0x0dc
		bool			m_bStartFlare;			// +0x0dd
		char			m_EndSprite[0x7f];		// +0x0de
		char			m_StartSprite[0x7f];	// +0x15d
		HLOCALOBJ		m_hEndFlare;			// +0x1dc
		HLOCALOBJ		m_hStartFlare;			// +0x1e0
};

#endif  // __LIGHTNING_H__
