// BaseMonster.cpp -- CBaseMonster, the base of the monsters.
//
// object.lto 0x1006d3d0 to 0x10077390. The names of the class and of the
// properties are in the retail binary, as is the debug text. The other names
// are ours.

#include <math.h>
#include "BaseMonster.h"
#include "BaseSpawner.h"
#include "CacheList.h"
#include "CharMgr.h"
#include "DeadList.h"
#include "Gibs.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PickupItem.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "../Shared/MsgIds.h"

#define DAMAGE_CRUSH		0x2000
#define FRICTION			5.0f
#define MONSTER_TYPES_1		0x6083		// the items of these monsters have a different count

bool	CheckMiscFlags(int nDifficulty, DDWORD dwFlags);	// 0x100f9000
void	HideDamageBar(HOBJECT *phObject);					// 0x100eaa10

// These make the items that a monster can drop.
pickupItem_t*	CreateDropItem11(ObjectCreate *pCreate);	// 0x100c7bb0
pickupItem_t*	CreateDropItem12(ObjectCreate *pCreate);	// 0x100c79d0
pickupItem_t*	CreateDropItem13(ObjectCreate *pCreate);	// 0x100c7db0
pickupItem_t*	CreateDropItem14(ObjectCreate *pCreate);	// 0x100c7f90

extern bool		g_Unknown101587e4;			// ServerShell::StartLevel sets it
struct Unknown10158868
{
	DBYTE		m_Unknown00[0xdf];
	bool		m_Unknowndf;
};
extern Unknown10158868	*g_pUnknown10158868;

static char	*s_HitSounds[] =				// 0x10134ec8
{
	"sounds/damage/hit1.wav",
	"sounds/damage/hit2.wav",
	"sounds/damage/hit3.wav",
	"sounds/damage/hit4.wav",
	"sounds/damage/hit5.wav"
};

static char	*s_SplatterSounds[] =			// 0x10134edc
{
	"sounds/damage/splatter1.wav",
	"sounds/damage/splatter2.wav",
	"sounds/damage/splatter3.wav"
};

static bool	s_bInvisible;					// 0x10156ef0


BEGIN_CLASS(CBaseMonster)
	ADD_STRINGPROP(StartScript, "")
	ADD_BOOLPROP(AlertGroup, 0)
	ADD_REALPROP(GroupAlertRange, 2048.0f)
	ADD_BOOLPROP(AlertNear, 1)
	ADD_REALPROP(NearAlertRange, 1024.0f)
	ADD_BOOLPROP(Deaf, 0)
	ADD_COLORPROP_FLAG(Color, 255.0f, 0.0f, 0.0f, PF_HIDDEN)
	ADD_PROP_FLAG(MiscFlags, PT_UNKNOWN9, 7.0f, 0, 0)
	ADD_BOOLPROP(Invisible, 0)
	ADD_BOOLPROP(DeafToGroupAlerts, 1)
END_CLASS_DEFAULT(CBaseMonster, CBaseAI, NULL, NULL)

DeadList	g_DeadList;						// 0x10156ed8


IMPLEMENT_GAMECLASS(CBaseMonster)		// 0x1006d910


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::CBaseMonster   [0x1006d990]
// ----------------------------------------------------------------------- //

CBaseMonster::CBaseMonster(DBYTE nType) : CBaseAI(nType)
{
	m_nState = MSTATE_HUNT;
	m_bStarting = true;
	m_fMaxHealth = 100.0f;
	m_fHealth = 100.0f;
	m_fGibDamage = 40.0f;
	m_fBodyHealth = 50.0f;
	m_fMeleeRange = 0.0f;
	m_Unknown1e8 = 128.0f;
	m_fMaxRange = 256.0f;
	m_fRunSpeed = 400.0f;
	m_fWalkSpeed = 160.0f;
	m_fAmbientMin = 5.0f;
	m_fAmbientMax = 20.0f;
	m_fAmbientTime = Random(m_fAmbientMin, m_fAmbientMax);
	m_fPainInterval = 2.0f;
	m_nPainChance = 90;
	m_fNextPain = 0.0f;
	m_hSpawner = 0;
	m_pVolume = 0;
	m_pGoalVolume = 0;
	m_pLastVolume = 0;
	m_bDeadDone = false;
	m_fDamageScale08 = 1.0f;
	m_fDamageScale02 = 1.0f;
	m_fDamageScale04 = 1.0f;
	m_fDamageScale10 = 1.0f;
	m_fDropChance = 1.0f;
	m_bStartScript = false;
	m_pScript = 0;
	m_bAlertGroup = 0;
	m_fGroupAlertRange = 2048.0f;
	m_bAlertNear = 1;
	m_fNearAlertRange = 1024.0f;
	m_StartScript[0] = 0;
	m_bDeaf = 1;
	m_Unknown27e = false;
	m_pGroup = 0;
	m_dwEnemyTypes = 0xffffffff;
	m_dwType = 0;
	m_nDropItem = 0x11;
	m_nDropCount = 10;
	m_bLoaded = false;
	m_hLoadVolume = 0;
	m_hLoadGoalVolume = 0;
	m_hLoadLastVolume = 0;
	m_nScore = 0;
	m_bJump = false;
	m_fLastDamage = 0.0f;
	m_fLastDamageEnd = 0.0f;
	m_bSeenPlayer = false;
	m_fNextLook = 0.0f;
	m_bLook = false;
	m_fLookInterval = 2.0f;
	m_Unknown2bc = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::~CBaseMonster   [0x1006dbb0]
// ----------------------------------------------------------------------- //

CBaseMonster::~CBaseMonster()
{
	g_DeadList.Remove(m_hObject);
	LeaveGroup();

	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}

	if(g_pCharMgr)
		g_pCharMgr->Remove(m_hObject, CHAR_TYPE2);
	HideDamageBar(&m_hObject);
}


// Copies a script name. Each '\', and each pair of them, becomes one '/'.
static inline void CopyScriptName(char *pDest, char *pSrc, unsigned int nLen)
{
	unsigned int i, j;
	for(i=0, j=0; i < nLen-1; i++, j++)
	{
		if(!pSrc[i])
		{
			if(i < nLen-1)
			{
				pDest[j] = 0;
				return;
			}
			break;
		}

		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}
	pDest[nLen-1] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::PreCreate   [0x1006dd50]
// ----------------------------------------------------------------------- //

void CBaseMonster::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		s_bInvisible = false;
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename("models/creatures/headless.abc");
		pCreate->SetSkinName("skins/creatures/headless.dtx");
		*pCreate->m_pFlags = 0x10f608b;
	}

	if(nType == 1 || nType == 2)
	{
		PropReader props;
		char *pName;

		props.GetString(&pName, "StartScript");
		if(pName)
		{
			if(strlen(pName) >= STARTSCRIPT_LEN)
				PrintAll("CBaseMonster::PreCreate: StartScript name is longer than %i characters.", STARTSCRIPT_LEN);
			CopyScriptName(m_StartScript, pName, STARTSCRIPT_LEN);
			if(m_StartScript[0])
				m_bStartScript = true;
			else
				m_bStartScript = false;
		}

		props.GetByte(&m_bAlertGroup, "AlertGroup");
		props.GetFloat(&m_fGroupAlertRange, "GroupAlertRange");
		props.GetByte(&m_bAlertNear, "AlertNear");
		props.GetFloat(&m_fNearAlertRange, "NearAlertRange");
		props.GetByte(&m_bDeaf, "Deaf");
		props.GetByte(&m_bDeafToGroupAlerts, "DeafToGroupAlerts");

		long nFlags = 0;
		props.GetLong(&nFlags, "MiscFlags");
		if(!CheckMiscFlags(g_nDifficulty, nFlags))
			*pCreate->m_pUnknown04 |= 2;

		props.GetByte((DBYTE*)&s_bInvisible, "Invisible");
		if(s_bInvisible == true)
		{
			*pCreate->m_pFlags |= FLAG_ENVIRONMENTMAP;
			*pCreate->m_pFlags &= ~FLAG_SHADOW;
			*pCreate->m_pFlags2 = 0x60;
			pCreate->SetEnvMapName("skins/invismap.dtx");
		}
	}

	g_CacheList.Add(FT_SOUND, "sounds/monsters/monsterland.wav");
	int i;
	for(i=0; i < sizeof(s_HitSounds)/sizeof(char*); i++)
		g_CacheList.Add(FT_SOUND, s_HitSounds[i]);
	for(i=0; i < sizeof(s_SplatterSounds)/sizeof(char*); i++)
		g_CacheList.Add(FT_SOUND, s_SplatterSounds[i]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::InitialUpdate   [0x1006e060]
// ----------------------------------------------------------------------- //

void CBaseMonster::InitialUpdate(int nType)
{
	CBaseAI::InitialUpdate(nType);

	g_pCharMgr->Add(m_hObject, CHAR_TYPE2);

	m_pScript = new ScriptState;
	if(!m_pScript)
		ConsolePrintf("Could not allocate script state for %s.", g_pServerDE->GetObjectName(m_hObject));

	if(nType == 3)
		return;

	m_pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
	g_nMonsters++;
	g_pServerDE->SetObjectUserFlags2(m_hObject, 0x48000000);

	m_fTime = g_pServerDE->GetTime();
	m_fFrameTime = g_pServerDE->GetFrameTime();
	float fNext = Random(0.0f, m_fThinkInterval) * 0.1f;
	g_pServerDE->SetNextUpdate(m_hObject, fNext);

	DRotation rRot;
	DVector vUp, vRight;
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &m_vForward);
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	ResetStuck();

	m_fTime = g_pServerDE->GetTime();
	m_fNextThink = m_fTime + m_fThinkInterval;
	m_fNextMove = m_fTime + m_fMoveInterval;
	m_fNextGround = m_fGroundInterval + m_fTime;
	m_fNextThink += Random(0.0f, m_fThinkInterval);
	m_fNextMove += Random(0.0f, m_fMoveInterval);
	m_fNextGround += Random(0.0f, m_fGroundInterval);

	SetDimsToAnim(m_hObject, &m_vMin, &m_vMax);
	m_vDims.x = DMAX(-m_vMin.x, m_vMax.x);
	m_vDims.y = DMAX(-m_vMin.y, m_vMax.y);
	m_vDims.z = DMAX(-m_vMin.z, m_vMax.z);

	DVector vPos, vMin, vMax;
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	if(g_pPhysicsLT->TestBoxInWorld(&vPos, &vMin, &vMax) == DE_NOTINWORLD)
	{
		PropReader props;
		char *pName;
		props.GetString(&pName, "Name");
		PrintAll("Monster %s is stuck in the world.", pName);
	}

	m_fReachedGoalDist = DMAX(m_vDims.x, m_vDims.z) * 3.0f;
	m_vStart = m_vPos;
	m_vStartForward = m_vForward;
	m_bStarting = true;
	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4013);
	g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	SetDifficulty(g_nDifficulty);

	if(s_bInvisible == true)
		g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 0.75f);

	m_Stuck.m_fMinDist = m_fWalkSpeed * m_Stuck.m_fMaxTime * 0.8f;
	fNext = Random(0.1f, m_fLookInterval + m_fLookInterval);
	m_bLook = false;
	m_fNextLook = g_pServerDE->GetTime() + fNext;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::LeaveGroup   [0x1006e4e0]
