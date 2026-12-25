// GrinderBlast.h -- the pillar and the lightning where the grinder hits.
//
// cshell.dll 0x2003ea00 to 0x2003f6d0. The names are ours.

#ifndef __GRINDERBLAST_H__
#define __GRINDERBLAST_H__

#include "SfxMgr.h"
#include "FirePillar.h"
#include "Lightning.h"

#define SFX_GRINDERBLAST	0x2b

enum GrinderBlastState
{
	BLASTSTATE_GROW,
	BLASTSTATE_WAIT,
	BLASTSTATE_FADE,
	BLASTSTATE_DONE
};

// The size is 0x33c.
class GrinderBlast : public ActiveItem
{
	public:

						GrinderBlast()			// 0x2003edf0
		{
			m_fTime = 0.0f;
			m_nState = BLASTSTATE_GROW;
			m_fStateTime = 0.0f;
		}
						~GrinderBlast();							// 0x2003ee90

		virtual void	Init()										// 0x2003ee60
		{
			m_fTime = 0.0f;
			m_nState = BLASTSTATE_GROW;
			m_fStateTime = 0.0f;
		}
		virtual void	Term()				{Clear();}				// 0x2003ee80

		void			Setup(DVector *pPos, DBYTE nSprite);		// 0x2003eef0
		void			Grow(float fTime);							// 0x2003f2d0
		void			Wait(float fTime);							// 0x2003f370
		void			Fade(float fTime);							// 0x2003f3b0
		void			Update(float fTime);						// 0x2003f4b0
		bool			IsDone();									// 0x2003f530
		void			Clear();									// 0x2003f560

		float			m_fTime;					// +0x010
		FirePillar		m_Pillar;					// +0x014
		Lightning		m_Lightning;				// +0x134
		float			m_fHeight;					// +0x318
		DVector			m_vPos;						// +0x31c
		DVector			m_vEnd;						// +0x328
		int				m_nState;					// +0x334: BLASTSTATE_
		float			m_fStateTime;				// +0x338
};

class GrinderBlastCreator : public SfxTimedPoolCreator<GrinderBlast>
{
	public:

						GrinderBlastCreator()	{m_pPool = new ActivePool<GrinderBlast>(32);}	// 0x2003ea70
						~GrinderBlastCreator()	{DeletePool();}		// 0x2003eb90

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003ebc0
		// Update: 0x2003ec70, OnObjectRemove: 0x2003ed70, Clear: 0x2003ed80
		virtual void	CreateBlast(HLOCALOBJ hObject, DVector *pPos, DBYTE nSprite);	// 0x2003ec10
};

extern GrinderBlastCreator	g_GrinderBlasts;	// 0x20128788

#endif  // __GRINDERBLAST_H__
