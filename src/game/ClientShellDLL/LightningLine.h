// LightningLine.h -- lightning from an object to a point. The user flags of the object switch it on.
//
// cshell.dll 0x20074950 to 0x20074f90. The names are ours.

#ifndef __LIGHTNINGLINE_H__
#define __LIGHTNINGLINE_H__

#include "SfxMgr.h"

#define SFX_LIGHTNINGLINE	0x53

class Lightning;

// The size is 0x1c.
class LightningLine : public ObjectEffect
{
	public:

						LightningLine(ObjectRef &object);			// 0x20074a10
						// The deleting destructor is at 0x20074a40.
		virtual			~LightningLine();							// 0x20074a60
		virtual void	Update(float fTime);						// 0x20074af0
		virtual bool	IsDone();									// 0x20074cd0

		bool			Read(HMESSAGEREAD hMessage);				// 0x20074ad0

		bool			m_bOn;						// +0x08
		Lightning		*m_pLightning;				// +0x0c
		DVector			m_vEnd;						// +0x10
};

// The constructor: 0x20074ce0
// The destructor: 0x20074990
// Create: 0x20074dc0
// Update: 0x20074ea0
// OnObjectRemove: 0x20074ed0
// Clear: 0x20074f50
typedef SfxObjectCreator<LightningLine, 100> LightningLineCreator;	// ~OwnerPtrList<LightningLine>: 0x20074d70

#endif  // __LIGHTNINGLINE_H__
