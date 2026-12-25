// MeanieBeanie.h -- the propeller on the head of a meanie.
//
// cshell.dll 0x2003b080 to 0x2003be80. The names are ours.

#ifndef __MEANIEBEANIE_H__
#define __MEANIEBEANIE_H__

#include "SfxMgr.h"

#define SFX_MEANIEBEANIE	0x32

// The kinds of the propeller (the server sends them).
#define PROPELLER_SPRITE	0		// two polygons that turn
#define PROPELLER_MODEL		1
#define PROPELLER_REMOVE	2

// The size is 0x48.
class MeanieBeanie : public PoolEffect
{
	public:

						MeanieBeanie()		{Init();}				// 0x2003b490
						~MeanieBeanie();						// 0x2003b4d0

		virtual void	Init()											// 0x2003b4b0
		{
			m_hObject = 0;
			m_hLines = 0;
			m_hModel = 0;
			m_fAngle = 0.0f;
		}
		virtual void	Term()				{Clear();}				// 0x2003b4c0
		virtual void	Update(float fTime);						// 0x2003bca0
		virtual bool	IsDone()			{return false;}			// 0x2003bcd0

		void			Setup(ObjectRef &object, int nType);		// 0x2003b4e0
		void			MoveBlades(float fTime);					// 0x2003b530
		void			SetBlade(DELine *pLine, DVector *pPos, DVector *pSide, DVector *pWidth);	// 0x2003b5e0
		void			CreateSprites();							// 0x2003b680
		void			UpdateSprites(float fTime);					// 0x2003b910
		void			CreateModel();								// 0x2003ba90
		void			UpdateModel(float fTime);							// 0x2003bc50
		void			Clear();									// 0x2003bce0

		HLOCALOBJ		m_hLines;					// +0x14
		HDELINE			m_hBlue;					// +0x18
		HDELINE			m_hRed;						// +0x1c
		DDWORD			m_Unknown20;				// +0x20
		HLOCALOBJ		m_hModel;					// +0x24
		DRotation		m_Rot;						// +0x28
		DVector			m_vPos;						// +0x38
		float			m_fAngle;					// +0x44
};

class MeanieBeanieCreator : public SfxPoolCreator<MeanieBeanie>
{
	public:

						MeanieBeanieCreator()	{m_pPool = new ActivePool<MeanieBeanie>(16);}	// 0x2003b0f0
						~MeanieBeanieCreator()	{DeletePool();}		// 0x2003b210

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003b240
		// Update: 0x2003b310, OnObjectRemove: 0x2003b340, Clear: 0x2003b420
};

#endif  // __MEANIEBEANIE_H__
