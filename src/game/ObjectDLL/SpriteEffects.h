// SpriteEffects.h -- the beams and the sprites that the server starts on the clients.
//
// object.lto 0x100d9980 to 0x100dac30. The names are ours.

#ifndef __SPRITEEFFECTS_H__
#define __SPRITEEFFECTS_H__

#include "BaseClass.h"

// If the flags of a beam have this bit, the beam gets an ID.
#define BEAM_HASID		0x0800
#define BEAM_STOP		0x1000

// These give the ID of the beam, or -1.
int		StartPointBeam(DVector *pFrom, DVector *pTo, char *pSprite, D_WORD wFlags);	// 0x100d9a30
int		StartBeam(HOBJECT hObject, char *pNode, DVector *pPos, char *pSprite, D_WORD wFlags);	// 0x100d9bb0
int		StartNodeBeam(HOBJECT hObject1, char *pNode1, HOBJECT hObject2, char *pNode2, char *pSprite, D_WORD wFlags);	// 0x100d9da0
int		StartNodeBeam(HOBJECT hObject1, int nNode1, HOBJECT hObject2, int nNode2, int nSprite, D_WORD wFlags);	// 0x100d9ff0: with the indices of the names
void	StopBeam(int nID);													// 0x100da110

void	AddNodeFlare(HOBJECT hObject, char *pNode, char *pSprite, float fTime);	// 0x100da1a0
void	AddPoundEffect(DVector *pPos, float fScale);						// 0x100da320
void	AddExplosion(DVector *pPos);										// 0x100da3c0
void	StartSparks(HOBJECT hObject, char *pSprite, DVector *pPos, DVector *pDir);	// 0x100da450
void	AddMuzzleFlash(DVector *pPos, DVector *pDir, char *pSprite, float fScale, float fTime);	// 0x100da570
void	AddSpriteTrail(CBaseClass *pObject, DVector *pVec, char *pSprite, float fVal);	// 0x100da6b0

// A sprite on a node of a model. It turns.
void	AddNodeSprite(CBaseClass *pObject, DVector *pSpin, char *pNode, char *pSprite, float fScale, float fAlpha);	// 0x100da800
void	AddSpinSprite(CBaseClass *pObject, DVector *pSpin, char *pSprite);				// 0x100daa00
void	AddBurst(DVector *pPos, char *pSprite, float fVal, DBYTE nVal);					// 0x100dab00

#endif  // __SPRITEEFFECTS_H__
