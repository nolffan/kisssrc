// Gibs.h -- blood, and the parts of a body.
//
// object.lto 0x100d82c0 to 0x100d9a30. The names are ours.

#ifndef __GIBS_H__
#define __GIBS_H__

#include "cpp_server_de.h"
#include "Damage.h"

class GibInfo;

extern int	g_nGibs;				// 0x1015bb94: the detail of the gibs

void	AddBlood(DVector *pPos, DVector *pDir, DVector *pVel, int nBlood, DDWORD nDamageType);		// 0x100d8670
bool	RemoveLimb(HOBJECT hObject, GibInfo *pInfo, bool bDead, bool bDeadDone, DamageInfo *pDamage, int nBlood);	// 0x100d8bd0
bool	RemoveLimbs(HOBJECT hObject, GibInfo *pInfo, bool bDead, bool bDeadDone, DamageInfo *pDamage, int nGibs, int nBlood);	// 0x100d90b0
void	BreakBody(HOBJECT hObject, GibInfo *pInfo, DamageInfo *pDamage, int nGibs, int nBlood);	// 0x100d92e0

// Makes a gib from a model. It gives NULL if only the clients have the gib.
HOBJECT	SpawnGib(char *pModel, char *pSkin, HOBJECT hObject, DVector *pPos, DVector *pVel, DRotation *pRot,
			float fScale, int nType, float fTime, int nBlood, bool bClient);		// 0x100d9530
void	CacheGibs();																// 0x100d9810
void	AddGib(HOBJECT hObject, DVector *pPos, DVector *pMin, DVector *pMax, DVector *pVel, float fScale, float fTime, int nBlood, bool bClient);	// 0x100d9890
void	AddGibEffect(DVector *pPos, DVector *pMin, DVector *pMax, float fScale);	// 0x100d9980

#endif  // __GIBS_H__
