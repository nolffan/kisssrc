// NullEffect.h -- an effect that does nothing.
//
// cshell.dll 0x20073960 to 0x20073d30. The names are ours.

#ifndef __NULLEFFECT_H__
#define __NULLEFFECT_H__

#include "SfxMgr.h"

#define SFX_NULL			0x4f

// The size is 8.
class NullEffect : public ObjectEffect
{
	public:

						NullEffect(ObjectRef &object);				// 0x20073a00
						// The deleting destructor is at 0x20073a20.
		virtual			~NullEffect();								// 0x20073a40
		virtual void	Update(float fTime);						// 0x20073a60
		virtual bool	IsDone();									// 0x20073a70

		bool			Read(HMESSAGEREAD hMessage);				// 0x20073a50
};

// The constructor: 0x20073a80
// The destructor: 0x20073980
// Create: 0x20073b60
// Update: 0x20073c40
// OnObjectRemove: 0x20073c70
// Clear: 0x20073cf0
typedef SfxObjectCreator<NullEffect, 100> NullEffectCreator;	// ~OwnerPtrList<NullEffect>: 0x20073b10

#endif  // __NULLEFFECT_H__
