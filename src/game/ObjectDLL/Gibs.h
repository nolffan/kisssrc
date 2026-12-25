// Gibs.h -- blood, and the parts of a body. Not complete.
//
// object.lto 0x100d8670 to 0x100d9bb0. The names are ours.

#ifndef __GIBS_H__
#define __GIBS_H__

#include "cpp_server_de.h"
#include "Damage.h"

struct GibInfo;

void	AddBlood(DVector *pPos, DVector *pDir, DVector *pVel, int nBlood, DDWORD nDamageType);		// 0x100d8670
bool	RemoveLimb(HOBJECT hObject, GibInfo *pInfo, bool bDead, bool bDeadDone, DamageInfo *pDamage, int nBlood);	// 0x100d8bd0
void	RemoveLimbs(HOBJECT hObject, GibInfo *pInfo, bool bDead, bool bDeadDone, DamageInfo *pDamage, int nGibs, int nBlood);	// 0x100d90b0
void	BreakBody(HOBJECT hObject, GibInfo *pInfo, DamageInfo *pDamage, int nGibs, int nBlood);	// 0x100d92e0
void	AddGib(HOBJECT hObject, DVector *pPos, DVector *pMin, DVector *pMax, DVector *pVel, float fScale, float fTime, int nBlood, bool bUnknown);	// 0x100d9890
HOBJECT	AddGibModel(char *pModel, char *pSkin, HOBJECT hObject, DVector *pPos, DVector *pVel, DRotation *pRot,
			float fScale, int nUnknown, float fTime, int nBlood, bool bLocal);	// 0x100d9530
void	AddGibEffect(DVector *pPos, DVector *pMin, DVector *pMax, float fScale);	// 0x100d9980

#endif  // __GIBS_H__
