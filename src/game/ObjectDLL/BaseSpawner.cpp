// BaseSpawner.cpp -- CBaseSpawner, which makes objects of one class.
//
// object.lto 0x100d45d0 to 0x100d5c10.

#include <math.h>
#include "BaseSpawner.h"
#include "CharMgr.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectGroup.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "Trace.h"
#include "../Shared/MsgIds.h"

bool	CheckMiscFlags(int nDifficulty, DDWORD dwFlags);	// 0x100f9000
DBOOL	TraceFilterObject(HOBJECT hObject, void *pUserData);	// 0x10102730: all, but not pUserData

extern int	g_nDifficulty;				// 0x1015b678


BEGIN_CLASS(CBaseSpawner)
	ADD_LONGINTPROP_FLAG(MaxSpawnOverLifetime, 5, 0)
	ADD_LONGINTPROP_FLAG(MaxSpawnAtOnce, 2, 0)
	ADD_REALPROP_FLAG(MinTimeBetweenSpawns, 10.0f, 0)
	ADD_REALPROP_FLAG(MaxTimeBetweenSpawns, 10.0f, 0)
	ADD_STRINGPROP_FLAG(SpawnClass, "CHeadless", 0)
	ADD_STRINGPROP_FLAG(SpawnGroup, "", 0)
	ADD_ROTATIONPROP_FLAG(SpawnFacing, 0)
	ADD_REALPROP_FLAG(SpawnVelocity, 500.0f, 0)
	ADD_BOOLPROP_FLAG(UseActiveRadius, 1, 0)
	ADD_REALPROP_FLAG(ActiveRadius, 1024.0f, 0)
	ADD_BOOLPROP_FLAG(ActivatorVisible, 0, 0)
	ADD_BOOLPROP_FLAG(SpawnOutOfView, 0, 0)
	ADD_BOOLPROP_FLAG(StartWhenLooking, 0, 0)
	ADD_REALPROP_FLAG(WhenLookingTimeOut, 10.0f, 0)
	ADD_PROP_FLAG(MiscFlags, PT_UNKNOWN9, 7.0f, 0, 0)
	ADD_BOOLPROP_FLAG(Retrigger, 0, 0)
	ADD_BOOLPROP_FLAG(DoSpawnEffect, 0, 0)
END_CLASS_DEFAULT_FLAGS(CBaseSpawner, CBaseClass, NULL, NULL, 0)


static NamedList<CBaseSpawner>	s_List(128);		// 0x1015b750


static void AddToList(CBaseSpawner *pSpawner)		// 0x100d4680
{
	s_List.Add(pSpawner);
}


inline bool CompareName(char *pName, CBaseSpawner *pSpawner)		// 0x100d5be0
{
	if(pName && pSpawner)
		return stricmp(pName, pSpawner->m_Name) == 0;
	return false;
}


CBaseSpawner* CBaseSpawner::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()		// 0x100d4710
{
	s_List.Clear();
}


static ResetFunction	s_Reset(ClearList);			// 0x1015b748


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::CBaseSpawner   [0x100d4740]
// ----------------------------------------------------------------------- //

CBaseSpawner::CBaseSpawner(DBYTE nType) : CBaseClass(nType)
{
	m_nSpawned = 0;
	m_bRemove = false;
	m_bActive = false;
	m_hActivator = 0;
	m_bUseActiveRadius = true;
	m_fActiveRadiusSqr = 1048576.0f;
	m_bActivatorVisible = false;
	m_bSpawnOutOfView = false;
	m_bStartWhenLooking = false;
	m_bStarted = false;
	m_SpawnClass[0] = 0;
	m_SpawnGroup[0] = 0;
	m_fActivateTime = 0.0f;
	m_fLookingTimeOut = 30.0f;
	m_bLooking = true;
	m_bVisible = false;
	m_fDistSqr = 1048577.0f;
	m_nAlive = 0;
	m_bRetrigger = false;
	m_bDoSpawnEffect = false;
}


CBaseSpawner::~CBaseSpawner()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::PreCreate   [0x100d4810]
// ----------------------------------------------------------------------- //

