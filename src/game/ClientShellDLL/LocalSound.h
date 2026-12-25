// LocalSound.h -- the server plays a sound that has no place.
//
// cshell.dll 0x20062100 to 0x20062180. The names are ours.

#ifndef __LOCALSOUND_H__
#define __LOCALSOUND_H__

#include "SfxMgr.h"

#define SFX_LOCALSOUND		0x50

class LocalSoundCreator : public SfxCreator
{
	public:

						LocalSoundCreator()	{}						// 0x20062130

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20062140
};

#endif  // __LOCALSOUND_H__
