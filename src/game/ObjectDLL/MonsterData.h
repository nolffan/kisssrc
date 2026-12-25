// MonsterData.h -- what the files of the monsters have in common. (The names are ours, but
// the names of the numbers are in external_data.txt.)
//
// object.lto. All the functions are inline.

#ifndef __MONSTERDATA_H__
#define __MONSTERDATA_H__

#include <math.h>
#include "BaseMonster.h"
#include "CacheList.h"
#include "CharMgr.h"
#include "DeadList.h"
#include "ExternalData.h"
#include "Gibs.h"
#include "ModelMgr.h"
#include "MonsterAnims.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "Trace.h"

#define FRICTION			5.0f

extern DeadList	g_DeadList;				// 0x10156ed8
extern int		g_Unknown1015b4f0;		// 0 to 4: the realm of the level (water, earth, air, fire, night)

// The numbers of one type of monster. The size is 0x188.
struct MonsterData
{
	ExternalFloat	m_MaxHealth;			// +0x000
	ExternalFloat	m_DamageToGib;
	ExternalFloat	m_SightRange;			// +0x010
	ExternalFloat	m_InfraVision;
	ExternalFloat	m_FieldOfView;			// +0x020
	ExternalFloat	m_YawRate;
	ExternalFloat	m_InnerZone;			// +0x030
	ExternalFloat	m_MiddleZone;
	ExternalFloat	m_OuterZone;			// +0x040
	ExternalFloat	m_RunSpeed;
	ExternalFloat	m_WalkSpeed;			// +0x050
	ExternalFloat	m_AirResistance;
	ExternalFloat	m_WaterResistance;		// +0x060
	ExternalFloat	m_EarthResistance;
	ExternalFloat	m_FireResistance;		// +0x070
	ExternalFloat	m_PainChance;
	ExternalFloat	m_MinPainTime;			// +0x080
	ExternalFloat	m_DropItemType;
	ExternalFloat	m_DropItemChance;		// +0x090
	ExternalFloat	m_DropItemCount;
	ExternalFloat	m_MeleeDamage;			// +0x0a0
	ExternalFloat	m_RangedDamage;
	ExternalFloat	m_MinFireTime;			// +0x0b0
	ExternalFloat	m_MaxFireTime;
	ExternalFloat	m_PointValue;			// +0x0c0
	ExternalFloat	m_DiscSpeed;			// +0x0c8
	ExternalFloat	m_DiscTurnRate;			// +0x0d0
	ExternalFloat	m_Unknown0d8;
	ExternalFloat	m_Unknown0e0;
	ExternalFloat	m_Unknown0e8;
	ExternalFloat	m_Unknown0f0;
	ExternalFloat	m_Unknown0f8;
	ExternalFloat	m_Unknown100;
	ExternalFloat	m_Unknown108;
	ExternalFloat	m_MinMunchTime;			// +0x110
	ExternalFloat	m_MaxMunchTime;			// +0x118
	ExternalFloat	m_MinJumpTime;			// +0x120
	ExternalFloat	m_MaxJumpTime;			// +0x128
	ExternalFloat	m_FireballSpeed;		// +0x130
	ExternalFloat	m_GubWait;				// +0x138
	ExternalFloat	m_GibHealth;			// +0x140
	ExternalFloat	m_AimLagTime;			// +0x148
	ExternalFloat	m_EndAttackChance;		// +0x150
	ExternalFloat	m_ChargeMultiplier;		// +0x158
	ExternalFloat	m_MinChargeTime;		// +0x160
	ExternalFloat	m_MaxChargeTime;		// +0x168
	ExternalFloat	m_ChargeChance;			// +0x170
	ExternalFloat	m_PinSpeed;				// +0x178
	ExternalFloat	m_PinRadius;
};

