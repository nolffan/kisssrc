// Spawner.cpp -- CSpawner, a machine that makes monsters, and CSpawnerTop, its top.
//
// object.lto 0x1009a380 to 0x1009c980.

#include <math.h>
#include "BossCommon.h"
#include "CacheList.h"
#include "CharMgr.h"
#include "ExternalData.h"
#include "IndexFile.h"
#include "MonsterProps.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectGroup.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "Spawner.h"
#include "../Shared/MsgIds.h"

#define SPAWNER_CLIPTO		0x6003
#define SPAWNER_HEALTH		250.0f
#define SPAWNER_BEAMFLAGS	0x449
#define SPAWNER_RAD(a)		((a) * 0.0174532924f)
#define NUM_SPAWNERNODES	4

#define MODEL_BASE			"models/creatures/SpawnerBase.abc"
#define MODEL_TOP			"models/creatures/SpawnerTop.abc"
#define SKIN_SPAWNER		"skins/creatures/spawner.dtx"
#define SND_SPAWN			"sounds/environment/spawner/spawn.wav"
#define SND_DEATH			"sounds/environment/spawner/spawndeath.wav"

// A beam between nodes of two models, with the indices of their names.
void	StartIndexBeam(HOBJECT hObject1, int nNode1, HOBJECT hObject2, int nNode2, int nSprite, DDWORD dwFlags);	// 0x100d9ff0

// Tells if a line between the two objects is free.
bool	CanObjectSee(HOBJECT hFrom, HOBJECT hTo);		// 0x100f88f0

struct SpawnerNode
{
	char		*m_pName;
	DBYTE		m_nIndex;		// in the file of the node names
};

static SpawnerNode	s_TopNodes[NUM_SPAWNERNODES] =		// 0x10139738
{
	{"#Top1", 0}, {"#Top2", 0}, {"#Top3", 0}, {"#Top4", 0}
};

static SpawnerNode	s_BaseNodes[NUM_SPAWNERNODES] =	// 0x10139758
{
	{"#Base1", 0}, {"#Base2", 0}, {"#Base3", 0}, {"#Base4", 0}
};

static char	*s_SparkSounds[] =							// 0x10139778
{
	"sounds/environment/spawner/spawnspark1.wav",
	"sounds/environment/spawner/spawnspark2.wav",
	"sounds/environment/spawner/spawnspark3.wav"
};

static char	*s_PainSounds[] =							// 0x10139784
{
	"sounds/environment/spawner/spawnpain1.wav",
	"sounds/environment/spawner/spawnpain2.wav"
};

struct SpawnerHealth
{
	char		*m_pClass;
	float		m_fHealth;
};

static SpawnerHealth	s_Health[] =					// 0x10139790
{
	{"CHeadless", SPAWNER_HEALTH},
	{"CStump", SPAWNER_HEALTH},
	{"CBallBuster", SPAWNER_HEALTH},
	{"CFatLady", SPAWNER_HEALTH},
	{"CGasBag", SPAWNER_HEALTH},
	{"CRotSack", SPAWNER_HEALTH},
	{"CLarva", SPAWNER_HEALTH},
	{"CUnipsycho", SPAWNER_HEALTH},
	{"CArachniclown", SPAWNER_HEALTH},
	{"CBladeMaster", SPAWNER_HEALTH},
	{"CStrutterFire", SPAWNER_HEALTH},
	{"CStrutterIce", SPAWNER_HEALTH},
	{"CMeanieBeanie", SPAWNER_HEALTH},
	{"CFatLady", SPAWNER_HEALTH},
	{0, 0.0f}
};

// Retail uses only this number of items to find the health.
#define NUM_SPAWNERHEALTH	10


BEGIN_CLASS(CSpawnerTop)
END_CLASS_DEFAULT_FLAGS(CSpawnerTop, CBaseClass, NULL, NULL, CF_HIDDEN)

