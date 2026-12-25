// UniRider.h -- the fire and the wheel of the unipsycho.
//
// cshell.dll 0x2004a4f0 to 0x2004b180. The names are ours.

#ifndef __UNIRIDER_H__
#define __UNIRIDER_H__

#include "SfxMgr.h"
#include "EmitTracker.h"
#include "WheelTracker.h"

#define SFX_UNIRIDER		0x56

// The size is 0x50.
class UniRider : public ObjectEffect
{
	public:

						UniRider(ObjectRef &object);				// 0x2004a8c0
						// The deleting destructor is at 0x2004a980.
		virtual			~UniRider();								// 0x2004a9a0
		virtual void	Update(float fTime);						// 0x2004acf0
		virtual bool	IsDone();									// 0x2004afc0

		bool			Create(HMESSAGEREAD hMessage);				// 0x2004aa40
		void			CreateWheel();								// 0x2004aad0
		void			GetHeadPos(DVector *pPos, DRotation *pRot);	// 0x2004afd0
		void			UpdateWheel();								// 0x2004b030

		EmitTracker		m_Tracker;					// +0x08
		WheelTracker	m_WheelTracker;				// +0x30
		ObjectRef		m_Wheel;					// +0x48
		float			m_fWheelAngle;				// +0x4c
};

class UniRiderCreator : public SfxCreator
{
	public:

						UniRiderCreator()		{m_pRider = 0;}		// 0x2004a520

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004a530
		virtual void	Update(float fTime);						// 0x2004a7f0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004a810
		virtual void	Clear();									// 0x2004a840

		UniRider		*m_pRider;					// +0x04
};

#endif  // __UNIRIDER_H__
