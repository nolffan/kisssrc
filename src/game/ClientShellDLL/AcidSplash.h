// AcidSplash.h -- the drops of a ball of acid that hits something.
//
// cshell.dll 0x2003df80 to 0x2003e150. The names are ours.

#ifndef __ACIDSPLASH_H__
#define __ACIDSPLASH_H__

#include "SfxMgr.h"

#define SFX_ACIDSPLASH		0x15

class AcidSplashCreator : public SfxCreator
{
	public:

						AcidSplashCreator();	// 0x2003dfd0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003dfe0

		void			AddDrop(DVector *pPos, DVector *pDir);		// 0x2003e040: does not use pDir
};

#endif  // __ACIDSPLASH_H__