BEGIN_CLASS(CSpawner)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 56.0f, 85.0f, 56.0f, PF_HIDDEN | PF_DIMS)
	ADD_REALPROP_FLAG(AwakenRadius, 2048.0f, 0)
	ADD_BOOLPROP_FLAG(CanAttack, 0, 0)
	ADD_BOOLPROP_FLAG(SeePlayerToActivate, 0, 0)
END_CLASS_DEFAULT_FLAGS(CSpawner, CMonsterSpawner, NULL, NULL, 0)


CSpawnerTop::~CSpawnerTop()
{
	if(m_hSpawner)
		g_pServerDE->RemoveObject(m_hSpawner);
}


static DamageBar	s_DamageBar(1, SPAWNER_HEALTH, "Spawner", 2.0f);		// 0x10158908


IMPLEMENT_CREATE(CSpawnerTop)			// 0x1009a720
IMPLEMENT_FROMHANDLE(CSpawner)			// 0x1009a770


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::CSpawner   [0x1009a7f0]
// ----------------------------------------------------------------------- //

CSpawner::CSpawner(DBYTE nType) : CMonsterSpawner(nType)
{
	m_fMaxHealth = SPAWNER_HEALTH;
	m_fHealth = SPAWNER_HEALTH;
	m_nState = SPAWNERSTATE_DORMANT;
	m_fWobbleAngle = 0.0f;
	m_fWobble = 0.0f;
	m_fTime = 0.0f;
	m_fNextSpark = 0.0f;
	m_fNextThink = 0.0f;
	m_fNextSpawn = 0.0f;
	m_nSprite = g_pSpriteIndices->FindName(SPR_LIGHTNING);
	m_bPain = false;
}


