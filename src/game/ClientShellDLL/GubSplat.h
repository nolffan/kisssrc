// GubSplat.h -- the drops of a gub that hits something, and a splat on the wall.
//
// cshell.dll 0x200417a0 to 0x20041f80. The names are ours.

#ifndef __GUBSPLAT_H__
#define __GUBSPLAT_H__

#include "SfxMgr.h"

#define SFX_GUBSPLAT		0x28

class GubSplatCreator : public SfxCreator
{
	public:

						GubSplatCreator();	// 0x200417f0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20041800
		virtual void	Update(float fTime)					{}		// 0x20041f50
		virtual void	OnObjectRemove(ObjectRef &object)	{}		// 0x20041f60
		virtual void	Clear()								{}		// 0x20041f70

		void			AddSplat(char *pSprite, DVector *pPos, DVector *pDir, float fMinScale, float fMaxScale,
							float fAlpha, HPOLY hPoly);				// 0x20041d60
};

#endif  // __GUBSPLAT_H__
