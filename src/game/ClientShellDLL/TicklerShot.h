// TicklerShot.h -- the wide beam of the tickler.
//
// cshell.dll 0x20044420 to 0x200455b0. The names are ours.

#ifndef __TICKLERSHOT_H__
#define __TICKLERSHOT_H__

#include "SfxMgr.h"
#include "LineArray.h"

#define SFX_TICKLERSHOT		0x2e

// The size is 0x11c.
class TicklerShot : public ActiveItem
{
	public:

						TicklerShot()		{Init();}				// 0x20044880
						~TicklerShot();								// 0x200448f0

		virtual void	Init()				{m_hLines = 0; m_fTime = 0.0f; m_Lines.Clear();}	// 0x200448c0
		virtual void	Term()				{Clear();}				// 0x200448e0

		void			Setup(DVector *pPos, DVector *pDir);		// 0x20044910
		void			Clear();									// 0x200452e0
		bool			IsDone();									// 0x20045320
		void			UpdateLine(HDELINE hLine, float fFade, float fMove);	// 0x20045340
		void			Update(float fTime);						// 0x200453c0

		HLOCALOBJ		m_hLines;					// +0x010
		LineArray<64>	m_Lines;					// +0x014
		float			m_fTime;					// +0x118
};

class TicklerShotCreator : public SfxTimedPoolCreator<TicklerShot>
{
	public:

						TicklerShotCreator()	{m_pPool = new ActivePool<TicklerShot>(16);}	// 0x20044490
						~TicklerShotCreator()	{DeletePool();}		// 0x200445b0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200445e0
		// Update: 0x20044700, OnObjectRemove: 0x20044800, Clear: 0x20044810
};

#endif  // __TICKLERSHOT_H__
