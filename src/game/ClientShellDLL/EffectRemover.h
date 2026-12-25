// EffectRemover.h -- the server removes the effects of an object.
//
// cshell.dll 0x2005eb70 to 0x2005ec00. The names are ours.

#ifndef __EFFECTREMOVER_H__
#define __EFFECTREMOVER_H__

#include "SfxMgr.h"

#define SFX_REMOVEEFFECTS			0x05

class EffectRemover : public SfxCreator
{
	public:

						EffectRemover()		{}						// 0x2005ebb0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2005ebc0
};

#endif  // __EFFECTREMOVER_H__