void CBaseSpawner::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		pCreate->SetFilename("");
		pCreate->SetSkinName("");
		*pCreate->m_pFlags = 0;
	}

	if(nType == 1)
	{
		PropReader props;

		props.GetFloat(&m_fMinTime, "MinTimeBetweenSpawns");
		if(m_fMinTime < 0.0f)
			m_fMinTime = 0.0f;

		props.GetFloat(&m_fMaxTime, "MaxTimeBetweenSpawns");
		if(m_fMaxTime <= 0.0f)
			m_fMaxTime = 0.001f;

		props.GetLong((long*)&m_nMaxAlive, "MaxSpawnAtOnce");
		props.GetLong((long*)&m_nMaxSpawned, "MaxSpawnOverLifetime");

		char *pClass;
		props.GetString(&pClass, "SpawnClass");
		if(pClass)
		{
			if(strlen(pClass) > SPAWNCLASS_LEN)
			{
				PrintAll("SpawnClass for %s is longer than %i characters.  Spawner removed.", pCreate->m_pName, SPAWNCLASS_LEN);
				m_bRemove = true;
			}
			strncpy(m_SpawnClass, pClass, SPAWNCLASS_LEN-1);
			m_SpawnClass[SPAWNCLASS_LEN-1] = 0;
		}

		char *pGroup;
		props.GetString(&pGroup, "SpawnGroup");
		if(pGroup)
		{
			if(strlen(pGroup) > SPAWNGROUP_LEN)
			{
				PrintAll("SpawnGroup for %s is longer than %i characters.  Spawner removed.", pCreate->m_pName, SPAWNGROUP_LEN);
				m_bRemove = true;
			}
			strncpy(m_SpawnGroup, pGroup, SPAWNGROUP_LEN-1);
			m_SpawnGroup[SPAWNGROUP_LEN-1] = 0;
		}

		props.GetRotation(&m_rSpawnFacing, "SpawnFacing");

		DRotation rRot;
		DVector vUp, vRight;
		props.GetRotation(&rRot, "Rotation");
		g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &m_vForward);

		props.GetFloat(&m_fSpawnVelocity, "SpawnVelocity");
		props.GetByte(&m_bUseActiveRadius, "UseActiveRadius");
		props.GetFloat(&m_fActiveRadiusSqr, "ActiveRadius");
		m_fActiveRadiusSqr *= m_fActiveRadiusSqr;
		props.GetByte(&m_bActivatorVisible, "ActivatorVisible");
		props.GetByte(&m_bSpawnOutOfView, "SpawnOutOfView");
		props.GetByte(&m_bStartWhenLooking, "StartWhenLooking");
		if(m_bSpawnOutOfView == 1 && m_bStartWhenLooking == 1)
		{
			PrintAll("SpawnOutOfView and StartWhenLooking are mutually exclusive on BaseSpawner %s.", pCreate->m_pName);
			m_bRemove = true;
		}
		props.GetFloat(&m_fLookingTimeOut, "WhenLookingTimeOut");

		long nMiscFlags = 0;
		props.GetLong(&nMiscFlags, "MiscFlags");
		if(!CheckMiscFlags(g_nDifficulty, nMiscFlags))
			*pCreate->m_pUnknown04 |= 2;

		char *pName;
		props.GetString(&pName, "Name");
		if(pName)
		{
			strncpy(m_Name, pName, SPAWNNAME_LEN-1);
			m_Name[SPAWNNAME_LEN-1] = 0;
		}
		else
			PrintAll("CBaseSpawner has no name!");

		props.GetByte(&m_bRetrigger, "Retrigger");
		props.GetByte(&m_bDoSpawnEffect, "DoSpawnEffect");
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::InitialUpdate   [0x100d4be0]
//	NOTE:		Makes one object and removes it. Thus the engine loads its files.
// ----------------------------------------------------------------------- //

void CBaseSpawner::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	if(nType != 3)
	{
		HOBJECT hObject = Spawn();
		if(hObject)
		{
			OnObjectDead(hObject);
			g_pServerDE->RemoveObject(hObject);
			g_pObjectGroupMgr->RemoveObject(hObject);
		}

		m_nSpawned = 0;
		g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::SpawnAt   [0x100d4ce0]
// ----------------------------------------------------------------------- //

HOBJECT CBaseSpawner::SpawnAt(DVector *pPos)
{
	HCLASS hClass = g_pServerDE->GetClass(m_SpawnClass);
	if(!hClass)
	{
		PrintAll("Could not spawn object of type \"%s\", check the spelling and capitalization.", m_SpawnClass);
		return 0;
	}

	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	VEC_COPY(create.m_Pos, *pPos);

	CBaseClass *pObject = (CBaseClass*)g_pServerDE->CreateObject(hClass, &create);
	if(!pObject)
		return 0;

	HOBJECT hObject = pObject->m_hObject;

	DVector vVel;
	VEC_MULSCALAR(vVel, m_vForward, m_fSpawnVelocity);
	g_pServerDE->SetVelocity(hObject, &vVel);
	g_pServerDE->SetObjectRotation(hObject, &m_rSpawnFacing);
	g_pServerDE->SetObjectPos(hObject, pPos);
	pObject->SetGroup(m_SpawnGroup);
	m_nAlive++;
	m_nSpawned++;
	return hObject;
}


HOBJECT CBaseSpawner::Spawn()		// 0x100d4e90
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	return SpawnAt(&vPos);
}


