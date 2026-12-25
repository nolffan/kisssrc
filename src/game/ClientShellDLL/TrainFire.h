// TrainFire.h -- the fire, the smoke and the eyes of the train.
//
// cshell.dll 0x20050a50 to 0x20052530. The names are ours.

#ifndef __TRAINFIRE_H__
#define __TRAINFIRE_H__

#include "SfxMgr.h"
#include "EmitTracker.h"
#include "LineArray.h"
#include "LoopSound.h"

#define SFX_TRAIN			0x54

#define NUM_TRAINPIPES		4
#define NUM_TRAINFLAMES		16		// four at each pipe
#define NUM_FLAMEPOINTS		5

class NodeSprite;

// Gives points at equal distances on a line. The size is 0x30.
class LineStepper
{
	public:

						LineStepper();								// 0x20052340
						~LineStepper()		{Clear();}

		void			Clear();									// 0x20052350
		// With bHalf the first step has a half of the length.
		void			Setup(DVector *pStart, DVector *pDir, int nSteps, float fLength, float fUnused, bool bHalf);	// 0x20052360
		void			GetNext(DVector *pPos);						// 0x200523e0

		DVector			m_vStart;					// +0x00
		DVector			m_vStep;					// +0x0c
		DVector			m_vHalfStep;				// +0x18
		bool			m_bHalf;					// +0x24
		int				m_nSteps;					// +0x28
		int				m_nStep;					// +0x2c
};

// A flame that moves like a flag. The size is 0x1a8.
class FlameTail
{
	public:

						FlameTail()			{m_fWave = 0.0f;}		// 0x20051830
						~FlameTail();								// 0x20051850

		void			Setup(DVector *pPos, DVector *pDir, float fMaxLength, float fMinLength, float fHalfWidth, float fWaveSpeed, float fPhase, float fLengthSpeed);	// 0x20052230
		void			Update(DVector *pPos, DVector *pDir, float fTime);	// 0x20052290

		void			AddLines();									// 0x20051870
		void			SetLines(float fWave);						// 0x20051ac0
		void			SetPoints(DVector *pPos, DVector *pDir, float fLength);	// 0x20051dd0
		void			Create(DVector *pPos, DVector *pDir, float fLength);	// 0x200520e0

		HLOCALOBJ		m_hObject;					// +0x000
		LineArray<64>	m_Lines;					// +0x004
		float			m_fMaxLength;				// +0x108
		float			m_fMinLength;				// +0x10c
		float			m_fHalfWidth;				// +0x110
		float			m_fWave;					// +0x114
		float			m_fWaveSpeed;				// +0x118
		float			m_fPhase;					// +0x11c: of the length
		float			m_fLengthSpeed;				// +0x120
		DVector			m_vSide;					// +0x124
		DVector			m_vLeft[NUM_FLAMEPOINTS];	// +0x130
		DVector			m_vRight[NUM_FLAMEPOINTS];	// +0x16c
};

// The size is 0x26c.
class TrainFire
{
	public:

						TrainFire();								// 0x20050c60
						~TrainFire();								// 0x20050cf0

		void			Setup(ObjectRef &object);					// 0x20050dc0
		void			Update(float fTime);						// 0x200513a0

		void			AddPipeSmoke(DVector *pPos, DVector *pVel);	// 0x20051660
		void			AddStackFire(DVector *pPos, DVector *pVel);	// 0x20051740

		HLOCALOBJ		m_hObject;					// +0x000
		FlameTail		*m_pFlames[NUM_TRAINFLAMES];	// +0x004
		TrainFire		*m_pNext;					// +0x044
		EmitTracker		m_StackTracker;				// +0x048
		EmitTracker		m_PipeTrackers[NUM_TRAINPIPES];	// +0x070
		VelocityTracker	m_Velocity;					// +0x110
		NodeSprite		*m_pEyes[2];				// +0x128
		LoopSound		m_Sound;					// +0x130: nothing starts it
};

class TrainFireCreator : public SfxCreator
{
	public:

						TrainFireCreator()		{m_pFirst = 0;}		// 0x20050ac0
						~TrainFireCreator()		{DeleteAll();}		// 0x20050ad0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20050b10
		virtual void	Update(float fTime);						// 0x20050b90
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20050bc0
		virtual void	Clear()					{DeleteAll();}		// 0x20050c20

		void			DeleteAll()
		{
			TrainFire *pNext;
			for(TrainFire *pTrain = m_pFirst; pTrain; pTrain = pNext)
			{
				pNext = pTrain->m_pNext;
				delete pTrain;
			}
			m_pFirst = 0;
		}

		// RETAIL BUG: this does not take pTrain out of the list if it is not the first.
		void			Remove(TrainFire *pTrain)
		{
			if(!pTrain)
				return;
			TrainFire *pItem = m_pFirst;
			while(pItem != pTrain)
				pItem = pItem->m_pNext;
			if(pItem == m_pFirst)
				m_pFirst = pItem->m_pNext;
			delete pItem;
		}

		TrainFire		*m_pFirst;					// +0x04
};

#endif  // __TRAINFIRE_H__
