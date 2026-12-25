// ShakeEffect.h -- the message of an explosion that shakes the camera.
//
// cshell.dll 0x20052f10 to 0x20052fa0. The names are ours.

#ifndef __SHAKEEFFECT_H__
#define __SHAKEEFFECT_H__

#include "SfxMgr.h"

#define SFX_SHAKE			0x52

class ShakeCreator : public SfxCreator
{
	public:

						ShakeCreator()		{}						// 0x20052f40

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20052f50
};

#endif  // __SHAKEEFFECT_H__
