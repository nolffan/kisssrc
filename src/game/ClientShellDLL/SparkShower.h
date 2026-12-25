// SparkShower.h -- sparks when a shot touches metal.
//
// cshell.dll 0x20064430 to 0x20064620. The names are ours.

#ifndef __SPARKSHOWER_H__
#define __SPARKSHOWER_H__

#include "SfxMgr.h"

#define SFX_SPARKSHOWER		0x22

class SparkShowerCreator : public SfxCreator
{
	public:

						SparkShowerCreator()	{}					// 0x20064460

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20064470

		void			AddSpark(DVector *pPos, DVector *pDir);		// 0x20064520

		char			*m_pSprite;					// +0x04: nothing uses it
};

#endif  // __SPARKSHOWER_H__
