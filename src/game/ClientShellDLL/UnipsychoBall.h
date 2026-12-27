// UnipsychoBall.h -- the fire behind a ball of fire of the unipsycho.
//
// cshell.dll 0x20047170 to 0x200478d0. The names are ours.

#ifndef __UNIPSYCHOBALL_H__
#define __UNIPSYCHOBALL_H__

#include "SfxMgr.h"
#include "Canvas.h"
#include "EmitTracker.h"

#define SFX_UNIPSYCHOBALL	0x10

// The size is 0x60.
class UnipsychoBall
{
	public:

						UnipsychoBall(HLOCALOBJ hObject);			// 0x20047480
						~UnipsychoBall();							// 0x20047550

		virtual void	Update(float fTime);						// 0x200475a0
		virtual bool	IsDone()			{return false;}			// 0x20047740

		void			AddFire(DVector *pPos);						// 0x20047750
		void			Clear();									// 0x20047840

		HLOCALOBJ		m_hObject;					// +0x04
		bool			m_bFirst;					// +0x08
		DVector			m_vPos;						// +0x0c
		float			m_fEmitDist;				// +0x18
		EmitTracker		m_Tracker;					// +0x1c
		VelocityTracker	m_Velocity;					// +0x44
		Canvas			*m_pCanvas;					// +0x5c
};

class UnipsychoBallCreator : public SfxCreator
{
	public:

						UnipsychoBallCreator()	{m_List.Create(128);}	// 0x20047240
						// ~UnipsychoBallCreator: 0x200471b0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200472d0
		virtual void	Update(float fTime);						// 0x20047390
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x200473c0
		virtual void	Clear()				{m_List.DeleteAll();}	// 0x20047430

		OwnerPtrList<UnipsychoBall>	m_List;			// +0x04, ~: 0x20047870
};

#endif  // __UNIPSYCHOBALL_H__
