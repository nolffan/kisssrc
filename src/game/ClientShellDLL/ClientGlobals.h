// ClientGlobals.h -- the global variables of the client that many files use.
//
// The names are ours. ClientShell.cpp has the variables.

#ifndef __CLIENTGLOBALS_H__
#define __CLIENTGLOBALS_H__

#include "GameEngine.h"
#include "IndexFile.h"
#include "TickCounter.h"

class CClientShell;
class ClientSettings;
class MusicMgr;

extern CClientShell		*g_pClientShell;		// 0x201c8de8
extern ClientSettings	*g_pSettings;			// 0x201d30e4
extern MusicMgr			*g_pMusicMgr;			// 0x201d2788

extern HLOCALOBJ		g_hNewObject;			// 0x201d91fc: what NEW_OBJECT made last

extern DVector			g_vUnitX;				// 0x201c8dc0: 1, 0, 0
extern DVector			g_vUp;					// 0x201c8dd0: 0, 1, 0
extern DVector			g_vAxisY;				// 0x201c8db0: 0, 1, 0
extern DVector			g_vAxisZ;				// 0x201c8da0: 0, 0, 1
extern DVector			g_vZero;				// 0x201c8d80
extern DVector			g_vHalf;				// 0x201c8d70: 0.5
extern DVector			g_vQuarter;				// 0x201c8d60: 0.25
extern DVector			g_vEighth;				// 0x201c8d50: 0.125
extern DVector			g_vSixteenth;			// 0x201c8d40: 0.0625
extern DVector			g_vOne;					// 0x201c8d30: 1, 1, 1

// The lists of names that the server sends as numbers. IndexFile.cpp has them.
extern IndexFile		*g_pSpriteIndices;		// 0x201d1714
extern IndexFile		*g_pSkinIndices;		// 0x201d1718
extern IndexFile		*g_pPamphletIndices;	// 0x201d171c
extern IndexFile		*g_pQuestNames;			// 0x201d1720
extern IndexFile		*g_pModelIndices;		// 0x201d1724
extern IndexFile		*g_pGibIndices;			// 0x201d1728
extern IndexFile		*g_pMessageIndices;		// 0x201d172c
extern IndexFile		*g_pTextureIndices;		// 0x201d1730
extern IndexFile		*g_pNodeIndices;		// 0x201d1734
extern IndexFile		*g_pMusicIndices;		// 0x201d1738
extern IndexFile		*g_pWorldOrder;			// 0x201d173c

// The counters of processor ticks: numbers for g_TickCounters (0x201d7118).
extern int		g_nUpdateTicks;		// 0x201c8d28
extern int		g_nClientMoveTicks;	// 0x201c8d24
extern int		g_nSFXUpdateTicks;		// 0x201c8d20
extern int		g_nSFXRemoveTicks;		// 0x201c8d1c
extern int		g_nLightFlareTicks;	// 0x201c8d18
extern int		g_nParticleTicks;		// 0x201c8d14
extern int		g_nTorchTicks;			// 0x201c8d10
extern int		g_nSpurtTicks;			// 0x201c8d0c
extern int		g_nBloodSplatTicks;	// 0x201c8d08
extern int		g_nFlowingWaterTicks;	// 0x201c8d04
extern int		g_nPolyGridTicks;		// 0x201c8d00
extern int		g_nWallDamageTicks;	// 0x201c8cfc
extern int		g_nUniPsychoTicks;		// 0x201c8cf8
extern int		g_nLightningTicks;		// 0x201c8cf4
extern int		g_nWeaponTicks;		// 0x201c8cf0
extern int		g_nPickupItemTicks;	// 0x201c8cec
extern int		g_nGalaxionTicks;		// 0x201c8ce8
extern int		g_nSphereTicks;		// 0x201c8ce4
extern int		g_nCylinderTicks;		// 0x201c8ce0
extern int		g_nGibCloudTicks;		// 0x201c8cdc
extern int		g_nTickerHeadTicks;	// 0x201c8cd8
extern int		g_nTickerShotTicks;	// 0x201c8cd4
extern int		g_nExplosionTicks;		// 0x201c8cd0
extern int		g_nPlasmaSphereTicks;	// 0x201c8ccc
extern int		g_nBarrelExplosionTicks;	// 0x201c8cc8
extern int		g_nParticleCreateTicks;	// 0x201c8cc4
extern int		g_nOldBloodTicks;		// 0x201c8cbc
extern int		g_nNewBloodTicks;		// 0x201c8cc0
extern int		g_nParticleDynamicTicks;	// 0x201c8cb8
extern int		g_nParticleEmitterTicks;	// 0x201c8cb4
extern int		g_nOldEmitterTicks;	// 0x201c8cb0
extern int		g_nMiscTicks;			// 0x201c8cac
extern int		g_nCreateTicks;		// 0x201d2f90

// Nearly each CreateObject of retail counts its ticks.
inline HLOCALOBJ CreateObject(ObjectCreateStruct *pStruct)
{
	g_TickCounters.Start(g_nCreateTicks);
	g_hNewObject = g_pClientDE->CreateObject(pStruct);
	g_TickCounters.Stop(g_nCreateTicks);
	return g_hNewObject;
}

// The flags of an object. The object is read two times, as retail does.
#define AddObjectFlags(hObject, dwNew) \
	do { \
		DDWORD dwOldFlags = g_pClientDE->GetObjectFlags(hObject); \
		g_pClientDE->SetObjectFlags(hObject, dwOldFlags | (dwNew)); \
	} while(0)

#define RemoveObjectFlags(hObject, dwNew) \
	do { \
		DDWORD dwOldFlags = g_pClientDE->GetObjectFlags(hObject); \
		g_pClientDE->SetObjectFlags(hObject, dwOldFlags & ~(dwNew)); \
	} while(0)

#endif  // __CLIENTGLOBALS_H__
