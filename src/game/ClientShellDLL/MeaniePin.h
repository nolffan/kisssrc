// MeaniePin.h -- a pin of a meanie: it turns, and it burns.
//
// cshell.dll 0x2003a7b0 to 0x2003b080. The names are ours.

#ifndef __MEANIEPIN_H__
#define __MEANIEPIN_H__

#include "SfxMgr.h"
#include "EmitTracker.h"
#include "Canvas.h"

#define SFX_MEANIEPIN		0x33

// The size is 0x64.
class MeaniePin : public PoolEffect
{
	public:

						MeaniePin()			{m_hObject = 0;}	// 0x2003ab40
						~MeaniePin()		{Clear();}				// 0x2003abe0

		virtual void	Init()				{m_hObject = 0;}	// 0x2003abc0
		virtual void	Term()				{Clear();}				// 0x2003abd0
		virtual void	Update(float fTime);						// 0x2003ace0
		virtual bool	IsDone()			{return false;}			// 0x2003aed0

		void			Setup(ObjectRef &object, DVector *pTurn);	// 0x2003ac30
		void			Clear();									// 0x2003aee0
		void			AddFire(DVector *pPos, DVector *pDir, float fSpeed);	// 0x2003af10

		DVector			m_vTurn;					// +0x14: radians in one second
		EmitTracker		m_Tracker;					// +0x20
		VelocityTracker	m_Velocity;					// +0x48
		Canvas			*m_pCanvas;					// +0x60
};

class MeaniePinCreator : public SfxPoolCreator<MeaniePin>
{
	public:

						MeaniePinCreator()	{m_pPool = new ActivePool<MeaniePin>(16);}	// 0x2003a800

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003a920
		// Update: 0x2003a9c0, OnObjectRemove: 0x2003a9f0, Clear: 0x2003aad0
};

#endif  // __MEANIEPIN_H__
