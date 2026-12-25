// GroundWave.h -- a wave on the ground that goes away from a point.
//
// cshell.dll 0x20040340 to 0x20041790. The names are ours.

#ifndef __GROUNDWAVE_H__
#define __GROUNDWAVE_H__

#include "SfxMgr.h"
#include "LineArray.h"

#define SFX_GROUNDWAVE		0x2f

#define WAVE_COLUMNS		8
#define WAVE_ROWS			8
#define MAX_WAVELINES		(WAVE_COLUMNS * WAVE_ROWS)

// The size is 0x2cc.
class GroundWave : public ActiveItem
{
	public:

						GroundWave()		{Init();}				// 0x200407a0
						~GroundWave();								// 0x20040860

		virtual void	Init()											// 0x20040810
		{
			m_hLines = 0;
			m_fTime = 0.0f;
			m_Lines.Clear();
			m_hEdges = 0;
			m_Edges.Clear();
		}
		virtual void	Term()				{Clear();}				// 0x20040850

		void			AddEdge(DVector *pPos, DVector *pDir, float fLength);	// 0x20040870
		void			AddPart(float fColumn, float fRow, float fFraction);	// 0x20040980
		void			Setup(DVector *pPos, DVector *pDir, DVector *pUp, float fSpeed, float fAngle, float fUnused,
							float fLength, float fWidth);			// 0x200410b0
		void			Clear();									// 0x200413a0
		bool			IsDone();									// 0x20041410
		void			MoveEdge(HDELINE hLine, DVector *pDir, float fLength, float fTime);	// 0x20041450
		void			Update(float fTime);						// 0x200414f0

		HLOCALOBJ		m_hLines;					// +0x010
		LineArray<MAX_WAVELINES>	m_Lines;		// +0x014
		DVector			m_vPos;						// +0x118
		DVector			m_vDir;						// +0x124
		DVector			m_vUp;						// +0x130
		float			m_fSpeed;					// +0x13c
		float			m_fAngle;					// +0x140
		float			m_fEndTime;					// +0x144
		float			m_fLength;					// +0x148
		float			m_fWidth;					// +0x14c
		float			m_fRowWidth;				// +0x150
		DVector			m_vColumn[WAVE_COLUMNS+1];	// +0x154
		float			m_fTime;					// +0x1c0
		HLOCALOBJ		m_hEdges;					// +0x1c4: nothing makes it
		LineArray<MAX_WAVELINES>	m_Edges;		// +0x1c8
};

class GroundWaveCreator : public SfxTimedPoolCreator<GroundWave>
{
	public:

						GroundWaveCreator()	{m_pPool = new ActivePool<GroundWave>(16);}	// 0x200403b0
						~GroundWaveCreator()	{DeletePool();}		// 0x200404d0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20040500
		// Update: 0x20040620, OnObjectRemove: 0x20040720, Clear: 0x20040730
};

#endif  // __GROUNDWAVE_H__