// Gives the numbers to a monster.
#define SET_MONSTERDATA(data) \
	m_fMaxHealth = data.m_MaxHealth; \
	m_fHealth = data.m_MaxHealth; \
	m_fGibDamage = data.m_DamageToGib; \
	m_fSightRange = data.m_SightRange; \
	m_fSightLight = data.m_InfraVision; \
	m_fSightCos = data.m_FieldOfView; \
	m_vTurnRate.y = data.m_YawRate; \
	m_fMeleeRange = data.m_InnerZone; \
	m_Unknown1e8 = data.m_MiddleZone; \
	m_fMaxRange = data.m_OuterZone; \
	m_fRunSpeed = data.m_RunSpeed; \
	m_fWalkSpeed = data.m_WalkSpeed; \
	m_fDamageScale08 = data.m_AirResistance; \
	m_fDamageScale02 = data.m_WaterResistance; \
	m_fDamageScale04 = data.m_EarthResistance; \
	m_fDamageScale10 = data.m_FireResistance; \
	m_nPainChance = (int)data.m_PainChance; \
	m_fPainInterval = data.m_MinPainTime; \
	m_nDropItem = (int)data.m_DropItemType; \
	m_fDropChance = data.m_DropItemChance; \
	m_nDropCount = (int)data.m_DropItemCount; \
	m_nScore = (int)data.m_PointValue; \
	m_fBodyHealth = data.m_GibHealth;

// The end of the constructor and of the destructor of each monster.
#define DELETE_MONSTERSCRIPT() \
	if(m_pScript) \
	{ \
		delete m_pScript; \
		m_pScript = 0; \
	} \
	if(g_pCharMgr) \
		g_pCharMgr->Remove(m_hObject, 1);

#define CACHE_SOUNDS(sounds) \
	{ \
		for(int i=0; i < (int)(sizeof(sounds)/sizeof(sounds[0])); i++) \
			g_CacheList.Add(FT_SOUND, sounds[i]); \
	}

#define CACHE_SKINS(skins) \
	{ \
		for(int i=0; i < (int)(sizeof(skins)/sizeof(skins[0])); i++) \
			g_CacheList.Add(FT_TEXTURE, skins[i]); \
	}

#define CACHE_MODELS(models) \
	{ \
		for(int i=0; i < (int)(sizeof(models)/sizeof(models[0])); i++) \
			g_CacheList.Add(FT_MODEL, models[i]); \
	}

#define CACHE_SPRITES(sprites) \
	{ \
		for(int i=0; i < (int)(sizeof(sprites)/sizeof(sprites[0])); i++) \
			g_CacheList.Add(FT_SPRITE, sprites[i]); \
	}

static inline void AddKillScore(HOBJECT hPlayer, int nScore)
{
	CPlayerObj *pPlayer = CPlayerObj::Get(hPlayer);
	if(pPlayer)
		pPlayer->AddKillScore(nScore);
}

// Moves on the ground to the goal with this speed. While bStop is true, the friction stops the monster.
#define GROUND_MOVEMENT(fRun, bStop) \
	{ \
		m_Goal.UpdateDirInline(m_vPos); \
		if(m_Goal.GetDist() < m_Goal.GetRadius()) \
		{ \
			AIPrintf(this, "  Reached Goal"); \
			AIPrintf(this, "    m_Goal.GetDistance = %.2f", m_Goal.m_fDist); \
			AIPrintf(this, "    m_fReachedGoalDist = %.2f", m_Goal.m_fRadius); \
			GoalReached(); \
		} \
		DVector vOld, vVel, vMove; \
		g_pPhysicsLT->GetVelocity(m_hObject, &vOld); \
		vVel = vOld; \
		if(bStop) \
			AccelerateTo(DVector(0.0f, 0.0f, 0.0f), 0.0f, &vVel, FRICTION, m_fMoveInterval); \
		else if(m_Goal.m_nType != MOVEGOAL_TEMP) \
		{ \
			VEC_MULSCALAR(vMove, m_vForward, fRun); \
			AccelerateTo(vMove, fRun, &vVel, FRICTION, m_fMoveInterval); \
		} \
		else \
		{ \
			VEC_MULSCALAR(vMove, m_Goal.GetDir(), fRun); \
			AccelerateTo(vMove, fRun, &vVel, FRICTION, m_fMoveInterval); \
		} \
		vVel.y = vOld.y; \
		m_Stuck.SetVel(m_hObject, &vVel); \
	}

// Without a goal, the friction stops the monster.
#define SLOW_DOWN() \
	{ \
		AIPrintf(this, "  HasGoal == DFALSE"); \
		DVector vOld, vVel; \
		g_pPhysicsLT->GetVelocity(m_hObject, &vOld); \
		vVel = vOld; \
		AccelerateTo(DVector(0.0f, 0.0f, 0.0f), 0.0f, &vVel, FRICTION, m_fMoveInterval); \
		vVel.y = vOld.y; \
		m_Stuck.SetVel(m_hObject, &vVel); \
	}

