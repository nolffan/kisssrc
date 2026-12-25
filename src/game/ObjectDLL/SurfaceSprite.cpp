// SurfaceSprite.cpp -- the sprites on the surfaces of the level.
//
// object.lto 0x10102350 to 0x101024b0. The name is ours.

#include "Gib.h"
#include "IndexFile.h"
#include "ObjectMessage.h"
#include "Print.h"


void AddSurfaceSprite(HPOLY hPoly, DVector *pNormal, DDWORD dwFlags, DVector *pPos, char *pSprite)
{
	if(hPoly == (HPOLY)INVALID_HPOLY || !dwFlags || !pSprite)
		DebugPrintf("AddSurfaceSprite: Invalid parameters.");

	ObjectMessage msg(0);
	msg.WriteByte(2);
	msg.WriteByte((DBYTE)g_pSpriteIndices->FindName(pSprite));
	msg.WriteDWord((DDWORD)hPoly);
	msg.WriteVector(*pPos);
	msg.WriteCompVector(*pNormal);
	msg.SendSFX(*pPos);
}
