// GibTrailSfx.h -- the server adds a GibTrail to an object.
//
// cshell.dll 0x20065380 to 0x200656f0. The names are ours.

#ifndef __GIBTRAILSFX_H__
#define __GIBTRAILSFX_H__

#include "SfxMgr.h"
#include "GibTrail.h"

#define SFX_GIBTRAIL		0x04

class GibTrailCreator : public SfxCreator
{
	public:

						GibTrailCreator()	{m_List.Create(512);}	// 0x20065450
						// ~GibTrailCreator: 0x200653c0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200654e0
		virtual void	Update(float fTime);						// 0x20065600
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20065630
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x200656a0

		OwnerPtrList<GibTrail>	m_List;			// +0x04, ~: 0x20065d00
};

#endif  // __GIBTRAILSFX_H__