// A random velocity for a part of the body, up and to the side.
#define GET_GIBVEL(vGibVel, vVel) \
	{ \
		vGibVel.x = Random(0.0f, 2.0f) - 1.0f; \
		vGibVel.y = Random(0.0f, 2.0f) - 1.0f; \
		if(vGibVel.y < 0.0f) \
			vGibVel.y = -vGibVel.y; \
		vGibVel.z = Random(0.0f, 2.0f) - 1.0f; \
		vGibVel.x *= Random(100.0f, 600.0f); \
		vGibVel.y *= Random(100.0f, 600.0f); \
		vGibVel.z *= Random(100.0f, 600.0f); \
		VEC_ADD(vGibVel, vVel, vGibVel); \
	}

// Gives a part of the body the size of its model.
#define SET_GIBDIMS(hGib) \
	if(hGib) \
	{ \
		DVector vGibMin, vGibMax; \
		g_pServerDE->GetModelAnimUserDims(hGib, &vGibMin, &vGibMax, g_pServerDE->GetModelAnimation(hGib)); \
		g_pPhysicsLT->SetObjectDims(hGib, &vGibMin, &vGibMax, 0); \
	}

// Throws three parts of the body.
#define THROW_GIBS(pDamage) \
	CBaseMonster::Gib(pDamage); \
	if(!g_nGibs) \
		return; \
	DVector vVel, vPos, vMin, vMax, vGibVel; \
	g_pServerDE->GetVelocity(m_hObject, &vVel); \
	g_pServerDE->GetObjectPos(m_hObject, &vPos); \
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax); \
	GET_GIBVEL(vGibVel, vVel) \
	Rotation rRot; \
	HOBJECT hGib = AddGibModel(s_GibModels[0], s_GibSkins[0], m_hObject, &vPos, &vGibVel, &rRot, 1.0f, 1, 5.0f, 1, true); \
	SET_GIBDIMS(hGib) \
	GET_GIBVEL(vGibVel, vVel) \
	hGib = AddGibModel(s_GibModels[1], s_GibSkins[1], m_hObject, &vPos, &vGibVel, &rRot, 1.0f, 1, 5.0f, 1, true); \
	SET_GIBDIMS(hGib) \
	GET_GIBVEL(vGibVel, vVel) \
	hGib = AddGibModel(s_GibModels[2], s_GibSkins[2], m_hObject, &vPos, &vGibVel, &rRot, 1.0f, 1, 5.0f, 1, true); \
	SET_GIBDIMS(hGib)

// Breaks the body and removes the monster. (0x10079cf0: six monsters use it.)
#define GIB_MONSTER(pDamage) \
	DVector vPos, vMin, vMax; \
	AddKillScore(pDamage->m_hAttacker, m_nScore); \
	g_pServerDE->GetObjectPos(m_hObject, &vPos); \
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax); \
	AddGibEffect(&vPos, &vMin, &vMax, 1.0f); \
	g_DeadList.Remove(m_hObject); \
	g_pServerDE->RemoveObject(m_hObject); \
	PlaySplatterSound(); \
	if(g_nGibs > 0) \
		BreakBody(m_hObject, m_pGibInfo, pDamage, g_nGibs, m_nBlood);

// Plays one of the sounds, first to last.
static inline void PlayRandomSound(char **ppSounds, int nFirst, int nLast, DVector *pPos, int nRadius, DBYTE nVolume)
{
	SoundInfo sound;
	char *pName = ppSounds[RandomInt(nFirst, nLast)];
	sound.PlayVolume(pName, pPos, 0, nRadius, nVolume, 0);
}

static inline void PlayRandomSound3D(char **ppSounds, int nFirst, int nLast, DVector *pPos, int nRadius)
{
	SoundInfo sound;
	char *pName = ppSounds[RandomInt(nFirst, nLast)];
	sound.Play3D(pName, pPos, 0, nRadius, 0);
}

// Loads the files of a table. A null pointer is the end of the table.
static inline void CacheTable(int nType, char **ppNames)
{
	while(ppNames)
	{
		if(!*ppNames)
			break;
		g_CacheList.Add(nType, *ppNames);
		ppNames++;
	}
}

#endif  // __MONSTERDATA_H__
