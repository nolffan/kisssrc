// GibTrailSfx.h -- the server adds a GibTrail to an object.
//
// cshell.dll 0x20065380 to 0x200656f0. The names are ours.

#ifndef __GIBTRAILSFX_H__
#define __GIBTRAILSFX_H__

#include "SfxMgr.h"
#include "GibTrail.h"

#define SFX_GIBTRAIL		0x04

class GibTrailCreator : public SfxListCreatorBase<GibTrail>
{
	public:

						GibTrailCreator()	{m_List.Create(512);}	// 0x20065450
						// ~GibTrailCreator: 0x200653c0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200654e0
		virtual void	Update(float fTime);						// 0x20065600
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20065630
		// Clear: 0x200656a0
};

#endif  // __GIBTRAILSFX_H__