void CBaseSpawner::OnObjectDead(HOBJECT hObject)
{
	m_nAlive--;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::Update   [0x100d4ed0]
// ----------------------------------------------------------------------- //

void CBaseSpawner::Update()
{
	if(m_bRemove == 1)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	CheckActivator();
	bool bSpawn = CanSpawn();
	if(bSpawn == true)
	{
		m_bStarted = true;
		HOBJECT hObject = Spawn();
		if(m_bDoSpawnEffect == 1)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(hObject, &vPos);
			SpawnEffect(&vPos);
		}
	}

	if(m_nSpawned >= m_nMaxSpawned || m_bRetrigger)
	{
		m_bActive = false;
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
		return;
	}

	if(m_bStartWhenLooking == 1 && !bSpawn && !m_bStarted)
	{
		g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
		return;
	}

	::SetNextUpdate(m_hObject, Random(m_fMinTime, m_fMaxTime));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::ObjectMessageFn   [0x100d4fe0]
// ----------------------------------------------------------------------- //

DDWORD CBaseSpawner::ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead)
{
	if(g_pServerDE)
	{
		switch(messageID)
		{
			case MID_TRIGGER:
			{
				HOBJECT hActivator = g_pServerDE->ReadFromMessageObject(hRead);
				if(!m_bActive)
				{
					if(hActivator)
					{
						Activate();
						m_hActivator = hActivator;
					}
				}
				else
					Deactivate();
			}
			break;
		}
	}

	return CBaseClass::ObjectMessageFn(hSender, messageID, hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::CheckActivator   [0x100d5050]
//	PURPOSE:	Finds the values for CanSpawn.
// ----------------------------------------------------------------------- //

void CBaseSpawner::CheckActivator()
{
	m_bLooking = true;
	if((m_bSpawnOutOfView == 1 && m_hActivator) || (m_bStartWhenLooking == 1 && m_hActivator))
	{
		DRotation rRot;
		DVector vUp, vRight, vForward, vPos, vDir;
		g_pServerDE->GetObjectRotation(m_hActivator, &rRot);
		g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);
		VEC_NORM(vForward);
		g_pServerDE->GetObjectPos(m_hActivator, &vPos);
		g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
		vDir = vPos - m_vPos;
		VEC_NORM(vDir);
		if(VEC_DOT(vDir, vForward) > 0.0f)
			m_bLooking = false;
	}

	m_fDistSqr = 0.0f;
	if(m_bUseActiveRadius == 1 && m_hActivator)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hActivator, &vPos);
		VEC_SUB(vPos, vPos, m_vPos);
		m_fDistSqr = VEC_MAGSQR(vPos);
	}

	m_bVisible = false;
	if(m_bActivatorVisible == 1 && m_hActivator)
	{
		TraceInfo trace;
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hActivator, &vPos);
		g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
		TraceLine(m_vPos, vPos, IGNORE_NONSOLID | INTERSECT_HPOLY | INTERSECT_OBJECTS, TraceFilterObject, m_hObject, 1, &trace);
		if(trace.m_fFraction == 1.0f || trace.m_hObject == m_hActivator)
			m_bVisible = true;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::CanSpawn   [0x100d53e0]
//	NOTE:		Retail compares the time of the activation, not the time
//				since the activation, with the limit.
// ----------------------------------------------------------------------- //

bool CBaseSpawner::CanSpawn()
{
	if(m_bStartWhenLooking == 1 && !m_bLooking && !m_bStarted)
	{
		if(m_fActivateTime >= m_fLookingTimeOut)
		{
			m_bActive = false;
			g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
		}
		return false;
	}

	if((m_bUseActiveRadius == 1 && m_fDistSqr < m_fActiveRadiusSqr) || !m_bUseActiveRadius)
	{
		if((m_bActivatorVisible == 1 && m_bVisible == 1) || !m_bActivatorVisible)
		{
			if((m_bSpawnOutOfView == 1 && !m_bLooking) || !m_bSpawnOutOfView)
			{
				if(m_nAlive < m_nMaxAlive)
					return true;
			}
		}
	}

	return false;
}


void CBaseSpawner::Activate()		// 0x100d5490
{
	m_bActive = true;
	m_fActivateTime = g_pServerDE->GetTime();
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	m_hActivator = g_pCharMgr->GetFirst(0);
}


