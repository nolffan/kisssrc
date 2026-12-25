// BeamTrail.h -- a trail of polygons behind an object that moves.
//
// cshell.dll 0x2006fd90 to 0x20071260. The names are ours.

#ifndef __BEAMTRAIL_H__
#define __BEAMTRAIL_H__

#include "Canvas.h"
#include "EffectPool.h"

// The two ends of the edge of a trail.
struct TrailEdge
{
	DVector			m_vLeft;
	DVector			m_vRight;
};

// One polygon of the trail. The size is 0xc8.
class TrailSegment : public LinkedItem
{
	public:

						TrailSegment()		{m_Line.m_Unknown_0x00 = 0;}	// 0x2006ff10
						~TrailSegment()		{Term();}						// 0x2006ff30

		virtual void	Init()				{}								// 0x2006ff40
		virtual void	Term()				{m_pNext = 0; m_pPrev = 0;}		// 0x2006ff50

		// The points 0 and 1 are at the new end, the points 2 and 3 at the old end.
		DELine			m_Line;						// +0x14
		float			m_fLength;					// +0xb8
		DVector			m_vDir;						// +0xbc
};

// The size is 0xa4.
class BeamTrail
{
	public:

						BeamTrail(int nMax);							// 0x2006fd90
						~BeamTrail();									// 0x2006ff60

		// Moves the new end. A long movement makes more than one segment.
		void			Extend(TrailSegment *pSegment, TrailEdge *pEdge, float fDist);	// 0x2006ff90
		void			Update(DVector *pPos, TrailEdge *pEdge, float fTime);	// 0x200703d0
		bool			AddSegment(DELinePt *pPoints);					// 0x20070840
		void			Draw(DVector *pPos);							// 0x20070ab0
		void			Clear();										// 0x20070f00
		void			CreateLines(DVector *pPos);						// 0x20070fa0
		void			SetSprite(char *pSprite)
		{
			unsigned int i, j;
			for(i=0, j=0; i < PATHNAME_LEN-1; i++, j++)
			{
				if(!pSprite[i])
				{
					if(i < PATHNAME_LEN-1)
					{
						m_Sprite[j] = 0;
						return;
					}
					break;
				}
				if(pSprite[i] == '\\')
				{
					m_Sprite[j] = '/';
					if(pSprite[i+1] == '\\')
						i++;
				}
				else
					m_Sprite[j] = pSprite[i];
			}
			m_Sprite[PATHNAME_LEN-1] = 0;
		}

		LinkedPool<TrailSegment>	*m_pSegments;	// +0x00
		int				m_nMax;						// +0x04
		HLOCALOBJ		m_hLines;					// +0x08
		float			m_fShrink;					// +0x0c: the length that goes away in one second
		float			m_fSegmentLength;			// +0x10
		float			m_fAlpha;					// +0x14
		float			m_fMaxLength;				// +0x18: 0 if m_fShrink is used
		float			m_fLength;					// +0x1c
		bool			m_bUnlit;					// +0x20: the line flag 2
		bool			m_bNarrow;					// +0x21: the first segment is half as wide
		bool			m_bAdditive;				// +0x22
		char			m_Sprite[PATHNAME_LEN];		// +0x23
};

#endif  // __BEAMTRAIL_H__