CSpawner::~CSpawner()		// 0x1009a900
{
	if(m_hTop)
		g_pServerDE->RemoveObject(m_hTop);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::PreCreate   [0x1009a990]
// ----------------------------------------------------------------------- //

void CSpawner::PreCreate(ObjectCreate *pCreate, int nType)
{
	int i;

	CMonsterSpawner::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename(MODEL_BASE);
		pCreate->SetSkinName(SKIN_SPAWNER);
		*pCreate->m_pFlags = 0x10a2009;
	}

	if(nType == 1)
	{
		PropReader props;
		props.GetFloat(&m_fAwakenRadius, "AwakenRadius");
		props.GetByte(&m_bCanAttack, "CanAttack");
		props.GetByte(&m_bSeePlayer, "SeePlayerToActivate");
		SetMaxHealth();
		s_DamageBar.m_fMax = m_fMaxHealth;
	}

	s_BaseNodes[0].m_nIndex = g_pNodeIndices->FindName(s_BaseNodes[0].m_pName);
	s_BaseNodes[1].m_nIndex = g_pNodeIndices->FindName(s_BaseNodes[1].m_pName);
	s_BaseNodes[2].m_nIndex = g_pNodeIndices->FindName(s_BaseNodes[2].m_pName);
	s_BaseNodes[3].m_nIndex = g_pNodeIndices->FindName(s_BaseNodes[3].m_pName);
	s_TopNodes[0].m_nIndex = g_pNodeIndices->FindName(s_TopNodes[0].m_pName);
	s_TopNodes[1].m_nIndex = g_pNodeIndices->FindName(s_TopNodes[1].m_pName);
	s_TopNodes[2].m_nIndex = g_pNodeIndices->FindName(s_TopNodes[2].m_pName);
	s_TopNodes[3].m_nIndex = g_pNodeIndices->FindName(s_TopNodes[3].m_pName);

	g_CacheList.Add(FT_SOUND, SND_SPAWN);
	g_CacheList.Add(FT_SOUND, SND_DEATH);
	for(i=0; i < 3; i++)
		g_CacheList.Add(FT_SOUND, s_SparkSounds[i]);
	for(i=0; i < 2; i++)
		g_CacheList.Add(FT_SOUND, s_PainSounds[i]);
	g_CacheList.Add(FT_SPRITE, SPR_LIGHTNING);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::InitialUpdate   [0x1009ad40]
// ----------------------------------------------------------------------- //

void CSpawner::InitialUpdate(int nType)
{
	CMonsterSpawner::InitialUpdate(nType);

	if(nType != 3)
	{
		DVector vMin, vMax;
		HMODELANIM hAnim;

		g_nMonsters++;
		g_pServerDE->SetObjectUserFlags2(m_hObject, 0x48000000);
		hAnim = g_pServerDE->GetAnimIndex(m_hObject, "Dormant");
		g_pServerDE->SetModelAnimation(m_hObject, hAnim);
		g_pServerDE->GetModelAnimUserDims(m_hObject, &vMin, &vMax, g_pServerDE->GetModelAnimation(m_hObject));
		vMax.y = 1.0f;
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		g_pPhysicsLT->SetClipToFlags(m_hObject, SPAWNER_CLIPTO);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);
		g_pServerDE->GetObjectPos(m_hObject, &m_vBasePos);

		ObjectCreate create;
		create.m_pStruct->m_ObjectType = OT_MODEL;
		create.SetFilename(MODEL_TOP);
		create.SetSkinName(SKIN_SPAWNER);
		*create.m_pFlags = 0x10a2089;
		DVector vPos;
		VEC_SET(vPos, m_vBasePos.x, m_vBasePos.y + (vMax.y + vMax.y), m_vBasePos.z);
		VEC_COPY(*create.m_pPos, vPos);

		CSpawnerTop *pTop = CSpawnerTop::Create(&create);
		if(pTop)
		{
			pTop->m_hSpawner.Set(m_hObject);
			m_hTop.Set(pTop->m_hObject);
			hAnim = g_pServerDE->GetAnimIndex(m_hTop, "Dormant");
			g_pServerDE->SetModelAnimation(m_hTop, hAnim);
			g_pServerDE->GetModelAnimUserDims(m_hTop, &vMin, &vMax, g_pServerDE->GetModelAnimation(m_hObject));
			vMin.y = -8.0f;
			g_pPhysicsLT->SetObjectDims(m_hTop, &vMin, &vMax, 0);
			g_pPhysicsLT->SetClipToFlags(m_hTop, SPAWNER_CLIPTO);
			g_pPhysicsLT->SetClipFlags(m_hTop, 2);
			g_pServerDE->SetObjectUserFlags2(pTop->m_hObject, 0x48000000);
		}

		m_fTime = g_pServerDE->GetTime();
		g_pServerDE->SetNextUpdate(m_hObject, 0.25f);
		m_fNextThink = m_fTime + 0.1f;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::Update   [0x1009b060]
// ----------------------------------------------------------------------- //

void CSpawner::Update()
{
	if(m_bRemove == 1 || !m_hTop)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	m_fTime = g_pServerDE->GetTime();

	if(m_fTime >= m_fNextThink)
	{
		switch(m_nState)
		{
			case SPAWNERSTATE_DORMANT:
				UpdateDormant();
				break;
			case SPAWNERSTATE_AWAKEN:
				UpdateAwaken();
				break;
			case SPAWNERSTATE_ACTIVE:
				UpdateActive();
				break;
			case SPAWNERSTATE_DYING:
				UpdateDying();
				break;
		}
	}

	if(m_bPain == 1 && m_fTime >= m_fPainEnd)
	{
		HMODELANIM hAnim = g_pServerDE->GetAnimIndex(m_hObject, "Active");
		if(hAnim != (HMODELANIM)-1)
		{
			g_pServerDE->SetModelAnimation(m_hObject, hAnim);
			hAnim = g_pServerDE->GetAnimIndex(m_hTop, "Active");
			if(hAnim != (HMODELANIM)-1)
				g_pServerDE->SetModelAnimation(m_hTop, hAnim);
		}
		g_pServerDE->SetModelLooping(m_hObject, DTRUE);
		g_pServerDE->SetModelLooping(m_hTop, DTRUE);
		m_bPain = false;
	}

	switch(m_nState)
	{
		case SPAWNERSTATE_DORMANT:
			g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
			break;

		case SPAWNERSTATE_AWAKEN:
		case SPAWNERSTATE_ACTIVE:
		{
			float fDiff = m_fTime - m_fLastTime;
			if(m_fSpin < 4.712389f)
				m_fSpin += fDiff * 4.712389f;
			if(m_fSpin > 4.712389f)
				m_fSpin = 4.712389f;
			SpinTop(fDiff);

			m_fWobbleAngle = (float)sin((g_pServerDE->GetTime() - m_fWobbleStart) * 12.566371f) * m_fWobble;
			m_fWobble -= fDiff * 0.3926991f;
			if(m_fWobble < 0.001f)
				m_fWobble = 0.001f;
			WobbleTop(fDiff);
			g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
		}
		break;

		case SPAWNERSTATE_DYING:
		{
			float fDiff = m_fTime - m_fLastTime;
			if(m_fSpin > 0.0f)
				m_fSpin -= fDiff * 12.566371f;
			if(m_fSpin < 0.0f)
				m_fSpin = 0.0f;
			SpinTop(fDiff);
			g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
		}
		break;

		default:
			g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
			break;
	}

	m_fLastTime = m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::Unknown20   [0x1009b370]
//	NOTE:		The test for the dormant state has no effect in retail: a hit
//				does not awaken the spawner.
// ----------------------------------------------------------------------- //

void CSpawner::Unknown20(DamageInfo *pDamage)
{
	if(m_nState == SPAWNERSTATE_ACTIVE || m_nState == SPAWNERSTATE_AWAKEN)
	{
		m_fHealth -= pDamage->m_fDamage;
		if(m_fHealth <= 0.0f)
			Die(pDamage);
		else
		{
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
			SoundInfo sound;
			sound.Play3D(s_PainSounds[RandomInt(0, 1)], &m_vBasePos, 0, SOUNDRADIUS_LARGE, 0);
		}

		if(m_nState == SPAWNERSTATE_ACTIVE)
		{
			HMODELANIM hAnim = g_pServerDE->GetAnimIndex(m_hObject, "Pain");
			if(hAnim != (HMODELANIM)-1)
			{
				g_pServerDE->SetModelAnimation(m_hObject, hAnim);
				m_bPain = true;
				m_fPainEnd = m_fTime + 0.8f;
				hAnim = g_pServerDE->GetAnimIndex(m_hTop, "Pain");
				if(hAnim != (HMODELANIM)-1)
					g_pServerDE->SetModelAnimation(m_hTop, hAnim);
			}
			g_pServerDE->SetModelLooping(m_hObject, DFALSE);
			g_pServerDE->SetModelLooping(m_hTop, DFALSE);
		}
		else if(m_nState == SPAWNERSTATE_DORMANT)
		{
			Awaken(pDamage->m_hAttacker);
			m_fNextThink = m_fTime + 0.01f;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::Die   [0x1009b500]
// ----------------------------------------------------------------------- //

void CSpawner::Die(DamageInfo *pDamage)
{
	DDWORD dwFlags = g_pServerDE->GetObjectUserFlags(m_hObject);
	g_pServerDE->SetObjectUserFlags2(m_hObject, dwFlags & ~0x48000000);
	m_nState = SPAWNERSTATE_DYING;
	g_pServerDE->SetModelLooping(m_hObject, DFALSE);
	g_pServerDE->SetModelLooping(m_hTop, DFALSE);
	dwFlags = g_pServerDE->GetObjectFlags(m_hTop);
	g_pServerDE->SetObjectFlags(m_hTop, dwFlags | FLAG_GRAVITY);
	g_pPhysicsLT->SetClipFlags(m_hTop, 0);
	g_pPhysicsLT->SetClipToFlags(m_hTop, 0x2001);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0x2000);
	g_pPhysicsLT->SetClipToFlags(m_hObject, 1);

	HMODELANIM hAnim = g_pServerDE->GetAnimIndex(m_hObject, "Death");
	if(hAnim != (HMODELANIM)-1)
		g_pServerDE->SetModelAnimation(m_hObject, hAnim);
	else
		m_nState = SPAWNERSTATE_DEAD;
	hAnim = g_pServerDE->GetAnimIndex(m_hTop, "Death");
	g_pServerDE->SetModelAnimation(m_hTop, hAnim);
	m_bPain = false;

	ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
	HideDamageBar(&m_hObject);

	SoundInfo sound;
	sound.Play3D(SND_DEATH, &m_vBasePos, 0, SOUNDRADIUS_LARGE, 0);

	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
	if(pGroup)
		pGroup->AddDead();
	g_nMonstersKilled++;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::UpdateDormant   [0x1009b6f0]
// ----------------------------------------------------------------------- //

void CSpawner::UpdateDormant()
{
	g_pServerDE->GetObjectPos(m_hObject, &m_vBasePos);

	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	while(true)
	{
		if(!hPlayer)
		{
			m_fNextThink = m_fTime + 0.1f;
			return;
		}

		DVector vPos;
		g_pServerDE->GetObjectPos(hPlayer, &vPos);
		DVector vDiff;
		VEC_SUB(vDiff, vPos, m_vBasePos);
		if(VEC_MAG(vDiff) < m_fAwakenRadius)
		{
			CPlayerObj *pPlayer = CPlayerObj::Get(hPlayer);
			if(pPlayer && !pPlayer->m_Unknown140)
			{
				if(m_bSeePlayer != 1 || CanObjectSee(m_hObject, hPlayer))
					break;
			}
		}

		hPlayer = g_pCharMgr->GetNext(0);
	}

	Awaken(hPlayer);
	m_fNextThink = m_fTime + 0.01f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::UpdateAwaken   [0x1009b810]
// ----------------------------------------------------------------------- //

void CSpawner::UpdateAwaken()
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hTop, &vPos);

	if(vPos.y >= m_fTopHeight || g_pServerDE->GetTime() >= m_fAwakenEnd)
	{
		g_pPhysicsLT->SetAcceleration(m_hTop, &g_vZero);
		g_pPhysicsLT->SetVelocity(m_hTop, &g_vZero);
		m_nState = SPAWNERSTATE_ACTIVE;
		m_fNextSpark = Random(0.05f, 1.0f) + m_fTime;
		m_fNextSpawn = m_fTime;
		m_fNextThink = m_fTime + 0.1f;
		return;
	}

	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_hTop, &vVel);
	vVel.y += (m_fTime - m_fLastTime) * 350.0f;
	g_pPhysicsLT->SetVelocity(m_hTop, &vVel);
	m_fNextThink = m_fTime + 0.001f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::UpdateActive   [0x1009b930]
// ----------------------------------------------------------------------- //

void CSpawner::UpdateActive()
{
	if(m_fTime >= m_fNextSpark)
	{
		MakeSpark();
		m_fNextSpark = Random(0.05f, 0.5f) + m_fTime;
	}

	if(m_fTime >= m_fNextSpawn)
	{
		CheckActivator();
		if(CanSpawn() == true)
		{
			SpawnMonster();
			m_fNextSpawn = Random(m_fMinTime, m_fMaxTime) + m_fTime;
		}
	}

	m_fNextThink = m_fTime + 0.1f;
}


void CSpawner::UpdateDying()
{
	m_fNextThink = m_fTime + 0.1f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::Awaken   [0x1009b9f0]
// ----------------------------------------------------------------------- //

void CSpawner::Awaken(HOBJECT hActivator)
{
	m_nState = SPAWNERSTATE_AWAKEN;
	m_hActivator = hActivator;

	HMODELANIM hAnim;
	hAnim = g_pServerDE->GetAnimIndex(m_hObject, "Awaken");
	g_pServerDE->SetModelAnimation(m_hObject, hAnim);
	g_pServerDE->SetModelLooping(m_hObject, DFALSE);
	hAnim = g_pServerDE->GetAnimIndex(m_hTop, "Awaken");
	g_pServerDE->SetModelAnimation(m_hTop, hAnim);
	g_pServerDE->SetModelLooping(m_hTop, DFALSE);

	VEC_COPY(m_vSpawnPos, m_vBasePos);
	m_fTopHeight = m_vBasePos.y + 128.0f;
	m_vSpawnPos.y = m_vBasePos.y + 64.0f;
	m_fAwakenEnd = g_pServerDE->GetTime() + 3.0f;
	m_fSpin = 0.0f;

	DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hTop);
	g_pServerDE->SetObjectFlags(m_hTop, dwFlags & ~FLAG_GRAVITY);

	DVector vVel, vAccel;
	VEC_SET(vVel, 0.0f, 10.0f, 0.0f);
	g_pPhysicsLT->SetVelocity(m_hTop, &vVel);
	VEC_SET(vAccel, 0.0f, 1750.0f, 0.0f);
	g_pPhysicsLT->SetAcceleration(m_hTop, &vAccel);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::MakeSpark   [0x1009bb70]
//	PURPOSE:	Makes a beam from the base to a node of the top.
// ----------------------------------------------------------------------- //

void CSpawner::MakeSpark()
{
	DVector vPos;
	DRotation rRot;

	int nTop = RandomInt(0, 3);
	g_pServerDE->GetModelNodeTransform(m_hTop, s_TopNodes[nTop].m_pName, &vPos, &rRot);
	int nBase = FindNearBase(&vPos);
	if(nBase != -1)
	{
		StartIndexBeam(m_hObject, s_BaseNodes[nBase].m_nIndex, m_hTop, s_TopNodes[nTop].m_nIndex, m_nSprite, 0x247);
		SoundInfo sound;
		sound.Play3D(s_SparkSounds[RandomInt(0, 2)], &vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


int CSpawner::FindNearBase(DVector *pPos)		// 0x1009bc30
{
	float fNearest = 9999.0f;
	int nNearest = -1;

	for(int i=0; i < NUM_SPAWNERNODES; i++)
	{
		DVector vPos;
		DRotation rRot;
		g_pServerDE->GetModelNodeTransform(m_hObject, s_BaseNodes[i].m_pName, &vPos, &rRot);
		VEC_SUB(vPos, vPos, *pPos);
		float fDist = VEC_MAG(vPos);
		if(fDist < fNearest)
		{
			fNearest = fDist;
			nNearest = i;
		}
	}

	return nNearest;
}


void CSpawner::SpinTop(float fTime)		// 0x1009bce0
{
	Rotation rRot;
	DVector vUp, vRight, vForward;
	g_pServerDE->GetObjectRotation(m_hTop, &rRot);
	g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);
	rRot.RotateAroundAxis(&vUp, fTime * m_fSpin);
	g_pServerDE->SetObjectRotation(m_hTop, &rRot);
}


void CSpawner::WobbleTop(float fTime)		// 0x1009bd80
{
	if(m_fWobble > 0.001f)
	{
		Rotation rRot;
		DVector vUp, vRight, vForward;
		g_pServerDE->GetObjectRotation(m_hTop, &rRot);
		float fYaw = rRot.GetYaw();
		rRot.SetAxis(&m_vWobbleAxis, m_fWobbleAngle);
		g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);
		rRot.RotateAroundAxis(&vUp, fYaw);
		g_pServerDE->SetObjectRotation(m_hTop, &rRot);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::SpawnMonster   [0x1009be60]
// ----------------------------------------------------------------------- //

void CSpawner::SpawnMonster()
{
	int i;
	for(i=0; i < NUM_SPAWNERNODES; i++)
		StartBeam(m_hTop, s_TopNodes[i].m_pName, &m_vSpawnPos, SPR_LIGHTNING, SPAWNER_BEAMFLAGS);
	for(i=0; i < NUM_SPAWNERNODES; i++)
		StartBeam(m_hObject, s_BaseNodes[i].m_pName, &m_vSpawnPos, SPR_LIGHTNING, SPAWNER_BEAMFLAGS);

	HOBJECT hObject = SpawnAt(&m_vSpawnPos);
	int nSpawned = m_nSpawned;
	m_nSpawned = 0;
	if(hObject)
	{
		InitMonster(hObject);
		if(m_bSpawnInvisible == 1)
			SetInvisible(hObject);
		SetSpawnProps(hObject, nSpawned);

		DVector vPos;
		g_pServerDE->GetObjectPos(hObject, &vPos);
		SpawnEffect(&vPos);
	}
	else
		DebugPrintf("Spawned NULL object??");
	m_nSpawned += nSpawned;

	SoundInfo sound;
	sound.Play3D(SND_SPAWN, &m_vSpawnPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CSpawner::SpawnEffect(DVector *pPos)		// 0x1009bf70
{
	ObjectMessage msg(0);
	msg.WriteObject(0);
	msg.WriteByte(0x3a);
	msg.WriteCompPos(*pPos);
	msg.SendToAll(MID_SFX);
}


void LoadSpawnerHealth()		// 0x1009bff0
{
	for(int i=0; s_Health[i].m_pClass; i++)
	{
		float fHealth;
		if(g_ExternalData.GetFloat("Spawner", s_Health[i].m_pClass, &fHealth) == true)
			s_Health[i].m_fHealth = fHealth;
		else
			s_Health[i].m_fHealth = SPAWNER_HEALTH;
	}
}


static inline int FindSpawnerHealth(char *pClass)
{
	for(int i=0; i < NUM_SPAWNERHEALTH; i++)
	{
		if(stricmp(s_Health[i].m_pClass, pClass) == 0)
			return i;
	}
	return -1;
}


void CSpawner::SetMaxHealth()		// 0x1009c040
{
	int i = FindSpawnerHealth(m_SpawnClass);
	if(i >= 0 && i < NUM_SPAWNERHEALTH)
		m_fMaxHealth = s_Health[i].m_fHealth;
	else
		m_fMaxHealth = SPAWNER_HEALTH;
	m_fHealth = m_fMaxHealth;
}


void CSpawner::Activate()		// 0x1009c0b0
{
	if(m_nState == SPAWNERSTATE_DORMANT)
	{
		CBaseSpawner::Activate();
		Awaken(m_hActivator);
	}
}


bool CSpawner::Unknown22()		// 0x1009c0f0
{
	return !(m_nState == SPAWNERSTATE_DYING || m_nState == SPAWNERSTATE_DEAD);
}


bool CSpawner::Unknown24()		// 0x1009c110
{
	return m_nState == SPAWNERSTATE_DYING || m_nState == SPAWNERSTATE_DEAD;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::SaveObject   [0x1009c130]
// ----------------------------------------------------------------------- //

void CSpawner::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CMonsterSpawner::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_nState);
	SaveFloat(hWrite, m_fHealth);
	SaveFloat(hWrite, m_fMaxHealth);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCanAttack);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSeePlayer);
	SaveFloat(hWrite, m_fAwakenRadius);
	SaveFloat(hWrite, m_fTopHeight);
	SaveFloat(hWrite, m_fAwakenEnd);
	SaveFloat(hWrite, m_fSpin);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vWobbleAxis);
	SaveFloat(hWrite, m_fWobble);
	SaveFloat(hWrite, m_fWobbleAngle);
	SaveFloat(hWrite, m_fWobbleStart);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vBasePos);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTop);
	SaveFloat(hWrite, m_fTime);
	SaveFloat(hWrite, m_fLastTime);
	SaveFloat(hWrite, m_fNextThink);
	SaveFloat(hWrite, m_fNextSpark);
	g_pServerDE->WriteToMessageByte(hWrite, m_nSprite);
	SaveFloat(hWrite, m_fPainEnd);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPain);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSpawnPos);
	SaveFloat(hWrite, m_fNextSpawn);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::LoadObject   [0x1009c340]
// ----------------------------------------------------------------------- //

void CSpawner::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CMonsterSpawner::LoadObject(hRead, dwParam);
	m_nState = g_pServerDE->ReadFromMessageByte(hRead);
	m_fHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMaxHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bCanAttack = g_pServerDE->ReadFromMessageByte(hRead);
	m_bSeePlayer = g_pServerDE->ReadFromMessageByte(hRead);
	m_fAwakenRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTopHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAwakenEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpin = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vWobbleAxis);
	m_fWobble = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fWobbleAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fWobbleStart = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vBasePos);
	LoadRef(hRead, &m_hTop);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLastTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextThink = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextSpark = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nSprite = g_pServerDE->ReadFromMessageByte(hRead);
	m_fPainEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bPain = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSpawnPos);
	m_fNextSpawn = g_pServerDE->ReadFromMessageFloat(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawnerTop::Unknown20   [0x1009c550]
//	PURPOSE:	Gives the damage to the spawner, and starts to move the top
//				from one side to the other.
// ----------------------------------------------------------------------- //

void CSpawnerTop::Unknown20(DamageInfo *pDamage)
{
	if(m_hSpawner)
	{
		CSpawner *pSpawner = CSpawner::FromHandle(m_hSpawner.m_hObject);
		if(pSpawner)
		{
			pSpawner->Unknown20(pDamage);

			DVector vAxis;
			VEC_SET(vAxis, pDamage->m_vDir.z, 0.0f, -pDamage->m_vDir.x);
			VEC_NORM(vAxis);

			float fAngle = pDamage->m_fDamage;
			if(fAngle > 250.0f)
				fAngle = 250.0f;
			fAngle *= 0.004f;
		fAngle *= SPAWNER_RAD(67.5f);
			if(fAngle < SPAWNER_RAD(22.5f))
				fAngle = SPAWNER_RAD(22.5f);

			VEC_COPY(pSpawner->m_vWobbleAxis, vAxis);
			pSpawner->m_fWobble = fAngle;
			pSpawner->m_fWobbleStart = g_pServerDE->GetTime();
		}
	}
	else
		g_pServerDE->RemoveObject(m_hObject);
}


void CSpawnerTop::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hSpawner);
}


