// PlayerRespawn.h -- what a client shows when a player dies in pieces or comes back.
//
// cshell.dll 0x2007b2a0 to 0x2007b5f0. The names are ours.

#ifndef __PLAYERRESPAWN_H__
#define __PLAYERRESPAWN_H__

#include "EffectDecls.h"

#define SFX_GIBPLAYER		0x5f		// a byte: the number of the player
#define SFX_RESPAWNPLAYER	0x60		// the same byte, and a position

class PlayerRespawnCreator : public SfxCreator
{
	public:

						PlayerRespawnCreator()	{m_nSprite = -1;}	// 0x2007b340
						~PlayerRespawnCreator()	{}					// 0x2007b350

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2007b360

		void			GibPlayer(DBYTE nPlayer);					// 0x2007b3d0
		void			RespawnPlayer(HLOCALOBJ hObject, DBYTE nPlayer, DVector *pPos);	// 0x2007b4e0

		int				m_nSprite;					// +0x04: in SpriteIndices.txt. -1 before the first death
};

#endif  // __PLAYERRESPAWN_H__
