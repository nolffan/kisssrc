// PlayerViewSfx.h -- the server tells which object is a player. The client then adds the parts of the body.
//
// cshell.dll 0x20062fe0 to 0x20063320. The names are ours.

#ifndef __PLAYERVIEWSFX_H__
#define __PLAYERVIEWSFX_H__

#include "PlayerView.h"
#include "SfxMgr.h"

#define SFX_PLAYERVIEW		0x0c

class PlayerViewCreator : public SfxCreator
{
	public:

						PlayerViewCreator()		{}					// 0x20063050
						~PlayerViewCreator()	{Clear();}			// 0x20063060

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20063070
		virtual void	Update(float fTime);						// 0x200631e0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20063250
		virtual void	Clear();									// 0x200632a0

		void			RemoveBody(PlayerView *pView);				// 0x20063320
};

#endif  // __PLAYERVIEWSFX_H__