void CSpawnerTop::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	LoadRef(hRead, &m_hSpawner);
}


bool CSpawnerTop::Unknown22()
{
	if(m_hSpawner)
	{
		CBaseClass *pSpawner = CBaseClass::FromHandle(m_hSpawner.m_hObject);
		if(pSpawner)
			return pSpawner->Unknown22();
	}
	return false;
}


bool CSpawnerTop::Unknown24()
{
	if(!m_hSpawner)
		return true;

	CBaseClass *pSpawner = CBaseClass::FromHandle(m_hSpawner.m_hObject);
	if(pSpawner)
		return pSpawner->Unknown24();
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CSpawner::SetSpawnProps   [0x1009c740]
//	PURPOSE:	Gives the properties to the monster. The score for a monster
//				becomes smaller after the first five.
// ----------------------------------------------------------------------- //

void CSpawner::SetSpawnProps(HOBJECT hObject, int nSpawned)
{
	if(m_bUseMonsterProps)
	{
		CBaseMonster *pMonster = CBaseMonster::Get(hObject);
		if(pMonster)
		{
			CopyMonsterProps(this, pMonster);
			if(m_bInvisible == 1)
				SetInvisible(hObject);
			pMonster->m_dwFlags |= 8;

			if(nSpawned > 25)
				pMonster->m_nScore = 0;
			else if(nSpawned > 5)
			{
				nSpawned -= 5;
				int nScore = pMonster->m_nScore;
				pMonster->m_nScore = (int)ceil((1.0f - nSpawned * 0.05f) * (float)nScore);
			}
		}
	}
}