void CBaseSpawner::Deactivate()		// 0x100d54e0
{
	m_bActive = false;
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	m_hActivator = 0;
}


void CBaseSpawner::SpawnEffect(DVector *pPos)		// 0x100d5510
{
	ObjectMessage msg(0);
	msg.WriteObject(0);
	msg.WriteByte(0x39);
	msg.WriteCompPos(*pPos);
	msg.SendToAll(MID_SFX);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::SaveObject   [0x100d5590]
// ----------------------------------------------------------------------- //

void CBaseSpawner::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nAlive);
	SaveFloat(hWrite, m_fMinTime);
	SaveFloat(hWrite, m_fMaxTime);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMaxAlive);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMaxSpawned);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nSpawned);
	g_pServerDE->WriteToMessageString(hWrite, m_SpawnClass);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_rSpawnFacing);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vForward);
	SaveFloat(hWrite, m_fSpawnVelocity);
	g_pServerDE->WriteToMessageString(hWrite, m_Unknown0ac);
	g_pServerDE->WriteToMessageString(hWrite, m_SpawnGroup);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRemove);
	g_pServerDE->WriteToMessageByte(hWrite, m_bActive);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hActivator);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUseActiveRadius);
	SaveFloat(hWrite, m_fActiveRadiusSqr);
	g_pServerDE->WriteToMessageByte(hWrite, m_bActivatorVisible);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSpawnOutOfView);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStartWhenLooking);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStarted);
	g_pServerDE->WriteToMessageByte(hWrite, m_bVisible);
	SaveFloat(hWrite, m_fDistSqr);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLooking);
	SaveFloat(hWrite, m_fActivateTime);
	SaveFloat(hWrite, m_fLookingTimeOut);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRetrigger);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDoSpawnEffect);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseSpawner::LoadObject   [0x100d57f0]
// ----------------------------------------------------------------------- //

void CBaseSpawner::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	char *pText;
	HOBJECT hObject = 0;
	m_nAlive = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fMinTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMaxTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nMaxAlive = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nMaxSpawned = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nSpawned = g_pServerDE->ReadFromMessageDWord(hRead);
	pText = g_pServerDE->ReadFromMessageString(hRead);
	strncpy(m_SpawnClass, pText, SPAWNCLASS_LEN-1);
	m_SpawnClass[SPAWNCLASS_LEN-1] = 0;
	g_pServerDE->ReadFromMessageRotation(hRead, &m_rSpawnFacing);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vForward);
	m_fSpawnVelocity = g_pServerDE->ReadFromMessageFloat(hRead);
	pText = g_pServerDE->ReadFromMessageString(hRead);
	strncpy(m_Unknown0ac, pText, SPAWNNAME_LEN-1);
	m_Unknown0ac[SPAWNNAME_LEN-1] = 0;
	pText = g_pServerDE->ReadFromMessageString(hRead);
	strncpy(m_SpawnGroup, pText, SPAWNGROUP_LEN-1);
	m_SpawnGroup[SPAWNGROUP_LEN-1] = 0;
	m_bRemove = g_pServerDE->ReadFromMessageByte(hRead);
	m_bActive = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hActivator = hObject;
	m_bUseActiveRadius = g_pServerDE->ReadFromMessageByte(hRead);
	m_fActiveRadiusSqr = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bActivatorVisible = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	m_bSpawnOutOfView = g_pServerDE->ReadFromMessageByte(hRead);
	m_bStartWhenLooking = g_pServerDE->ReadFromMessageByte(hRead);
	m_bStarted = g_pServerDE->ReadFromMessageByte(hRead);
	m_bVisible = g_pServerDE->ReadFromMessageByte(hRead);
	m_fDistSqr = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bLooking = g_pServerDE->ReadFromMessageByte(hRead);
	m_fActivateTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLookingTimeOut = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bRetrigger = g_pServerDE->ReadFromMessageByte(hRead);
	m_bDoSpawnEffect = g_pServerDE->ReadFromMessageByte(hRead);
	pText = g_pServerDE->ReadFromMessageString(hRead);
	strncpy(m_Name, pText, SPAWNNAME_LEN-1);
	m_Name[SPAWNNAME_LEN-1] = 0;

	// This loads the files of the object, as in InitialUpdate.
	int nSpawned = m_nSpawned;
	HOBJECT hSpawned = Spawn();
	if(hSpawned)
	{
		OnObjectDead(hSpawned);
		g_pServerDE->RemoveObject(hSpawned);
		g_pObjectGroupMgr->RemoveObject(hSpawned);
	}
	m_nSpawned = nSpawned;
}