// ----------------------------------------------------------------------- //

void CBaseMonster::LeaveGroup()
{
	if(m_pGroup)
		m_pGroup->Remove(m_hObject);
	m_pGroup = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::SetGroup   [0x1006e570]
// ----------------------------------------------------------------------- //

void CBaseMonster::SetGroup(char *pName)
{
	if(!pName || !pName[0])
	{
		if(m_pGroup)
		{
			m_pGroup->Remove(m_hObject);
			m_pGroup = 0;
		}
		return;
	}

	if(m_GroupName[0])
		g_pObjectGroupMgr->RemoveObject(m_hObject);

	strncpy(m_GroupName, pName, GROUPNAME_LEN-1);
	m_GroupName[GROUPNAME_LEN-1] = 0;

	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
	if(!pGroup)
		pGroup = g_pObjectGroupMgr->AddGroup(m_GroupName);
	if(pGroup)
		pGroup->Add(m_hObject);
	m_pGroup = pGroup;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::AlertGroup   [0x1006e7c0]
//
//	PURPOSE:	Gives an enemy to the monsters of the group.
// ----------------------------------------------------------------------- //

void CBaseMonster::AlertGroup(HOBJECT hEnemy)
{
	if(IsAIBlind() == true || !g_pObjectGroupMgr || !m_bAlertGroup)
		return;

	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
	if(!pGroup)
		return;

	for(HOBJECT hObject=pGroup->GetFirst(); hObject; hObject=pGroup->GetNext())
	{
		if(hObject == m_hObject)
			continue;

		CBaseMonster *pMonster = CBaseMonster::FromHandle(hObject);
		if(!pMonster)
			continue;

		if(pMonster->m_nState == MSTATE_SCRIPT && pMonster->m_pScript->m_Unknown4a == true)
		{
			pGroup->m_nCur++;			// Retail does this: it ignores the next object too.
			continue;
		}

		if(!pMonster->m_hEnemy)
		{
			if(pMonster->m_bDeaf != 1 || !pMonster->m_bDeafToGroupAlerts)
			{
				DVector vPos;
				g_pServerDE->GetObjectPos(pMonster->m_hObject, &vPos);
				if(VEC_DISTSQR(vPos, m_vPos) < m_fGroupAlertRange * m_fGroupAlertRange)
					pMonster->SetEnemy(hEnemy);
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::AlertNear   [0x1006e960]
//
//	PURPOSE:	Gives an enemy to the monsters near this one.
// ----------------------------------------------------------------------- //

void CBaseMonster::AlertNear(HOBJECT hEnemy)
{
	if(IsAIBlind() == true || !g_pCharMgr || !m_bAlertNear)
		return;

	for(HOBJECT hObject=g_pCharMgr->GetFirst(CHAR_TYPE2); hObject; hObject=g_pCharMgr->GetNext(CHAR_TYPE2))
	{
		if(hObject == m_hObject)
			continue;

		CBaseMonster *pMonster = CBaseMonster::FromHandle(hObject);
		if(!pMonster)
			continue;

		if(pMonster->m_nState == MSTATE_SCRIPT && pMonster->m_pScript->m_Unknown49 == true)
		{
			g_pCharMgr->GetNext(CHAR_TYPE2);	// Retail does this: it ignores the next monster too.
			continue;
		}

		if(!pMonster->m_hEnemy && !pMonster->m_bDeaf)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(pMonster->m_hObject, &vPos);
			if(VEC_DISTSQR(vPos, m_vPos) < m_fNearAlertRange * m_fNearAlertRange)
			{
				if(pMonster->CanSeePoint(vPos, pMonster->m_hObject) != -1.0f)
					pMonster->SetEnemy(hEnemy);
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::CheckForPlayerTarget   [0x1006eac0]
// ----------------------------------------------------------------------- //

HOBJECT CBaseMonster::CheckForPlayerTarget(bool bCheckCone)
{
	if(IsAIBlind() == true)
		return 0;

	if(m_bSeenPlayer == true)
		bCheckCone = false;

	for(HOBJECT hObject=g_pCharMgr->GetFirst(CHAR_PLAYER); hObject; hObject=g_pCharMgr->GetNext(CHAR_PLAYER))
	{
		float fDist = CanSeeObject(hObject, bCheckCone);
		if(fDist <= m_fSightRange && fDist != -1.0f)
		{
			HOBJECT hPlayer = hObject;
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
			if(!pPlayer)
				return 0;

			if(!pPlayer->m_Unknown140 && pPlayer->m_nState == 1)
			{
				AlertGroup(hObject);
				AlertNear(hObject);
				SetEnemy(hObject);
				return hObject;
			}
		}
	}

	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::ResetStuck   [0x1006eb90]
// ----------------------------------------------------------------------- //

void CBaseMonster::ResetStuck()
{
	m_Stuck.Reset(&m_vPos, &m_vForward, m_fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::FindPath   [0x1006ebe0]
//
//	PURPOSE:	Sets the goal to the start of the link to the next volume.
// ----------------------------------------------------------------------- //

int CBaseMonster::FindPath(bool bNewTarget)
{
	if(m_Goal.m_nType == MOVEGOAL_NONE)
		return PATH_NOGOAL;

	CNodeVolume *pVolume;
	if(m_Goal.m_nType == MOVEGOAL_LINKEND || m_Goal.m_nType == MOVEGOAL_LINKSTART)
	{
		DVector vPos = m_Goal.m_vPos;
		pVolume = GetPointNodeVolume(&vPos);
	}
	else
		pVolume = GetObjectNodeVolume(m_hObject);
	if(pVolume)
		m_pVolume = pVolume;
	if(!m_pVolume)
		return PATH_NOSOURCE;

	if(bNewTarget == true)
		m_hPathTarget.Set(m_Goal.m_Object);
	if(!m_hPathTarget)
	{
		DVector vPos = m_Goal.m_vPos;
		m_pGoalVolume = GetPointNodeVolume(&vPos);
	}
	else
		m_pGoalVolume = GetTargetNodeVolume(m_hPathTarget);
	if(!m_pGoalVolume)
		return PATH_NOGOALVOLUME;

	if(m_pGoalVolume == m_pVolume)
		return PATH_SAMEVOLUME;

	DVector vStart;
	if(!m_pVolume->GetLinkStart(m_pGoalVolume, &vStart))
		return PATH_NOLINK;

	m_Goal.Set(MOVEGOAL_LINKSTART, vStart, 0, m_fReachedGoalDist);
	SetPathTimes(&vStart);
	return PATH_OK;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::ClearEnemy   [0x1006ef70]
// ----------------------------------------------------------------------- //

void CBaseMonster::ClearEnemy()
{
	m_hEnemy.Clear();
	m_Goal.Reset();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::PathingFailed   [0x1006f060]
// ----------------------------------------------------------------------- //

void CBaseMonster::PathingFailed(int nResult)
{
	if(nResult == PATH_NOLINK)
	{
		AIPrintf(this, "PathingFailed: No link to goal node.");
		ClearEnemy();
	}
	else if(nResult == PATH_NOGOALVOLUME)
	{
		AIPrintf(this, "PathingFailed: No goal volume.");
		ClearEnemy();
		m_Goal.Reset();
	}
	else if(nResult == PATH_NOSOURCE)
	{
		AIPrintf(this, "PathingFailed: No source volume.");
		m_Goal.Reset();
	}
	else if(nResult == PATH_NOGOAL)
	{
		AIPrintf(this, "PathingFailed: No goal object.");
		m_Goal.Reset();
	}
	else if(nResult == PATH_SAMEVOLUME)
	{
		AIPrintf(this, "PathingFailed: Same volume.");
		m_Goal.Clear();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateStuck   [0x1006f380]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateStuck()
{
	if(!m_Goal.m_bSet)
	{
		ResetStuck();
		return;
	}

	m_Stuck.Update(&m_vPos, &m_vForward, m_fTime);

	// A goal that is near, but too high or too low.
	if(!m_Stuck.m_bStuck && !(m_dwFlags & AIF_FLY))
	{
		if(m_Goal.m_nType == MOVEGOAL_ENEMY || m_Goal.m_nType == MOVEGOAL_POS)
		{
			float fZ = m_Goal.GetPos().z - m_vPos.z;
			fZ *= fZ;
			float fX = m_Goal.GetPos().x - m_vPos.x;
			fX *= fX;
			if(m_fReachedGoalDist * m_fReachedGoalDist >= fX + fZ)
			{
				float fY = m_Goal.GetPos().y - m_vPos.y;
				if(fY * fY + fX + fZ > 192.0f * 192.0f)
					m_Stuck.m_bStuck = true;
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GetPointNodeVolume   [0x1006f590]
// ----------------------------------------------------------------------- //

CNodeVolume* CBaseMonster::GetPointNodeVolume(DVector *pPos)
{
	HOBJECT hList[16];
	int nCount = g_pServerDE->GetPointContainers(pPos, hList, 16);
	CNodeVolume *pFound = 0;
	int nFound = 0;

	for(int i=0; i < nCount; i++)
	{
		HOBJECT hObject = hList[i];
		CNodeVolume *pVolume = CNodeVolume::FromHandle(hObject);
		if(pVolume)
		{
			pFound = pVolume;
			nFound++;
		}
	}

	if(pFound)
	{
		if(nFound == 1)
			AIPrintf(this, "GetPointNodeVolume: 1 volume");
		else
			PrintAll("Multiple node volumes at (%.2f, %.2f, %.2f). This should never happen!", pPos->x, pPos->y, pPos->z);
		return pFound;
	}

	AIPrintf(this, "GetPointNodeVolume: (%.2f %.2f %.2f) is not in a NodeVolume.", pPos->x, pPos->y, pPos->z);
	AIPrintf(this, "  %i containers", nCount);
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GetObjectNodeVolume   [0x1006f6b0]
// ----------------------------------------------------------------------- //

CNodeVolume* CBaseMonster::GetObjectNodeVolume(HOBJECT hObject)
{
	HOBJECT hList[16];
	DDWORD nCodes[16];
	CNodeVolume *pVolumes[16];
	DVector vPos;
	int nCount = g_pServerDE->GetObjectContainers(hObject, hList, nCodes, 16);
	CNodeVolume *pFound = 0;
	int nFound = 0;
	int nIndex = 0;

	if(nCount > 0)
	{
		for(int i=0; i < nCount; i++)
		{
			HOBJECT hContainer = hList[i];
			CNodeVolume *pVolume = CNodeVolume::FromHandle(hContainer);
			if(pVolume)
			{
				pVolumes[nFound] = pVolume;
				nFound++;
				pFound = pVolume;
				nIndex = i;
			}
		}

		if(pFound && nFound == 1)
		{
			AIPrintf(this, "GetObjectNodeVolume: 1 volume, %s", g_pServerDE->GetObjectName(hList[nIndex]));
			return pFound;
		}

		if(nFound > 1)
		{
			g_pServerDE->GetObjectPos(hObject, &vPos);
			CNodeVolume *pVolume = GetPointNodeVolume(&vPos);
			if(pVolume)
				return pVolume;
			AIPrintf(this, "GetObjectNodeVolume: multiple volumes, chose first");
			return pFound;
		}
	}

	g_pServerDE->GetObjectPos(hObject, &vPos);
	pFound = GetPointNodeVolume(&vPos);
	if(!pFound)
	{
		AIPrintf(this, "GetObjectNodeVolume: %s has no NodeVolume at (%.2f %.2f %.2f)",
			g_pServerDE->GetObjectName(hObject), vPos.x, vPos.y, vPos.z);
		AIPrintf(this, "  %i containers", nCount);
	}
	return pFound;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GetTargetNodeVolume   [0x1006f880]
// ----------------------------------------------------------------------- //

CNodeVolume* CBaseMonster::GetTargetNodeVolume(HOBJECT hObject)
{
	HOBJECT hTarget = hObject;
	CBaseMonster *pMonster = CBaseMonster::FromHandle(hTarget);
	if(pMonster)
		return pMonster->m_pVolume;

	hTarget = hObject;
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hTarget);
	if(pPlayer)
		return pPlayer->GetNodeVolume();

	return GetObjectNodeVolume(hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::AccelerateTo   [0x1006f8e0]
// ----------------------------------------------------------------------- //

void CBaseMonster::AccelerateTo(DVector vDir, float fSpeed, DVector *pVel, float fAccel, float fTime)
{
	if(fSpeed == 0.0f)
		ResetStuck();

	VEC_NORM(vDir);
	float fAdd = fSpeed - VEC_DOT(vDir, *pVel);
	if(fAdd <= 0.0f)
		return;

	float fMax = fSpeed * fAccel * fTime;
	if(fMax > fAdd)
		fMax = fAdd;
	pVel->x += fMax * vDir.x;
	pVel->y += fMax * vDir.y;
	pVel->z += fMax * vDir.z;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AccelerateLimited   [0x1006f9c0]
// ----------------------------------------------------------------------- //

void AccelerateLimited(DVector vDir, float fMax, DVector *pVel, float fAccel, float fTime)
{
	VEC_NORM(vDir);
	float fAdd = fAccel * fTime;
	pVel->x += fAdd * vDir.x;
	pVel->y += fAdd * vDir.y;
	pVel->z += fAdd * vDir.z;

	float fSpeed = VEC_MAG(*pVel);
	if(fSpeed > fMax)
	{
		fSpeed = 1.0f / fSpeed;
		pVel->x = pVel->x * fSpeed * fMax;
		pVel->y = pVel->y * fSpeed * fMax;
		pVel->z = pVel->z * fSpeed * fMax;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ApplyFriction   [0x1006fab0]
// ----------------------------------------------------------------------- //

void ApplyFriction(DVector *pVel, float fFriction, float fTime)
{
	float fSpeed = VEC_MAG(*pVel);
	float fNew = fSpeed - fFriction * fTime;
	if(fNew < 0.0f)
	{
		VEC_INIT(*pVel);
		return;
	}

	fSpeed = 1.0f / fSpeed;
	pVel->x = fSpeed * pVel->x * fNew;
	pVel->y = fSpeed * pVel->y * fNew;
	pVel->z = fSpeed * pVel->z * fNew;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::Think   [0x1006fb30]
// ----------------------------------------------------------------------- //

void CBaseMonster::Think()
{
	m_bLook = false;
	if(m_fTime >= m_fNextLook)
	{
		m_bLook = true;
		m_fNextLook = m_fLookInterval + m_fTime;
	}

	switch(m_nState)
	{
		case MSTATE_AGGRESSIVE:	UpdateAI_Aggressive();	break;
		case MSTATE_DEFENSIVE:	UpdateAI_Defensive();	break;
		case MSTATE_HUNT:		UpdateAI_Hunt();		break;
		case MSTATE_DEAD:		UpdateAI_Dead();		break;
		case MSTATE_PAIN:		UpdateAI_Pain();		break;
		default:				UpdateAI_Aggressive();	break;
	}
	m_fNextThink = m_fThinkInterval + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GoalReached   [0x1006fc10]
// ----------------------------------------------------------------------- //

void CBaseMonster::GoalReached()
{
	switch(m_nState)
	{
		case MSTATE_AGGRESSIVE:	GoalReached_Aggressive();	break;
		case MSTATE_DEFENSIVE:	GoalReached_Defensive();	break;
		case MSTATE_HUNT:		GoalReached_Hunt();			break;
		case MSTATE_DEAD:		GoalReached_Dead();			break;
		default:				GoalReached_Aggressive();	break;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::Move   [0x1006fc60]
// ----------------------------------------------------------------------- //

void CBaseMonster::Move()
{
	if(m_fTime >= m_fNextGround)
	{
		CheckGround();
		m_fNextGround = m_fGroundInterval + m_fTime;
	}

	if(m_dwFlags & AIF_NOMOVE)
		return;

	if(m_bJump == true && !(m_dwFlags & AIF_FLY))
	{
		UpdateMovement_Jump();
		m_bJump = false;
		return;
	}

	switch(m_nState)
	{
		case MSTATE_AGGRESSIVE:	UpdateMovement_Aggressive();	break;
		case MSTATE_DEFENSIVE:	UpdateMovement_Defensive();		break;
		case MSTATE_HUNT:		UpdateMovement_Hunt();			break;
		case MSTATE_DEAD:		UpdateMovement_Dead();			break;
		case MSTATE_PAIN:		UpdateMovement_Pain();			break;
		default:				UpdateMovement_Aggressive();	break;
	}
	m_fNextMove = m_fMoveInterval + m_fTime;
}


static inline void SetObjectVelocity(HOBJECT hObject, DVector *pVel)
{
	g_pServerDE->SetVelocity(hObject, pVel);
}

static inline bool IsLevelStarted()
{
	return g_Unknown101587e4;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::Update   [0x1006fd90]
// ----------------------------------------------------------------------- //

void CBaseMonster::Update()
{
	DVector vVel;

	m_fTime = g_pServerDE->GetTime();
	m_fFrameTime = g_pServerDE->GetFrameTime();
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);

	if(m_bStarting == true)
	{
		DRotation rRot;
		DVector vUp, vRight;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &m_vForward);

		if(!IsLevelStarted() || (g_pUnknown10158868 && !g_pUnknown10158868->m_Unknowndf))
		{
			SetNextUpdate(m_fUpdateInterval);
			return;
		}
		m_bStarting = false;
	}

	if(m_bLoaded == true)
	{
		if(m_nState == MSTATE_FADE)
		{
			g_pServerDE->RemoveObject(m_hObject);
			return;
		}

		if(!IsLevelStarted() || (g_pUnknown10158868 && !g_pUnknown10158868->m_Unknowndf))
		{
			SetNextUpdate(m_fUpdateInterval);
			return;
		}

		HOBJECT hVolume = m_hLoadVolume;
		m_pVolume = CNodeVolume::FromHandle(hVolume);
		hVolume = m_hLoadGoalVolume;
		m_pGoalVolume = CNodeVolume::FromHandle(hVolume);
		hVolume = m_hLoadLastVolume;
		m_pLastVolume = CNodeVolume::FromHandle(hVolume);
		m_pScript->OnLoaded();

		g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
		if(vVel.x == 0.0f && vVel.y == 0.0f && vVel.z == 0.0f)
		{
			CheckGround();
			if(!m_bOnGround)
			{
				vVel.y = -50.0f;
				g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
			}
		}
		m_bLoaded = false;
	}

	AIPrintf(this, "-- Time = %.2f", m_fTime);

	if(m_bStartScript == true)
	{
		if(m_pScript->Start(m_StartScript, this))
			m_bStartScript = false;
	}

	if(m_nState == MSTATE_SCRIPT)
		m_pScript->Update();
	else if(m_nState == MSTATE_SPECIAL)
		UpdateSpecial();
	else if(m_nState == MSTATE_FADE)
		UpdateFade();
	else if(!IsAIPaused())
	{
		if(m_bPaused == true)
			Resume();
		m_bPaused = false;

		if(m_fTime >= m_fNextThink)
			Think();
		if(m_fTime >= m_fNextMove)
			Move();

		if(m_Goal.m_bSet == true && m_bFaceGoal == true)
		{
			if(m_Goal.m_Object)
				m_Goal.Update();
			if(m_Goal.m_nType != MOVEGOAL_TEMP)
				TurnToPoint(m_Goal.m_vPos);
		}
	}
	else
	{
		m_bPaused = true;
		g_pServerDE->GetVelocity(m_hObject, &vVel);
		vVel.x = 0.0f;
		vVel.z = 0.0f;
		VEC_COPY(m_Stuck.m_vVel, vVel);
		SetObjectVelocity(m_hObject, &vVel);
		SetNextUpdate(m_fUpdateInterval);
		return;
	}

	SetNextUpdate(m_fUpdateInterval);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GetStrafeDir   [0x10070130]
//
//	PURPOSE:	Gives the direction along a wall, away from the old direction.
// ----------------------------------------------------------------------- //

DVector CBaseMonster::GetStrafeDir(DVector vNormal, DVector vDir)
{
	DVector vStrafe;

	if(vNormal.y > 0.9999f || vNormal.y < -0.9999f)
	{
		vStrafe.x = 1.0f;
		vStrafe.y = 0.0f;
		vStrafe.z = 0.0f;
	}
	else
	{
		float fX = -vNormal.x;
		float fScale = 1.0f / (float)sqrt(fX * fX + vNormal.z * vNormal.z);
		vStrafe.x = fScale * vNormal.z;
		vStrafe.y = 0.0f;
		vStrafe.z = fScale * fX;
	}

	if(vDir.z * -vStrafe.z + vDir.x * -vStrafe.x >= 0.0f)
		vStrafe = -vStrafe;

	_isnan(vStrafe.x);
	_isnan(vStrafe.y);
	_isnan(vStrafe.z);
	return vStrafe;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::CanReachEnemy   [0x10070240]
// ----------------------------------------------------------------------- //

bool CBaseMonster::CanReachEnemy()
{
	if(!m_hEnemy)
		return false;

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
	float fDist = VEC_DISTSQR(vPos, m_vPos);
	if(fDist < m_fReachedGoalDist * m_fReachedGoalDist)
		return true;

	if(m_dwFlags & AIF_FLY)
	{
		if(m_bLook != true)
			return false;
	}
	else
	{
		if(m_bLook != true || !(fDist < 256.0f * 256.0f))
			return false;
	}

	if(CanSeePoint(vPos, m_hEnemy) == -1.0f)
		return false;
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::IsPathExpired   [0x10070320]
// ----------------------------------------------------------------------- //

bool CBaseMonster::IsPathExpired()
{
	if(m_hEnemy && m_fTime > m_fPathEndTime)
		return true;
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::RetryPath   [0x10070340]
// ----------------------------------------------------------------------- //

bool CBaseMonster::RetryPath()
{
	if(m_fTime > m_fPathRetryTime)
	{
		PathingFailed(FindPath(false));
		return true;
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::Crush   [0x10070370]
// ----------------------------------------------------------------------- //

void CBaseMonster::Crush(ObjectRef hObject)
{
	HOBJECT hCrusher = hObject.m_hObject;
	DDWORD nType;

	g_pCommonLT->GetObjectType(hCrusher, &nType);
	if(nType == OT_WORLDMODEL)
	{
		DVector vDir;
		g_pPhysicsLT->GetVelocity(hCrusher, &vDir);
		VEC_NORM(vDir);

		DamageInfo damage(m_fGibDamage, vDir, m_vPos, hCrusher, hCrusher, DAMAGE_CRUSH, 1);
		Unknown20(&damage);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::TouchNotify   [0x10070460]
//
//	PURPOSE:	Goes around the object that stops the monster.
// ----------------------------------------------------------------------- //

void CBaseMonster::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
	{
		AIPrintf(this, "TouchNotify: invalid object.");
		return;
	}
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
	{
		AIPrintf(this, "TouchNotify: invalid plane.");
		return;
	}
	if(m_Goal.m_nType == MOVEGOAL_NONE)
	{
		AIPrintf(this, "  Goal type is MOVEGOAL_NONE");
		AIPrintf(this, "  exiting TouchNotify");
		return;
	}
	if(m_Goal.m_nType == MOVEGOAL_TEMP && !m_Stuck.m_bStuck)
	{
		AIPrintf(this, "  Goal type is MOVEGOAL_TEMP");
		AIPrintf(this, "  m_bStuck == DFALSE");
		AIPrintf(this, "  exiting TouchNotify");
		return;
	}

	m_fTime = g_pServerDE->GetTime();
	_isnan(info.m_Plane.m_Normal.x);
	_isnan(info.m_Plane.m_Normal.y);
	_isnan(info.m_Plane.m_Normal.z);

	if(m_fTime - m_Goal.m_fTime < 0.5f)
	{
		AIPrintf(this, "  Current goal has not expired.");
		return;
	}
	if(!(info.m_Plane.m_Normal.y < 0.76f && info.m_Plane.m_Normal.y > -0.76))
	{
		AIPrintf(this, "  plane too steep.");
		return;
	}

	float fStrafeDist = 64.0f;
	if(info.m_hObject != g_pServerDE->GetWorldObject())
	{
		HOBJECT hTouched = info.m_hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hTouched);
		if(pPlayer && m_nState == MSTATE_AGGRESSIVE && !pPlayer->m_Unknown140)
		{
			if(m_Goal.m_nType == MOVEGOAL_LINKSTART || m_Goal.m_nType == MOVEGOAL_LINKEND || m_Goal.m_nType == MOVEGOAL_NONE ||
				(m_Goal.m_nType == MOVEGOAL_TEMP && (m_Goal.m_nOldType == MOVEGOAL_LINKSTART || m_Goal.m_nOldType == MOVEGOAL_LINKEND)))
			{
				DVector vPlayer;
				m_Goal.Clear();
				g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPlayer);
				m_Goal.Set(MOVEGOAL_ENEMY, vPlayer, pPlayer->m_hObject, m_fReachedGoalDist);
				return;
			}
		}

		DVector vMin, vMax, vMin2, vMax2;
		g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
		g_pServerDE->GetObjectDims(info.m_hObject, &vMin2, &vMax2);
		fStrafeDist = DMAX(vMin.z, vMax.z) * 0.33f + DMAX(vMin.x, vMax.x) + DMAX(vMin.z, vMax.z) + DMAX(vMin.x, vMax.x);
	}

	m_Goal.UpdateDir(m_vPos);
	DVector vStrafe = GetStrafeDir(info.m_Plane.m_Normal, m_Goal.m_vDir);
	AIPrintf(this, "  vStrafe = (%.2f, %.2f, %.2f).", vStrafe.x, vStrafe.y, vStrafe.z);
	AIPrintf(this, "  fStrafeDist = %.2f", fStrafeDist);

	if(m_Stuck.m_bStuck == true && RandomInt(0, 100) < 25)
		vStrafe *= -fStrafeDist;
	else
		vStrafe *= fStrafeDist;

	DVector vPos;
	VEC_ADD(vPos, vStrafe, m_vPos);
	if(g_pCommonLT->GetPointStatus(&vPos) == DE_NOTINWORLD)
	{
		AIPrintf(this, "  Temp goal not in world, moving...");
		VEC_MULSCALAR(vStrafe, vStrafe, -1.0f);
		VEC_ADD(vPos, vStrafe, m_vPos);
	}

	m_Goal.Set(MOVEGOAL_TEMP, vPos, 0, 32.0f);
	AIPrintf(this, "  Set temp goal.");
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::ScaleDamage   [0x10070ce0]
// ----------------------------------------------------------------------- //

void CBaseMonster::ScaleDamage(DamageInfo *pDamage)
{
	DDWORD dwFlags = pDamage->m_Unknown28;

	if(dwFlags & 0x02)
		pDamage->m_fDamage *= m_fDamageScale02;
	if(dwFlags & 0x04)
		pDamage->m_fDamage *= m_fDamageScale04;
	if(dwFlags & 0x08)
		pDamage->m_fDamage *= m_fDamageScale08;
	if(dwFlags & 0x10)
		pDamage->m_fDamage *= m_fDamageScale10;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::DropItem   [0x10070d30]
//
//	NOTE:		Retail bug: the time to remove the item has the time two times.
// ----------------------------------------------------------------------- //

void CBaseMonster::DropItem(DVector *pVel)
{
	if(m_nDropItem <= 0x10 || m_nDropItem >= 0x15)
		return;

	if(m_dwType & MONSTER_TYPES_1)
	{
		if(g_nItemsBySource[1] >= 16)
			return;
	}
	else
	{
		if(g_nItemsBySource[2] >= 16)
			return;
	}

	if(Random(0.0f, 1.0f) > m_fDropChance)
		return;

	int nItems = g_nLevelItems;
	ObjectCreate create;
	*create.m_pPos = m_vPos;

	pickupItem_t *pItem = 0;
	switch(m_nDropItem)
	{
		case 0x11:	pItem = CreateDropItem11(&create);	break;
		case 0x12:	pItem = CreateDropItem12(&create);	break;
		case 0x13:	pItem = CreateDropItem13(&create);	break;
		case 0x14:	pItem = CreateDropItem14(&create);	break;
	}

	if(pItem)
	{
		g_pServerDE->SetObjectPos(pItem->m_hObject, &m_vPos);
		g_pServerDE->Physics()->SetVelocity(pItem->m_hObject, pVel);
		pItem->m_nCount = m_nDropCount;

		DVector vMax, vMin;
		VEC_SET(vMax, 24.0f, 24.0f, 24.0f);
		VEC_SET(vMin, -24.0f, -24.0f, -24.0f);
		pItem->SetDims(&vMin, &vMax, false);
		g_pServerDE->SetObjectUserFlags(pItem->m_hObject, g_pServerDE->GetObjectUserFlags(pItem->m_hObject) | 2);

		float fTime = g_pServerDE->GetTime() + 5.0f;
		pItem->m_fRemoveTime = g_pServerDE->GetTime() + fTime;
		pItem->m_bRemoveAtTime = true;

		if(m_dwType & MONSTER_TYPES_1)
		{
			g_nItemsBySource[1]++;
			g_nItemsBySource[ITEMSOURCE_ALL]++;
			pItem->SetSource(1);
		}
		else
		{
			g_nItemsBySource[2]++;
			g_nItemsBySource[ITEMSOURCE_ALL]++;
			pItem->SetSource(2);
		}
	}

	g_nLevelItems = nItems;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::Unknown20   [0x10070f70]
//
//	PURPOSE:	Damages the monster.
// ----------------------------------------------------------------------- //

void CBaseMonster::Unknown20(DamageInfo *pDamage)
{
	ScaleDamage(pDamage);

	if(m_nState != MSTATE_DEAD && m_nState != MSTATE_FADE)
	{
		HOBJECT hAttacker = pDamage->m_hAttacker;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hAttacker);
		hAttacker = pDamage->m_hAttacker;
		CBaseMonster *pMonster = CBaseMonster::FromHandle(hAttacker);

		if(!m_hEnemy || (m_hEnemy != pDamage->m_hAttacker &&
			(pDamage->m_fDamage > m_fLastDamage || g_pServerDE->GetTime() >= m_fLastDamageEnd)))
		{
			if((m_nState == MSTATE_SCRIPT && m_pScript && m_pScript->m_bStopOnDamage == true) || m_nState != MSTATE_SCRIPT)
			{
				if(pPlayer || (pMonster && IsEnemyType(pMonster) == true))
				{
					SetEnemy(pDamage->m_hAttacker);
					if(m_bAlertGroup == 1)
						AlertGroup(m_hEnemy);
					if(m_bAlertNear == 1)
						AlertNear(m_hEnemy);
				}
			}
		}

		m_fLastDamage = pDamage->m_fDamage;
		m_fLastDamageEnd = g_pServerDE->GetTime() + 2.0f;

		if((pPlayer || pMonster) && m_nState == MSTATE_SCRIPT)
		{
			if(m_pScript->m_bStopOnDamage == true)
				m_pScript->Stop();
			else
				m_pScript->SetAttacker(pDamage->m_hAttacker);
		}

		m_fHealth -= pDamage->m_fDamage;
		if(m_fHealth <= 0.0f)
		{
			g_nMonstersKilled++;

			DVector vVel;
			float fScale = pDamage->m_fDamage * 5.0f;
			VEC_MULSCALAR(vVel, pDamage->m_vDir, fScale);
			vVel.y = Random(250.0f, 500.0f);
			DropItem(&vVel);

			if(pPlayer)
				pPlayer->AddKillScore(m_nScore);

			HOBJECT hSpawner = m_hSpawner;
			CBaseSpawner *pSpawner = CBaseSpawner::FromHandle(hSpawner);
			if(pSpawner)
				pSpawner->OnMonsterDead(m_hObject);
			if(m_pGroup)
				m_pGroup->OnMonsterDead();

			m_fHealth = 0.0f;
			m_nState = MSTATE_DEAD;
			m_bDeadDone = false;
			m_Goal.Reset();
			ClearEnemy();

			if(pDamage->m_fDamage > m_fGibDamage && !m_pGibInfo->m_Unknown14 && !(m_dwFlags & AIF_NOGIB))
			{
				Gib(pDamage);

				hAttacker = pDamage->m_hAttacker;
				int nScore = m_nScore;
				CPlayerObj *pAttacker = CPlayerObj::FromHandle(hAttacker);
				if(pAttacker)
					pAttacker->AddKillScore(nScore);
			}
			else
			{
				HOBJECT hOld = g_DeadList.Add(m_hObject, false);
				if(hOld)
				{
					HOBJECT hFade = hOld;
					CBaseMonster *pOld = CBaseMonster::FromHandle(hFade);
					if(pOld)
						pOld->FadeOut();
				}
				SetAnim(MA_DEATH, false);
				g_pPhysicsLT->SetClipToFlags(m_hObject, g_pPhysicsLT->GetClipToFlags(m_hObject) & ~0x38);
			}
		}
	}

	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	AddBlood(&pDamage->m_vPos, &pDamage->m_vDir, &vVel, m_nBlood, pDamage->m_nType);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::IsEnemyDead   [0x10071470]
//
//	NOTE:		Finds a different enemy.
// ----------------------------------------------------------------------- //

bool CBaseMonster::IsEnemyDead()
{
	if(!m_hEnemy)
		return false;

	CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hEnemy.m_hObject);
	if(pPlayer)
	{
		if(pPlayer->m_nState == 1)
			return false;
		ClearEnemy();
		m_Goal.Reset();
	}
	else
	{
		CBaseMonster *pMonster = CBaseMonster::FromHandle(m_hEnemy.m_hObject);
		if(!pMonster || pMonster->m_nState != MSTATE_DEAD)
			return false;
		ClearEnemy();
		m_Goal.Reset();
	}

	HOBJECT hObject = CheckForPlayerTarget(false);
	if(hObject)
		SetEnemy(hObject);
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::SetEnemy   [0x10071650]
// ----------------------------------------------------------------------- //

void CBaseMonster::SetEnemy(HOBJECT hObject)
{
	if(m_nState == MSTATE_SCRIPT)
		m_pScript->Stop();

	if(hObject == m_hObject)
		return;

	m_Goal.Reset();
	m_hEnemy.Set(hObject);
	if(m_hEnemy)
	{
		if(CPlayerObj::FromHandle(m_hEnemy.m_hObject))
			m_bSeenPlayer = true;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::ChaseObject   [0x10071780]
// ----------------------------------------------------------------------- //

void CBaseMonster::ChaseObject(HOBJECT hObject)
{
	DVector vPos;

	SetEnemy(hObject);
	g_pServerDE->GetObjectPos(hObject, &vPos);
	m_Goal.Set(MOVEGOAL_ENEMY, vPos, hObject, m_fReachedGoalDist);
	PathingFailed(FindPath(true));
}


void CBaseMonster::Unknown45()
{
	m_Unknown2bc = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::PlayHitSound   [0x10071960]
// ----------------------------------------------------------------------- //

void CBaseMonster::PlayHitSound()
{
	PlaySound(s_HitSounds[RandomInt(0, 4)]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::PlaySplatterSound   [0x10071990]
// ----------------------------------------------------------------------- //

void CBaseMonster::PlaySplatterSound()
{
	PlaySound(s_SplatterSounds[RandomInt(0, 2)]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateAmbientSound   [0x100719c0]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateAmbientSound()
{
	if(m_fTime >= m_fAmbientTime)
	{
		PlayAmbientSound();
		m_fAmbientTime = Random(m_fAmbientMin, m_fAmbientMax) + m_fTime;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateAI_Aggressive   [0x10071a00]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateAI_Aggressive()
{
	AIPrintf(this, "UpdateAI_Aggressive: ");
	UpdateStuck();

	if(m_Stuck.m_bStuck == true)
	{
		AIPrintf(this, "  m_bStuck == DTRUE");
		if(m_Goal.m_nType == MOVEGOAL_TEMP && m_fTime - m_Goal.m_fTime > 0.5f)
		{
			m_Goal.Pop();
			AIPrintf(this, "    Restored MOVEGOAL_TEMP");
		}
		if(m_Goal.m_Object && m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
		{
			ResetStuck();
			AIPrintf(this, "    Unstuck, pathing.");
			PathingFailed(FindPath(false));
		}
	}

	if(IsEnemyDead() == true)
		SetAnim(MA_AMBIENT, true);
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
	}

	if(m_Goal.m_nType == MOVEGOAL_LINKSTART || m_Goal.m_nType == MOVEGOAL_LINKEND)
	{
		AIPrintf(this, "  handling MOVEGOAL_LINKSTART or MOVEGOAL_LINKEND");
		if(CanReachEnemy())
			m_Goal.Clear();
		SetAnim("Run", true);
	}
	else if(m_Goal.m_nType == MOVEGOAL_TEMP)
	{
		AIPrintf(this, "  handling MOVEGOAL_TEMP");
		SetAnim("Run", true);
	}
	else if(m_hEnemy)
	{
		DVector vPos;

		AIPrintf(this, "  handling m_hEnemy != DNULL");
		g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
		if(m_Goal.m_nType != MOVEGOAL_ENEMY)
			m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
		SetAnim("Run", true);
	}
	else if(m_Goal.m_nType != MOVEGOAL_NONE)
	{
		m_Goal.Clear();
		SetAnim("Amba", true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GoalReached_Aggressive   [0x10071eb0]
// ----------------------------------------------------------------------- //

void CBaseMonster::GoalReached_Aggressive()
{
	if(m_Goal.m_nType == MOVEGOAL_LINKSTART)
	{
		DVector vPos;
		if(m_pVolume->GetLinkEnd(m_pGoalVolume, &vPos))
		{
			m_Goal.Set(MOVEGOAL_LINKEND, vPos, 0, m_fReachedGoalDist);
			SetPathTimes(&vPos);
		}
		else
			m_Goal.Clear();
	}
	else if(m_Goal.m_nType == MOVEGOAL_LINKEND)
		PathingFailed(FindPath(false));
	else if(m_Goal.m_nType == MOVEGOAL_TEMP)
		m_Goal.Pop();
}


// Decreases the speed to zero.
inline void CBaseMonster::SlowDown()
{
	DVector vOld, vVel, vZero;

	g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
	vVel = vOld;
	VEC_SET(vZero, 0.0f, 0.0f, 0.0f);
	AccelerateTo(vZero, 0.0f, &vVel, FRICTION, m_fMoveInterval);
	vVel.y = vOld.y;
	VEC_COPY(m_Stuck.m_vVel, vVel);
	SetObjectVelocity(m_hObject, &vVel);
}


// Stops the monster, but not its fall.
inline void CBaseMonster::StopMoving()
{
	DVector vVel;

	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	vVel.x = 0.0f;
	vVel.z = 0.0f;
	VEC_COPY(m_Stuck.m_vVel, vVel);
	SetObjectVelocity(m_hObject, &vVel);
	m_Stuck.Reset(&m_vPos, &m_vForward, m_fTime);
}


// The movement of a monster with AIF_ACCELERATE.
inline void CBaseMonster::MoveSmooth()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		if(m_bOnGround == true || m_bJump == true)
		{
			m_Goal.UpdateDir(m_vPos);
			if(m_Goal.m_fDist < m_Goal.m_fRadius)
			{
				AIPrintf(this, "  Reached Goal");
				AIPrintf(this, "    m_Goal.GetDistance = %.2f", m_Goal.m_fDist);
				AIPrintf(this, "    m_fReachedGoalDist = %.2f", m_Goal.m_fRadius);
				GoalReached();
			}

			DVector vOld, vVel, vMove;
			g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
			vVel = vOld;
			if(m_Goal.m_nType == MOVEGOAL_TEMP)
			{
				DVector vDir = m_Goal.m_vDir;
				VEC_MULSCALAR(vMove, vDir, m_fRunSpeed);
			}
			else
				VEC_MULSCALAR(vMove, m_vForward, m_fRunSpeed);
			AccelerateTo(vMove, m_fRunSpeed, &vVel, FRICTION, m_fMoveInterval);
			vVel.y = vOld.y;
			VEC_COPY(m_Stuck.m_vVel, vVel);
			SetObjectVelocity(m_hObject, &vVel);
		}
	}
	else
		SlowDown();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateMovement_Aggressive   [0x10072160]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateMovement_Aggressive()
{
	if(m_dwFlags & AIF_ACCELERATE)
	{
		MoveSmooth();
		return;
	}

	if(m_Goal.m_bSet == true)
	{
		if(m_bOnGround == true)
		{
			m_Goal.UpdateDir(m_vPos);
			if(m_Goal.m_fDist < m_fReachedGoalDist)
				GoalReached();

			DVector vOld, vVel;
			g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
			if(m_Goal.m_nType == MOVEGOAL_TEMP)
			{
				DVector vDir = m_Goal.m_vDir;
				vVel.x = m_fRunSpeed * vDir.x;
				vVel.z = m_fRunSpeed * vDir.z;
			}
			else
			{
				vVel.x = m_fRunSpeed * m_vForward.x;
				vVel.z = m_fRunSpeed * m_vForward.z;
			}
			vVel.y = vOld.y;
			VEC_COPY(m_Stuck.m_vVel, vVel);
			SetObjectVelocity(m_hObject, &vVel);
		}
	}
	else
		StopMoving();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateAI_Defensive   [0x100726d0]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateAI_Defensive()
{
	UpdateStuck();

	if(m_Stuck.m_bStuck == true)
	{
		AIPrintf(this, "  m_bStuck == DTRUE");
		if(m_Goal.m_nType == MOVEGOAL_TEMP && m_fTime - m_Goal.m_fTime > 0.5f)
		{
			m_Goal.Pop();
			AIPrintf(this, "    Restored MOVEGOAL_TEMP");
		}
		if(m_Goal.m_Object && m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
		{
			ResetStuck();
			AIPrintf(this, "    Unstuck, pathing.");
			PathingFailed(FindPath(false));
		}
	}

	if(IsEnemyDead() == true)
		SetAnim(MA_AMBIENT, true);
	if(!m_hEnemy)
		CheckForPlayerTarget(true);

	if(m_Goal.m_nType == MOVEGOAL_LINKSTART || m_Goal.m_nType == MOVEGOAL_LINKEND)
	{
		AIPrintf(this, "  handling MOVEGOAL_LINKSTART or MOVEGOAL_LINKEND");
		if(CanReachEnemy())
			m_Goal.Clear();
		SetAnim("Run", true);
	}
	else if(m_Goal.m_nType == MOVEGOAL_TEMP)
	{
		AIPrintf(this, "  handling MOVEGOAL_TEMP");
		SetAnim("Run", true);
	}
	else if(m_Goal.m_nType == MOVEGOAL_POS)
	{
		AIPrintf(this, "  handling MOVEGOAL_POS");
		SetAnim("Run", true);
	}
	else if(m_hEnemy)
	{
		DVector vPos;

		AIPrintf(this, "  handling m_hEnemy != DNULL");
		g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
		if(m_Goal.m_nType != MOVEGOAL_ENEMY)
			m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
		m_Goal.UpdateDir(m_vPos);
		if(m_Goal.m_fDist > m_fMaxRange)
		{
			AIPrintf(this, "    going back to defensive pos");
			ResetStuck();
			m_Goal.Reset();
			m_Goal.Set(MOVEGOAL_POS, m_vStart, 0, 32.0f);
			ClearEnemy();
		}
		SetAnim("Run", true);
	}
	else
	{
		DVector vDiff;
		VEC_SUB(vDiff, m_vStart, m_vPos);
		if(VEC_MAG(vDiff) > m_fReachedGoalDist)
		{
			AIPrintf(this, "  going back to defensive pos");
			ResetStuck();
			m_Goal.Reset();
			m_Goal.Set(MOVEGOAL_POS, m_vStart, 0, 32.0f);
			SetAnim("Run", true);
		}
		else
		{
			AIPrintf(this, "  standing");
			m_Goal.Clear();
			if(TurnToDir(m_vStartForward) == true)
				SetAnim("Amba", true);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GoalReached_Defensive   [0x10072e70]
// ----------------------------------------------------------------------- //

void CBaseMonster::GoalReached_Defensive()
{
	if(m_Goal.m_nType == MOVEGOAL_LINKSTART)
	{
		DVector vPos;
		if(m_pVolume->GetLinkEnd(m_pGoalVolume, &vPos))
		{
			m_Goal.Set(MOVEGOAL_LINKEND, vPos, 0, m_fReachedGoalDist);
			SetPathTimes(&vPos);
		}
		else
			m_Goal.Clear();
	}
	else if(m_Goal.m_nType == MOVEGOAL_LINKEND)
		PathingFailed(FindPath(false));
	else if(m_Goal.m_nType == MOVEGOAL_POS)
		m_Goal.Reset();
	else if(m_Goal.m_nType == MOVEGOAL_TEMP)
		m_Goal.Pop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateMovement_Defensive   [0x100730d0]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateMovement_Defensive()
{
	if(m_dwFlags & AIF_ACCELERATE)
	{
		MoveSmooth();
		return;
	}

	if(m_Goal.m_bSet == true)
	{
		if(m_bOnGround == true)
		{
			DVector vOld, vVel;
			g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
			m_Goal.UpdateDir(m_vPos);
			if(m_Goal.m_nType == MOVEGOAL_ENEMY)
			{
				if(m_Goal.m_fDist > m_fMaxRange)
				{
					ResetStuck();
					m_Goal.Reset();
					m_Goal.Set(MOVEGOAL_POS, m_vStart, 0, 32.0f);
				}
				vVel.x = vVel.z = 0.0f;
			}
			else
			{
				if(m_Goal.m_fDist < m_fReachedGoalDist)
					GoalReached();
				vVel.x = m_fRunSpeed * m_vForward.x;
				vVel.z = m_fRunSpeed * m_vForward.z;
			}
			vVel.y = vOld.y;
			VEC_COPY(m_Stuck.m_vVel, vVel);
			SetObjectVelocity(m_hObject, &vVel);
		}
	}
	else
		StopMoving();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::FindHuntPath   [0x10073850]
//
//	PURPOSE:	Finds a path that is not always the shortest one. If the enemy
//				is in the same volume, the monster goes to a volume near it.
// ----------------------------------------------------------------------- //

int CBaseMonster::FindHuntPath(bool bNewTarget)
{
	m_pLastVolume = m_pVolume;
	CNodeVolume *pVolume = GetObjectNodeVolume(m_hObject);
	if(pVolume)
		m_pVolume = pVolume;

	if(bNewTarget == true)
		m_hPathTarget.Set(m_Goal.m_Object);
	if(!m_hPathTarget)
	{
		DVector vPos = m_Goal.m_vPos;
		m_pGoalVolume = GetPointNodeVolume(&vPos);
	}
	else
		m_pGoalVolume = GetTargetNodeVolume(m_hPathTarget);

	if(!m_pGoalVolume || !m_pVolume)
		return !m_pGoalVolume ? PATH_NOGOALVOLUME : PATH_NOSOURCE;

	if(m_pGoalVolume == m_pVolume)
	{
		int nLinks = m_pVolume->m_nLinks;
		if(nLinks <= 0)
			return PATH_NOLINK;

		CNodeVolume *pBest = 0;
		float fBestDist = 99999.0f;
		int nBestLinks = 0;
		bool bSecond = false;
		DVector vBest;
		VEC_INIT(vBest);

		while(1)
		{
			for(int i=0; i < nLinks; i++)
			{
				CNodeVolume *pLink = m_pVolume->m_pLinks[i];
				if(bSecond == true)
				{
					if(pLink == m_pLastVolume)
						continue;
				}
				else if(!bSecond && pLink == m_pLastVolume && RandomInt(0, 100) < 75)
					continue;

				DVector vStart, vDiff;
				m_pVolume->GetLinkStart(pLink, &vStart);
				VEC_SUB(vDiff, vStart, m_vPos);
				float fDist = VEC_MAG(vDiff);
				if((fDist < fBestDist || pLink->m_nLinks > nBestLinks) && RandomInt(0, 100) < 50)
				{
					fBestDist = fDist;
					nBestLinks = pLink->m_nLinks;
					pBest = pLink;
					vBest = vStart;
				}
			}

			if(bSecond)
				break;
			if(!pBest)
				return PATH_NOLINK;
			if(pBest->m_nLinks != 1)
				break;
			bSecond = true;
		}

		if(!pBest)
			return PATH_NOLINK;

		m_Goal.Set(MOVEGOAL_LINKSTART, vBest, 0, m_fReachedGoalDist);
		m_pGoalVolume = pBest;
		SetPathTimes(&vBest);
		return PATH_OK;
	}

	if(m_pVolume->m_nLinks <= 1)
		return m_pVolume->m_nLinks == 1 ? PATH_DEADEND : PATH_NOLINK;

	CNodeVolume *pNext = m_pVolume->SelectLink(m_vPos, m_pGoalVolume, m_pLastVolume);
	DVector vStart;
	VEC_INIT(vStart);
	if(!m_pVolume->GetLinkStart(pNext, &vStart))
		return PATH_NOLINK;

	m_Goal.Set(MOVEGOAL_LINKSTART, vStart, 0, m_fReachedGoalDist);
	m_pGoalVolume = pNext;
	SetPathTimes(&vStart);
	return PATH_OK;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateAI_Hunt   [0x10074170]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateAI_Hunt()
{
	UpdateStuck();

	if(m_Stuck.m_bStuck == true)
	{
		if(m_Goal.m_nType == MOVEGOAL_TEMP && m_fTime - m_Goal.m_fTime > 0.5f)
			m_Goal.Pop();
		if(m_Goal.m_Object && m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
		{
			ResetStuck();
			PathingFailed(FindHuntPath(true));
		}
	}

	if(IsEnemyDead() == true)
		SetAnim(MA_AMBIENT, true);
	if(!m_hEnemy)
		CheckForPlayerTarget(true);

	if(m_Goal.m_nType == MOVEGOAL_LINKSTART || m_Goal.m_nType == MOVEGOAL_LINKEND)
	{
		if(CanReachEnemy())
			m_Goal.Clear();
		SetAnim(MA_RUN, true);
	}
	else if(m_Goal.m_nType == MOVEGOAL_TEMP)
		SetAnim(MA_RUN, true);
	else if(m_hEnemy)
	{
		DVector vPos;

		g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
		if(m_Goal.m_nType != MOVEGOAL_ENEMY)
			m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);

		int nResult = FindHuntPath(true);
		PathingFailed(nResult);
		if(nResult != PATH_OK)
		{
			VEC_SUB(vPos, vPos, m_vPos);
			VEC_NORM(vPos);
			float fDist = m_fReachedGoalDist * 1.5f;
			VEC_MULSCALAR(vPos, vPos, fDist);
			VEC_ADD(vPos, vPos, m_vPos);
			m_Goal.Set(MOVEGOAL_TEMP, vPos, 0, m_fReachedGoalDist);
		}
		SetAnim(MA_RUN, true);
	}
	else
	{
		ClearEnemy();
		m_Goal.Reset();
		if(TurnToDir(m_vStartForward) == true)
			SetAnim(MA_AMBIENT, true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GoalReached_Hunt   [0x10074840]
// ----------------------------------------------------------------------- //

void CBaseMonster::GoalReached_Hunt()
{
	if(m_Goal.m_nType == MOVEGOAL_LINKSTART)
	{
		DVector vPos;
		if(m_pVolume->GetLinkEnd(m_pGoalVolume, &vPos))
		{
			m_Goal.Set(MOVEGOAL_LINKEND, vPos, 0, m_fReachedGoalDist);
			SetPathTimes(&vPos);
		}
		else
			m_Goal.Clear();
	}
	else if(m_Goal.m_nType == MOVEGOAL_LINKEND)
	{
		int nResult = FindHuntPath(false);
		PathingFailed(nResult);
		if(nResult == PATH_DEADEND)
		{
			VEC_SUB(m_vForward, m_Goal.m_vOldPos, m_Goal.m_vPos);
			m_vForward.y = 0.0f;
			VEC_NORM(m_vForward);
			AIPrintf(this, "Facing (%.2f %.2f %.2f)", m_vForward.x, m_vForward.y, m_vForward.z);
			m_Goal.Reset();
			ClearEnemy();
		}
	}
	else if(m_Goal.m_nType == MOVEGOAL_TEMP)
		m_Goal.Pop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateMovement_Hunt   [0x10074bb0]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateMovement_Hunt()
{
	if(m_dwFlags & AIF_ACCELERATE)
	{
		MoveSmooth();
		return;
	}

	if(m_Goal.m_bSet == true)
	{
		if(m_bOnGround == true)
		{
			m_Goal.UpdateDir(m_vPos);
			if(m_Goal.m_fDist < m_fReachedGoalDist)
			{
				GoalReached();
				return;
			}

			DVector vOld, vVel;
			g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
			if(m_Goal.m_nType == MOVEGOAL_TEMP)
			{
				DVector vDir = m_Goal.m_vDir;
				vVel.x = m_fRunSpeed * vDir.x;
				vVel.z = m_fRunSpeed * vDir.z;
			}
			else
			{
				vVel.x = m_fRunSpeed * m_vForward.x;
				vVel.z = m_fRunSpeed * m_vForward.z;
			}
			vVel.y = vOld.y;
			VEC_COPY(m_Stuck.m_vVel, vVel);
			SetObjectVelocity(m_hObject, &vVel);
		}
	}
	else
		StopMoving();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateAI_Dead   [0x10075130]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateAI_Dead()
{
	if(m_bDeadDone)
		return;

	if((g_pServerDE->GetModelPlaybackState(m_hObject) & MS_PLAYDONE) == MS_PLAYDONE)
	{
		g_pServerDE->SetObjectFlags(m_hObject, g_pServerDE->GetObjectFlags(m_hObject) & 0xfff2ff7f);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x40);
		m_bDeadDone = true;

		ObjectMessage msg(this);
		msg.WriteObject(m_hObject);
		msg.WriteByte(11);
		msg.SendToAll(0x39);
		g_pServerDE->SetObjectUserFlags2(m_hObject, g_pServerDE->GetObjectUserFlags2(m_hObject) & ~0x40000000);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::GoalReached_Dead   [0x10075240]
// ----------------------------------------------------------------------- //

void CBaseMonster::GoalReached_Dead()
{
	if(m_Goal.m_nType != MOVEGOAL_NONE)
	{
		ClearEnemy();
		m_Goal.Reset();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateMovement_Dead   [0x10075320]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateMovement_Dead()
{
	if(m_dwFlags & AIF_ACCELERATE)
	{
		DVector vOld, vVel, vZero;

		g_pServerDE->GetVelocity(m_hObject, &vOld);
		vVel = vOld;
		VEC_SET(vZero, 0.0f, 0.0f, 0.0f);
		AccelerateTo(vZero, 0.0f, &vVel, FRICTION, m_fMoveInterval);
		vVel.y = vOld.y;
		VEC_COPY(m_Stuck.m_vVel, vVel);
		SetObjectVelocity(m_hObject, &vVel);
	}
	else
	{
		DVector vVel;

		g_pServerDE->GetVelocity(m_hObject, &vVel);
		vVel.x = 0.0f;
		vVel.z = 0.0f;
		VEC_COPY(m_Stuck.m_vVel, vVel);
		SetObjectVelocity(m_hObject, &vVel);
		m_Stuck.Reset(&m_vPos, &m_vForward, m_fTime);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::Gib   [0x100754a0]
//
//	NOTE:		Retail does not use the first six random numbers.
// ----------------------------------------------------------------------- //

void CBaseMonster::Gib(DamageInfo *pDamage)
{
	HOBJECT hAttacker = pDamage->m_hAttacker;
	int nScore = m_nScore;
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hAttacker);
	if(pPlayer)
		pPlayer->AddKillScore(nScore);

	if(!g_nGibs)
		return;

	DVector vVel, vPos, vMin, vMax, vDir;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);

	Random(0.0f, 2.0f);
	Random(0.0f, 2.0f);
	Random(0.0f, 2.0f);
	Random(100.0f, 600.0f);
	Random(100.0f, 600.0f);
	Random(100.0f, 600.0f);

	int nGibs = RandomInt(g_nGibs >> 1, g_nGibs);
	for(int i=0; i < nGibs; i++)
	{
		vDir.x = Random(0.0f, 2.0f) - 1.0f;
		vDir.y = Random(0.0f, 2.0f) - 1.0f;
		vDir.z = Random(0.0f, 2.0f) - 1.0f;
		VEC_NORM(vDir);
		vDir.x *= Random(50.0f, 500.0f);
		vDir.y *= Random(50.0f, 500.0f);
		vDir.z *= Random(50.0f, 500.0f);
		VEC_ADD(vDir, vVel, vDir);
		AddGib(m_hObject, &vPos, &vMin, &vMax, &vDir, 1.0f, 5.0f, m_nBlood, true);
	}
	AddGibEffect(&vPos, &vMin, &vMax, 1.0f);

	g_DeadList.Remove(m_hObject);
	g_pServerDE->RemoveObject(m_hObject);
	PlaySplatterSound();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::DamageLimb   [0x100757a0]
//
//	PURPOSE:	Removes a part of the body. True if the body breaks.
// ----------------------------------------------------------------------- //

bool CBaseMonster::DamageLimb(DamageInfo damage, float fMin, float fMinDead, int nChance, bool bGib)
{
	bool bDead = (m_nState == MSTATE_DEAD);
	int nRandom = RandomInt(0, 99);

	if(m_nState == MSTATE_DEAD && bGib == true)
	{
		if(damage.m_fDamage > m_fBodyHealth && nRandom < nChance)
		{
			Gib(&damage);
			return true;
		}
	}

	if(bGib == true && bDead == true)
	{
		RemoveLimbs(m_hObject, m_pGibInfo, true, m_bDeadDone, &damage, g_nGibs, m_nBlood);
		return false;
	}

	if((damage.m_fDamage > fMin && !bDead) || (damage.m_fDamage > fMinDead && bDead == true))
	{
		m_fBodyHealth -= damage.m_fDamage;
		if(!RemoveLimb(m_hObject, m_pGibInfo, bDead, m_bDeadDone, &damage, m_nBlood) || m_fBodyHealth <= 0.0f)
		{
			if(m_nState == MSTATE_DEAD)
			{
				DVector vVel;
				g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
				AddBlood(&damage.m_vPos, &damage.m_vDir, &vVel, m_nBlood, damage.m_nType);
				Gib(&damage);
				return true;
			}
		}
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::StartPain   [0x10075930]
// ----------------------------------------------------------------------- //

void CBaseMonster::StartPain(DamageInfo *pDamage)
{
	if(m_nState == MSTATE_PAIN || m_nState == MSTATE_FADE)
		return;

	if(m_nState == MSTATE_SCRIPT && m_pScript->m_bStopOnDamage == true)
		m_pScript->Stop();

	if(m_fTime >= m_fNextPain && m_nState != MSTATE_DEAD && m_nState != MSTATE_SCRIPT && m_nState != MSTATE_SPECIAL)
	{
		if(RandomInt(0, 100) <= m_nPainChance)
		{
			m_nSavedState = m_nState;
			m_hSavedAnim = m_hAnim;
			m_bSavedLoop = m_bLoop;
			m_fPainStart = m_fTime;
			m_fNextPain = m_fPainInterval + m_fTime;
			m_nState = MSTATE_PAIN;
			PlayPainSound();
			if(m_fHealth * 0.25f > pDamage->m_fDamage)
				SetAnim(MA_PAIN, false);
			else
				SetAnim(MA_PAIN2, false);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::EndPain   [0x10075a40]
// ----------------------------------------------------------------------- //

void CBaseMonster::EndPain()
{
	m_nState = m_nSavedState;
	m_bLoop = m_bSavedLoop;
	g_pServerDE->SetModelLooping(m_hObject, m_bSavedLoop);
	g_pServerDE->SetModelAnimation(m_hObject, m_hSavedAnim);
	m_bFaceGoal = true;
	m_Goal.m_fTime = (m_fTime - m_fPainStart) + m_Goal.m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateAI_Pain   [0x10075ab0]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateAI_Pain()
{
	m_Goal.m_fTime = m_fThinkInterval + m_Goal.m_fTime;

	HMODELANIM hAnim = g_pServerDE->GetModelAnimation(m_hObject);
	if(hAnim != m_pAnims->m_hAnims[MA_PAIN] && hAnim != m_pAnims->m_hAnims[MA_PAIN2])
	{
		DebugPrintf("In pain state but not in pain anim!");
		EndPain();
		return;
	}

	if((g_pServerDE->GetModelPlaybackState(m_hObject) & MS_PLAYDONE) == MS_PLAYDONE)
		EndPain();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateMovement_Pain   [0x10075b30]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateMovement_Pain()
{
	if(m_dwFlags & AIF_ACCELERATE)
		SlowDown();
	else
		StopMoving();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::FadeOut   [0x10075ca0]
// ----------------------------------------------------------------------- //

void CBaseMonster::FadeOut()
{
	m_fFadeStart = g_pServerDE->GetTime();
	m_nState = MSTATE_FADE;
	g_pServerDE->SetObjectFlags(m_hObject, g_pServerDE->GetObjectFlags(m_hObject) & ~FLAG_SHADOW);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateFade   [0x10075cf0]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateFade()
{
	m_fTime = g_pServerDE->GetTime();
	float fAlpha = 1.0f - (m_fTime - m_fFadeStart) * (1.0f/3.0f);
	if(fAlpha > 0.01f)
	{
		float fRed, fGreen, fBlue, fOld;
		g_pServerDE->GetObjectColor(m_hObject, &fRed, &fGreen, &fBlue, &fOld);
		g_pServerDE->SetObjectColor(m_hObject, fRed, fGreen, fBlue, fAlpha);
	}
	else
		g_pServerDE->RemoveObject(m_hObject);
}


bool CBaseMonster::CanAttack()
{
	if(m_fTime < m_fNextAttack)
		return false;
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::CanHit   [0x10075db0]
// ----------------------------------------------------------------------- //

bool CBaseMonster::CanHit(HOBJECT hObject)
{
	if(hObject)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(hObject, &vPos);
		if(m_fMeleeRange * m_fMeleeRange > VEC_DISTSQR(vPos, m_vPos))
			return true;
	}
	return false;
}


bool CBaseMonster::CanHitEnemy()
{
	if(!m_hEnemy || m_fTime < m_fNextAttack)
		return false;
	return CanHit(m_hEnemy);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::CanShoot   [0x10075e60]
// ----------------------------------------------------------------------- //

bool CBaseMonster::CanShoot(HOBJECT hObject)
{
	if(!hObject)
		return false;

	DVector vDir;
	g_pServerDE->GetObjectPos(hObject, &vDir);
	VEC_SUB(vDir, vDir, m_vPos);
	float fDist = VEC_MAG(vDir);
	if(fDist > m_fMaxRange || fDist < m_fMeleeRange)
		return false;

	fDist = 1.0f / fDist;
	VEC_MULSCALAR(vDir, vDir, fDist);
	if(!(VEC_DOT(vDir, m_vForward) > 0.7071f))
		return false;
	if(CanSeeObject(hObject, true) == -1.0f)
		return false;
	return true;
}


bool CBaseMonster::CanShootEnemy()
{
	if(!m_hEnemy || m_fTime < m_fNextAttack)
		return false;
	return CanShoot(m_hEnemy);
}


bool CBaseMonster::Unknown24()
{
	return m_nState == MSTATE_DEAD;
}


static inline void RaiseScale(float *pScale)
{
	if(*pScale < 1.0f)
	{
		*pScale *= 1.25f;
		if(*pScale > 1.0f)
			*pScale = 1.0f;
	}
	else if(*pScale > 1.0f)
	{
		*pScale *= 1.25f;
		if(*pScale > 2.0f)
			*pScale = 2.0f;
	}
}

static inline void LowerScale(float *pScale)
{
	if(*pScale < 1.0f)
	{
		*pScale *= 0.75f;
		if(*pScale < 0.05f)
			*pScale = 0.05f;
	}
	else if(*pScale > 1.0f)
	{
		*pScale *= 0.75f;
		if(*pScale < 1.0f)
			*pScale = 1.0f;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::SetDifficulty   [0x10075fa0]
// ----------------------------------------------------------------------- //

void CBaseMonster::SetDifficulty(int nDifficulty)
{
	if(nDifficulty == 0)
	{
		m_fMaxHealth *= 0.75f;
		m_fHealth = m_fMaxHealth;
		m_fRunSpeed *= 0.75f;
		m_nPainChance *= 2;
		if(m_nPainChance > 100)
			m_nPainChance = 100;
		m_fPainInterval *= 0.5f;
		if(m_fPainInterval < 0.25f)
			m_fPainInterval = 0.25f;
		RaiseScale(&m_fDamageScale08);
		RaiseScale(&m_fDamageScale02);
		RaiseScale(&m_fDamageScale04);
		RaiseScale(&m_fDamageScale10);
	}
	else if(nDifficulty == 4)
	{
		m_fRunSpeed *= 1.25f;
		m_nPainChance = (int)(m_nPainChance * 0.5f);
		if(m_nPainChance < 25)
			m_nPainChance = 25;
		m_fPainInterval *= 2.0f;
		LowerScale(&m_fDamageScale08);
		LowerScale(&m_fDamageScale02);
		LowerScale(&m_fDamageScale04);
		LowerScale(&m_fDamageScale10);
	}
}


bool CBaseMonster::Unknown28()
{
	if(m_nState == MSTATE_SCRIPT && m_pScript && !m_pScript->m_Unknown4c)
		return false;
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::Resume   [0x10076420]
// ----------------------------------------------------------------------- //

void CBaseMonster::Resume()
{
	CBaseAI::Resume();
	m_fAmbientTime = Random(m_fAmbientMin, m_fAmbientMax);
	m_fNextAttack = 0.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::UpdateMovement_Jump   [0x10076450]
// ----------------------------------------------------------------------- //

void CBaseMonster::UpdateMovement_Jump()
{
	DVector vVel, vMove;

	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true)
	{
		m_Goal.UpdateDir(m_vPos);
		if(m_Goal.m_fDist < m_Goal.m_fRadius)
		{
			AIPrintf(this, "  Reached Goal");
			AIPrintf(this, "    m_Goal.GetDistance = %.2f", m_Goal.m_fDist);
			AIPrintf(this, "    m_fReachedGoalDist = %.2f", m_Goal.m_fRadius);
			GoalReached();
		}

		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		if(m_fTime < m_fNextAttack)
		{
			VEC_SET(vMove, 0.0f, 0.0f, 0.0f);
			AccelerateTo(vMove, 0.0f, &vVel, FRICTION, m_fMoveInterval);
		}
		else
		{
			if(m_Goal.m_nType == MOVEGOAL_TEMP)
			{
				DVector vDir = m_Goal.m_vDir;
				VEC_MULSCALAR(vMove, vDir, m_fRunSpeed);
			}
			else
				VEC_MULSCALAR(vMove, m_vForward, m_fRunSpeed);
			AccelerateLimited(vMove, m_fRunSpeed, &vVel, FRICTION, m_fMoveInterval);
		}
		VEC_COPY(m_Stuck.m_vVel, vVel);
		SetObjectVelocity(m_hObject, &vVel);
	}
	else
	{
		AIPrintf(this, "  HasGoal == DFALSE");
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		ApplyFriction(&vVel, FRICTION, m_fMoveInterval);
		VEC_COPY(m_Stuck.m_vVel, vVel);
		SetObjectVelocity(m_hObject, &vVel);
	}
}


static inline void SaveVolume(HMESSAGEWRITE hWrite, CNodeVolume *pVolume)
{
	if(pVolume)
	{
		g_pServerDE->WriteToMessageByte(hWrite, 1);
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, pVolume->m_hObject);
	}
	else
		g_pServerDE->WriteToMessageByte(hWrite, 0);
}

static inline void LoadVolume(HMESSAGEREAD hRead, HOBJECT *phVolume)
{
	if(g_pServerDE->ReadFromMessageByte(hRead) == 1)
		g_pServerDE->ReadFromLoadSaveMessageObject(hRead, phVolume);
}

static inline void LoadRef(HMESSAGEREAD hRead, SafeRef *pRef)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	pRef->Set(hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::SaveObject   [0x10076760]
//
//	NOTE:		Retail does not save m_fPathRetryTime and m_fGibDamage.
// ----------------------------------------------------------------------- //

void CBaseMonster::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseAI::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageByte(hWrite, m_bStarting);
	SaveFloat(hWrite, m_fMaxHealth);
	SaveFloat(hWrite, m_fHealth);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hEnemy);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMin);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMax);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDims);
	SaveFloat(hWrite, m_fWalkSpeed);
	SaveFloat(hWrite, m_fRunSpeed);
	SaveFloat(hWrite, m_fBodyHealth);
	SaveFloat(hWrite, m_fReachedGoalDist);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hPathTarget);
	SaveFloat(hWrite, m_fPathEndTime);
	SaveVolume(hWrite, m_pVolume);
	SaveVolume(hWrite, m_pGoalVolume);
	SaveVolume(hWrite, m_pLastVolume);
	SaveFloat(hWrite, m_fAmbientTime);
	SaveFloat(hWrite, m_fAmbientMin);
	SaveFloat(hWrite, m_fAmbientMax);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPainChance);
	SaveFloat(hWrite, m_fPainInterval);
	SaveFloat(hWrite, m_fNextPain);
	SaveFloat(hWrite, m_fPainStart);
	g_pServerDE->WriteToMessageDWord(hWrite, m_hSavedAnim);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSavedLoop);
	SaveFloat(hWrite, m_fMaxRange);
	SaveFloat(hWrite, m_Unknown1e8);
	SaveFloat(hWrite, m_fMeleeRange);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStartForward);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDeadDone);
	SaveFloat(hWrite, m_fFadeStart);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hSpawner);

	if(m_pScript)
	{
		g_pServerDE->WriteToMessageByte(hWrite, 1);
		m_pScript->Save(hWrite);
	}
	else
		g_pServerDE->WriteToMessageByte(hWrite, 0);

	g_pServerDE->WriteToMessageString(hWrite, m_StartScript);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStartScript);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAlertGroup);
	SaveFloat(hWrite, m_fGroupAlertRange);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAlertNear);
	SaveFloat(hWrite, m_fNearAlertRange);
	SaveFloat(hWrite, m_fDamageScale08);
	SaveFloat(hWrite, m_fDamageScale02);
	SaveFloat(hWrite, m_fDamageScale04);
	SaveFloat(hWrite, m_fDamageScale10);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDeaf);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDeafToGroupAlerts);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown27e);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwType);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwEnemyTypes);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nScore);
	SaveFloat(hWrite, m_fNextAttack);
	SaveFloat(hWrite, m_fDropChance);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nDropItem);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nDropCount);
	g_pServerDE->WriteToMessageByte(hWrite, m_bJump);
	SaveFloat(hWrite, m_fLastDamage);
	SaveFloat(hWrite, m_fLastDamageEnd);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSeenPlayer);
	SaveFloat(hWrite, m_fNextLook);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLook);
	SaveFloat(hWrite, m_fLookInterval);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown2bc);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nState);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_Unknown2c4);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nSavedState);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::LoadObject   [0x10076d30]
// ----------------------------------------------------------------------- //

void CBaseMonster::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseAI::LoadObject(hRead, dwParam);

	m_bLoaded = true;
	LoadBool(hRead, &m_bStarting);
	m_fMaxHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadRef(hRead, &m_hEnemy);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vMin);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vMax);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDims);
	m_fWalkSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRunSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fBodyHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fReachedGoalDist = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadRef(hRead, &m_hPathTarget);
	m_fPathEndTime = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadVolume(hRead, &m_hLoadVolume);
	LoadVolume(hRead, &m_hLoadGoalVolume);
	LoadVolume(hRead, &m_hLoadLastVolume);
	m_fAmbientTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAmbientMin = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAmbientMax = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nPainChance = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fPainInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextPain = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fPainStart = g_pServerDE->ReadFromMessageFloat(hRead);
	m_hSavedAnim = g_pServerDE->ReadFromMessageDWord(hRead);
	LoadBool(hRead, &m_bSavedLoop);
	m_fMaxRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown1e8 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMeleeRange = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStartForward);
	LoadBool(hRead, &m_bDeadDone);
	m_fFadeStart = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hSpawner);

	if(g_pServerDE->ReadFromMessageByte(hRead) == 1)
		m_pScript->Load(hRead, m_hObject);

	strncpy(m_StartScript, g_pServerDE->ReadFromMessageString(hRead), STARTSCRIPT_LEN-1);
	m_StartScript[STARTSCRIPT_LEN-1] = 0;
	LoadBool(hRead, &m_bStartScript);
	m_bAlertGroup = g_pServerDE->ReadFromMessageByte(hRead);
	m_fGroupAlertRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAlertNear = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNearAlertRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDamageScale08 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDamageScale02 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDamageScale04 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDamageScale10 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bDeaf = g_pServerDE->ReadFromMessageByte(hRead);
	m_bDeafToGroupAlerts = g_pServerDE->ReadFromMessageByte(hRead);
	LoadBool(hRead, &m_Unknown27e);
	m_dwType = g_pServerDE->ReadFromMessageDWord(hRead);
	m_dwEnemyTypes = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nScore = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fNextAttack = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDropChance = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nDropItem = g_pServerDE->ReadFromMessageByte(hRead);
	m_nDropCount = g_pServerDE->ReadFromMessageDWord(hRead);
	LoadBool(hRead, &m_bJump);
	m_fLastDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLastDamageEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bSeenPlayer);
	m_fNextLook = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bLook);
	m_fLookInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_Unknown2bc);
	m_nState = g_pServerDE->ReadFromMessageByte(hRead);
	m_Unknown2c4 = g_pServerDE->ReadFromMessageByte(hRead);
	m_nSavedState = g_pServerDE->ReadFromMessageByte(hRead);

	if(m_nState == MSTATE_DEAD)
		g_DeadList.Add(m_hObject, true);
	m_pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
}
