// BladeCharge.h -- the light in the hand of a blade master before a throw.
//
// cshell.dll 0x2003ce60 to 0x2003d6a0. The names are ours.

#ifndef __BLADECHARGE_H__
#define __BLADECHARGE_H__

#include "SfxMgr.h"
#include "EmitTracker.h"

#define SFX_BLADECHARGE		0x1f

// The size is 0x48.
class BladeCharge : public ObjectEffect
{
	public:

						BladeCharge(ObjectRef &object);				// 0x2003d180
		virtual			~BladeCharge();								// 0x2003d380
		virtual void	Update(float fTime);						// 0x2003d3f0
		virtual bool	IsDone();									// 0x2003d530

		void			AddFlame(DVector *pPos);					// 0x2003d550
		void			DeleteFlare();								// 0x2003d620

		HLOCALOBJ		m_hMaster;					// +0x08
		bool			m_bFirst;					// +0x0c
		float			m_fEndTime;					// +0x10
		HLOCALOBJ		m_hFlare;					// +0x14
		float			m_fAngle;					// +0x18: the alpha is its sine
		float			m_fAngleSpeed;				// +0x1c
		EmitTracker		m_Tracker;					// +0x20
};

class BladeChargeCreator : public SfxCreator
{
	public:

						BladeChargeCreator()	{m_List.Create(16);}	// 0x2003cf20

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003cfb0
		virtual void	Update(float fTime);						// 0x2003d060
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2003d0e0
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x2003d140

		OwnerPtrList<BladeCharge>	m_List;			// +0x04, ~: 0x2003d650
};

#endif  // __BLADECHARGE_H__
