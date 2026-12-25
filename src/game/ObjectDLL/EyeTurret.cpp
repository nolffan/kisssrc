// EyeTurret.cpp -- CEyeTurret, an eye in a wall that shoots, with its CEyeBall and CEyeShot.
//
// object.lto 0x10009770 to 0x1000c0a0. The names are ours, but for the names
// of the classes and of the properties.

#include "EyeTurret.h"
#include "BossCommon.h"
#include "CacheList.h"
#include "CharMgr.h"
#include "NightmareFetus.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectGroup.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "SaveLoad.h"
#include "Sound.h"

#define EYE_COS			0.258819014f		// the cosine of 75 degrees

extern ObjectCreate		g_ObjectCreate;		// 0x101558f0 (name ours)

static char *g_EyeSprites[] =
{
	"sprites/flares/eyeshot.spr",
	0
};

static char *g_EyeTextures[] =
{
	"SpriteTextures/eyeshot/eyeballglow.dtx",
	0
};

static char *g_EyeSounds[] =
{
	"sounds/environment/eyeturretpower.wav",
	"sounds/environment/eyeturretfire.wav",
	"sounds/environment/eyeturretfirehit.wav",
	"sounds/damage/splatter1.wav",
	0
};


BEGIN_CLASS(CEyeTurret)
	ADD_BOOLPROP_FLAG(BossLinked, 0, 0)
	ADD_BOOLPROP_FLAG(CanAttack, 1, 0)
	ADD_REALPROP_FLAG(OpenRadius, 128.0f, 0)
	ADD_REALPROP_FLAG(AttackRadius, 384.0f, 0)
	ADD_REALPROP_FLAG(MinAttackTime, 1.5f, 0)
	ADD_REALPROP_FLAG(MaxAttackTime, 1.5f, 0)
	ADD_REALPROP_FLAG(TurnRate, 1.5707964f, 0)
	ADD_REALPROP_FLAG(AimLag, 0.25f, 0)
	ADD_STRINGPROP_FLAG(DeathScript, "", 0)
END_CLASS_DEFAULT_FLAGS(CEyeTurret, CBaseNightmareChild, NULL, NULL, 0)

BEGIN_CLASS(CEyeBall)
END_CLASS_DEFAULT_FLAGS(CEyeBall, CBaseClass, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CEyeBall)

BEGIN_CLASS(CEyeShot)
END_CLASS_DEFAULT_FLAGS(CEyeShot, CBaseClass, NULL, NULL, CF_HIDDEN)


CEyeShot* CEyeShot::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CEyeShot");
	return (CEyeShot*)g_pServerDE->CreateObject(hClass, pStruct);
}


static DamageBar	g_EyeBar(1, 250.0f, "EyeSpawn", 4.0f);		// 0x1014f890


CEyeTurret::CEyeTurret(DBYTE nType) : CBaseNightmareChild(nType)
{
	m_hEyeBall = 0;
	m_nState = EYE_CLOSED;
	m_nMode = EYEMODE_NONE;
	m_fEndTime = 0.0f;
	m_fNextAttack = 0.0f;
	m_fFadeTime = 0.0f;
	m_bFade = false;
	m_fMaxAttackTime = m_fMinAttackTime = 1.5f;
	m_fOpenRadius = 128.0f;
	m_fAttackRadius = 384.0f;
	m_fTurnRate = MATH_HALFPI;
	m_fAimLag = 0.25f;
}


CEyeTurret::~CEyeTurret()
{
}


static inline void CacheNames(DDWORD nType, char **ppNames)
{
	while(ppNames && *ppNames)
	{
		g_CacheList.Add(nType, *ppNames);
		ppNames++;
	}
}


void CEyeTurret::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename("models/creatures/eyelids.abc");
		pCreate->SetSkinName("skins/creatures/eyeball.dtx");
		*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE | FLAG_SOLID;
		pCreate->m_pScale->x = pCreate->m_pScale->y = pCreate->m_pScale->z = 1.05f;

		PropReader props;
		bool bCanAttack, bBossLinked;
		char *pScript;

		props.GetBool(&bCanAttack, "CanAttack");
		props.GetBool(&bBossLinked, "BossLinked");
		if(bBossLinked == true)
			m_nMode = EYEMODE_BOSS;
		else if(bCanAttack == true)
			m_nMode = EYEMODE_ATTACK;
		else
			m_nMode = EYEMODE_NONE;

		props.GetFloat(&m_fOpenRadius, "OpenRadius");
		props.GetFloat(&m_fAttackRadius, "AttackRadius");
		if(m_nMode == EYEMODE_BOSS)
			m_fAttackRadius = m_fOpenRadius;
		props.GetFloat(&m_fMinAttackTime, "MinAttackTime");
		props.GetFloat(&m_fMaxAttackTime, "MaxAttackTime");

		// The class does not have these three properties: the names are
		// TurnRate, AimLag and DeathScript.
		props.GetFloat(&m_fTurnRate, "EyeTurnRate");
		props.GetFloat(&m_fAimLag, "EyeAimLag");
		props.GetString(&pScript, "DeathScriptObject");
		COPY_SCRIPTNAME(m_DeathScript, pScript)
	}

	CacheNames(1, g_EyeSprites);
	CacheNames(2, g_EyeTextures);
	CacheNames(3, g_EyeSounds);
}


void CEyeTurret::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	DVector vPos, vUp, vRight;
	DRotation rRot;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);

	g_ObjectCreate.Clear();
	g_ObjectCreate.m_pStruct->m_ObjectType = OT_MODEL;
	g_ObjectCreate.SetFilename("models/creatures/EyeCover.abc");
	g_ObjectCreate.SetSkinName("SpriteTextures/eyeshot/eyeballglow.dtx");
	*g_ObjectCreate.m_pFlags = 0x20;
	*g_ObjectCreate.m_pPos = vPos;
	*g_ObjectCreate.m_pRotation = rRot;
	*g_ObjectCreate.m_pFlags2 = 0x60;
	*g_ObjectCreate.m_pScale = DVector(1.025f, 1.025f, 1.025f);

	BaseClass *pCover = (BaseClass*)g_pServerDE->CreateObject(g_pServerDE->GetClass("CBaseClass"), &g_ObjectCreate);
	if(pCover)
	{
		m_hCover = pCover->m_hObject;
		if(m_hCover)
		{
			g_pPhysicsLT->SetClipToFlags(m_hCover, 0);
			g_pPhysicsLT->SetClipFlags(m_hCover, 0);
		}
	}

	if(m_nMode == EYEMODE_BOSS)
		m_fHealth = 250.0f;
	else
	{
		m_fHealth = 180.0f;
		g_EyeBar.m_fMax = 180.0f;
	}

	g_pServerDE->SetObjectUserFlags2(m_hObject, 0x48000000);

	DVector vMin(-16.0f, -16.0f, -16.0f);
	DVector vMax(16.0f, 16.0f, 16.0f);
	g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	SetClipToFlags(0x2000);
	SetClipFlags(0x40);

	g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &m_vForward);
	CEyeBall *pBall = CEyeBall::Spawn(&vPos, &rRot);
	if(pBall)
	{
		pBall->SetRotation(&rRot);
		m_hEyeBall = pBall->m_hObject;
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
}


void CEyeTurret::Update()
{
	if(m_nMode == EYEMODE_BOSS && !m_hFetus.m_hObject)
		FindFetus();

	float fTime = g_pServerDE->GetTime();
	m_fDelta = fTime - m_fTime;
	m_fTime = fTime;

	switch(m_nState)
	{
		case EYE_OPENING:
			UpdateOpening();
			break;
		case EYE_OPEN:
			UpdateOpen();
			break;
		case EYE_CLOSING:
			UpdateClosing();
			break;
		case EYE_CLOSED:
			UpdateClosed();
			break;
		case EYE_ATTACK:
			UpdateAttack();
			break;
	}
}


void CEyeTurret::StartOpening()
{
	m_nState = EYE_OPENING;
	m_fEndTime = g_pServerDE->GetTime() + 0.6f;
	HMODELANIM hAnim = g_pServerDE->GetAnimIndex(m_hObject, "Open");
	g_pServerDE->SetModelAnimation(m_hObject, hAnim);
	g_pServerDE->SetModelLooping(m_hObject, DFALSE);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CEyeTurret::StartOpen()
{
	m_nState = EYE_OPEN;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CEyeTurret::StartClosing()
{
	m_nState = EYE_CLOSING;
	m_fEndTime = g_pServerDE->GetTime() + 0.6f;
	HMODELANIM hAnim = g_pServerDE->GetAnimIndex(m_hObject, "Close");
	g_pServerDE->SetModelAnimation(m_hObject, hAnim);
	g_pServerDE->SetModelLooping(m_hObject, DFALSE);
	HideCover();
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CEyeTurret::StartClosed()
{
	DRotation rRot;

	m_nState = EYE_CLOSED;
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	CEyeBall *pBall = CEyeBall::FromHandle(m_hEyeBall);
	if(pBall)
		pBall->SetRotation(&rRot);
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
}


HOBJECT CEyeTurret::FindNearestPlayer()
{
	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	HOBJECT hNearest = 0;
	float fNearest = 100000000.0f;
	DVector vPos, vPlayer;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	while(hPlayer)
	{
		g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
		float fDist = VEC_DISTSQR(vPos, vPlayer);
		if(fDist < fNearest)
		{
			fNearest = fDist;
			hNearest = hPlayer;
		}
		hPlayer = g_pCharMgr->GetNext(0);
	}
	return hNearest;
}


void CEyeTurret::UpdateClosed()
{
	HOBJECT hPlayer = FindNearestPlayer();
	if(hPlayer)
	{
		DVector vPos, vPlayer, vDir;

		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
		VEC_SUB(vDir, vPlayer, vPos);
		float fDist = VEC_MAG(vDir);
		float fInv = 1.0f / fDist;
		vDir.x *= fInv;
		vDir.y *= fInv;
		vDir.z *= fInv;
		if(fDist <= m_fOpenRadius && VEC_DOT(vDir, m_vForward) >= EYE_COS)
		{
			StartOpening();
			return;
		}
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
}


void CEyeTurret::UpdateClosing()
{
	CEyeBall *pBall = CEyeBall::FromHandle(m_hEyeBall);
	if(pBall)
	{
		DRotation rRot;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		pBall->TurnToRotation(&rRot, m_fTurnRate, m_fDelta);
	}

	if(g_pServerDE->GetTime() >= m_fEndTime)
	{
		StartClosed();
		return;
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CEyeTurret::UpdateOpen()
{
	if(m_hCover && m_bFade == true)
	{
		DRotation rRot;

		float fLeft = m_fFadeTime - g_pServerDE->GetTime();
		float r, g, b, a;
		g_pServerDE->GetObjectColor(m_hCover, &r, &g, &b, &a);
		a = fLeft * 4.0f;
		a *= 0.75f;
		g_pServerDE->SetObjectColor(m_hCover, r, g, b, a);
		DDWORD dwFlags = GetFlags(m_hCover);
		if(a <= 0.01f)
		{
			dwFlags &= ~FLAG_VISIBLE;
			m_bFade = false;
		}
		else
			dwFlags |= FLAG_VISIBLE;
		SetFlags(m_hCover, dwFlags);

		if(m_hEyeBall)
		{
			g_pServerDE->GetObjectRotation(m_hEyeBall, &rRot);
			g_pServerDE->SetObjectRotation(m_hCover, &rRot);
		}
	}

	HOBJECT hPlayer = FindNearestPlayer();
	if(hPlayer)
	{
		DVector vPos, vPlayer, vDir;

		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
		VEC_SUB(vDir, vPlayer, vPos);
		float fDist = VEC_MAG(vDir);
		float fInv = 1.0f / fDist;
		vDir.x *= fInv;
		vDir.y *= fInv;
		vDir.z *= fInv;
		if((fDist > m_fOpenRadius || VEC_DOT(vDir, m_vForward) < EYE_COS) && m_nMode != EYEMODE_BOSS)
		{
			StartClosing();
			return;
		}

		// Retail does not use m_fAttackRadius here.
		if(fDist <= m_fOpenRadius)
		{
			CEyeBall *pBall = CEyeBall::FromHandle(m_hEyeBall);
			if(pBall)
				pBall->TurnToPoint(&vPlayer, m_fTurnRate, m_fDelta, &m_vAim);
			if(g_pServerDE->GetTime() >= m_fNextAttack && m_nMode != EYEMODE_NONE)
				StartAttack(hPlayer);
		}
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CEyeTurret::UpdateOpening()
{
	HOBJECT hPlayer = FindNearestPlayer();
	if(hPlayer)
	{
		DVector vPos, vPlayer;

		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
		CEyeBall *pBall = CEyeBall::FromHandle(m_hEyeBall);
		if(pBall)
			pBall->TurnToPoint(&vPlayer, m_fTurnRate * 2.0f, m_fDelta, &m_vAim);
	}

	if(g_pServerDE->GetTime() >= m_fEndTime)
	{
		StartOpen();
		return;
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CEyeTurret::UpdateAttack()
{
	if(m_hCover && m_bFade == true)
	{
		DRotation rRot;

		SetFlags(m_hCover, GetFlags(m_hCover) | FLAG_VISIBLE);
		float fLeft = m_fFadeTime - g_pServerDE->GetTime();
		float r, g, b, a;
		g_pServerDE->GetObjectColor(m_hCover, &r, &g, &b, &a);
		a = 1.0f - fLeft;
		g_pServerDE->SetObjectColor(m_hCover, r, g, b, a * 0.75f);
		if(a >= 0.75f)
			m_bFade = false;

		if(m_hEyeBall)
		{
			g_pServerDE->GetObjectRotation(m_hEyeBall, &rRot);
			g_pServerDE->SetObjectRotation(m_hCover, &rRot);
		}
	}

	HOBJECT hPlayer = FindNearestPlayer();
	if(hPlayer)
	{
		DVector vPos, vPlayer;

		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
		CEyeBall *pBall = CEyeBall::FromHandle(m_hEyeBall);
		if(pBall)
			pBall->TurnToPoint(&vPlayer, m_fTurnRate, m_fDelta, &m_vAim);
	}

	if(g_pServerDE->GetTime() >= m_fEndTime)
	{
		Shoot();
		return;
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CEyeTurret::HideCover()
{
	if(m_hCover)
		SetFlags(m_hCover, GetFlags(m_hCover) & ~FLAG_VISIBLE);
}


void CEyeTurret::ShowCover()
{
	if(m_hCover)
		SetFlags(m_hCover, GetFlags(m_hCover) | FLAG_VISIBLE);
}


void CEyeTurret::StartAttack(HOBJECT hTarget)
{
	m_hTarget.Set(hTarget);
	m_bFade = true;
	m_fEndTime = m_fFadeTime = g_pServerDE->GetTime() + 1.0f;
	m_nState = EYE_ATTACK;
	if(m_hCover)
	{
		ShowCover();
		g_pServerDE->SetObjectColor(m_hCover, 1.0f, 1.0f, 1.0f, 0.0f);
	}

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	SoundInfo sound;
	sound.Play3D(g_EyeSounds[0], &vPos, 1, 2, 0);
}


void CEyeTurret::Shoot()
{
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	if(CEyeShot::Spawn(m_hObject, m_hObject, &vPos, &m_vAim, 1000.0f, 20.0f))
	{
		SoundInfo sound;
		sound.Play3D(g_EyeSounds[1], &vPos, 1, 2, 0);
	}
	HideCover();
	m_fFadeTime = g_pServerDE->GetTime() + 0.25f;
	m_bFade = true;
	StartOpen();
	m_fNextAttack = Random(m_fMinAttackTime, m_fMaxAttackTime) + g_pServerDE->GetTime();
}


void CEyeTurret::Unknown20(DamageInfo *pDamage)
{
	if(m_nState == EYE_CLOSING || m_nState == EYE_CLOSED || m_nState == EYE_DEAD)
		return;

	m_fHealth -= pDamage->m_fDamage;
	ShowDamageBar(&m_hObject, m_fHealth, &g_EyeBar);
	if(m_fHealth <= 0.0f)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		DVector vMin(-1.0f, -1.0f, -1.0f);
		DVector vMax(1.0f, 1.0f, 1.0f);

		int nGibs = RandomInt(1, 3);
		for(int i=0; i < nGibs; i++)
		{
			DRotation rRot, rGib;
			DVector vUp, vRight, vVel;
			g_pServerDE->GetObjectRotation(m_hObject, &rRot);
			SpreadRotation(&rRot, &rGib, MATH_PI);
			g_pServerDE->GetRotationVectors(&rGib, &vUp, &vRight, &vVel);
			vVel.x *= Random(50.0f, 500.0f);
			vVel.y *= Random(50.0f, 500.0f);
			vVel.z *= Random(50.0f, 500.0f);
			AddGib(m_hObject, &vPos, &vMin, &vMax, &vVel, 1.0f, 3.0f, 1, true);
		}

		ShowDamageBar(&m_hObject, 0.0f, &g_EyeBar);
		HideDamageBar(&m_hObject);
		g_pServerDE->SetModelFilenames(m_hEyeBall, "models/creatures/eyeball.abc", "skins/creatures/eyeballdamage.dtx");
		HideCover();

		SoundInfo sound;
		sound.Play3D(g_EyeSounds[3], &vPos, 1, 2, 0);

		if(m_nMode == EYEMODE_BOSS && m_hFetus.m_hObject)
		{
			CNightmareFetus *pFetus = CNightmareFetus::FromHandle(m_hFetus.m_hObject);
			if(pFetus)
			{
				EyeCount *pCount = pFetus->m_Eyes.Find(m_GroupName);
				if(pCount)
				{
					pCount->m_nCount--;
					if(pCount->m_nCount == 0)
					{
						pFetus->m_Eyes.Remove(m_GroupName);
						if(!pFetus->m_Eyes.m_pFirst)
							pFetus->OnEyesDead();
					}
				}
			}
		}

		ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
		if(pGroup)
			pGroup->AddDead();
		if(m_DeathScript[0])
			RunScriptObject(m_DeathScript);
		m_nState = EYE_DEAD;
	}
}


void CEyeTurret::FindFetus()
{
	ObjectList *pList = g_pServerDE->FindNamedObjects("CNightmareFetus0");
	if(pList && pList->m_pFirstLink && pList->m_nInList > 0)
	{
		ObjectLink *pLink = pList->m_pFirstLink;
		if(pLink)
		{
			m_hFetus.Set(pLink->m_hObject);
			CNightmareFetus *pFetus = CNightmareFetus::FromHandle(m_hFetus.m_hObject);
			if(pFetus)
			{
				EyeCount *pCount = pFetus->m_Eyes.Add(m_GroupName);
				if(pCount)
					pCount->m_nCount++;
			}
		}
		g_pServerDE->RelinquishList(pList);
		return;
	}

	g_pServerDE->RelinquishList(pList);
	m_hFetus.Clear();
}


EyeCount* EyeCountList::Add(char *pName)
{
	EyeCount *pCount = Find(pName);
	if(pCount)
		return pCount;

	pCount = new EyeCount(pName);
	if(!pCount)
		return pCount;
	pCount->m_pNext = m_pFirst;
	m_pFirst = pCount;
	return pCount;
}


void CEyeTurret::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMode);
	SaveFloat(hWrite, m_fHealth);
	SaveFloat(hWrite, m_fTime);
	SaveFloat(hWrite, m_fDelta);
	SaveFloat(hWrite, m_fEndTime);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vForward);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAim);
	SaveFloat(hWrite, m_fTurnRate);
	SaveFloat(hWrite, m_fNextAttack);
	SaveFloat(hWrite, m_fMinAttackTime);
	SaveFloat(hWrite, m_fMaxAttackTime);
	SaveFloat(hWrite, m_fFadeTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFade);
	SaveFloat(hWrite, m_fAimLag);
	SaveFloat(hWrite, m_fAttackRadius);
	SaveFloat(hWrite, m_fOpenRadius);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTarget);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hEyeBall);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hCover);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hFetus);
	g_pServerDE->WriteToMessageString(hWrite, m_DeathScript);
}


static inline HOBJECT LoadHandle(HMESSAGEREAD hRead)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	return hObject;
}


void CEyeTurret::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nMode = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDelta = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vForward);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAim);
	m_fTurnRate = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextAttack = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMinAttackTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMaxAttackTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fFadeTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bFade = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fAimLag = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAttackRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fOpenRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_hTarget.Set(LoadHandle(hRead));
	m_hEyeBall = LoadHandle(hRead);
	m_hCover = LoadHandle(hRead);
	m_hFetus.Set(LoadHandle(hRead));
	strcpy(m_DeathScript, g_pServerDE->ReadFromMessageString(hRead));
}


void CEyeBall::TurnToPoint(DVector *pPoint, float fRate, float fTime, DVector *pDir)
{
	DVector vPos, vTo, vUp, vRight, vForward;
	DRotation rRot;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	VEC_SUB(vTo, *pPoint, vPos);
	VEC_NORM(vTo);
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);
	TurnDirection(&vForward, &vTo, fRate, fTime, pDir);
	g_pServerDE->AlignRotation(&rRot, pDir, 0);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);
}


CEyeBall* CEyeBall::Spawn(DVector *pPos, DRotation *pRot)
{
	ObjectCreate create;

	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;
	return Create(&create);
}


void CEyeBall::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	pCreate->SetFilename("models/creatures/eyeball.abc");
	pCreate->SetSkinName("skins/creatures/eyeball.dtx");
	*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE;
}


// The model of the ball looks along the second vector of the rotation that it gets.
void CEyeBall::SetRotation(DRotation *pRot)
{
	DVector vUp, vRight, vForward;
	DRotation rRot;

	g_pServerDE->GetRotationVectors(pRot, &vUp, &vRight, &vForward);
	g_pServerDE->AlignRotation(&rRot, &vUp, 0);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);
}


void CEyeBall::TurnToRotation(DRotation *pRot, float fRate, float fTime)
{
	DVector vTo, vRight, vUnused, vUp, vForward, vDir;
	DRotation rRot, rNew;

	g_pServerDE->GetRotationVectors(pRot, &vTo, &vRight, &vUnused);
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);
	TurnDirection(&vForward, &vTo, fRate, fTime, &vDir);
	g_pServerDE->AlignRotation(&rNew, &vDir, 0);
	g_pServerDE->SetObjectRotation(m_hObject, &rNew);
}


CEyeShot::CEyeShot() : CBaseClass(OT_NORMAL)
{
	m_fDamage = 20.0f;
	m_hOwner = 0;
	m_hOwner2 = 0;
}


CEyeShot::~CEyeShot()
{
}


CEyeShot* CEyeShot::Spawn(HOBJECT hOwner, HOBJECT hOwner2, DVector *pPos, DVector *pDir, float fSpeed, float fDamage)
{
	g_ObjectCreate.Clear();
	*g_ObjectCreate.m_pPos = *pPos;

	CEyeShot *pShot = Create(&g_ObjectCreate);
	if(pShot)
	{
		DVector vVel;
		VEC_MULSCALAR(vVel, *pDir, fSpeed);
		g_pServerDE->Physics()->SetVelocity(pShot->m_hObject, &vVel);
		pShot->m_fDamage = fDamage;
		pShot->m_hOwner = hOwner;
		pShot->m_hOwner2 = hOwner2;
	}
	return pShot;
}


void CEyeShot::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_SPRITE;
	pCreate->SetFilename("sprites/flares/eyeshot.spr");
	*pCreate->m_pFlags = 0x12013;
	*pCreate->m_pScale = DVector(0.3f, 0.3f, 0.3f);
}


void CEyeShot::InitialUpdate(int nType)
{
	g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 0.65f);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	ObjectMessage msg(this);
	msg.WriteByte(0x5d);
	msg.SetSFXMessage();
}


void CEyeShot::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;

	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
	{
		DebugPrintf("CBaseProjectile::TouchNotify: NULL object");
		return;
	}
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
	{
		DebugPrintf("CBaseProjectile::TouchNotify: invalid plane");
		return;
	}
	if(info.m_hObject == m_hOwner || info.m_hObject == m_hOwner2)
		return;

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	if(info.m_hObject != g_pServerDE->GetWorldObject())
	{
		HOBJECT hHit = info.m_hObject;
		CBaseClass *pObject = CBaseClass::FromHandle(hHit);
		if(pObject && pObject->Unknown22() == true)
		{
			DVector vDir;
			g_pServerDE->Physics()->GetVelocity(m_hObject, &vDir);
			VEC_NORM(vDir);

			DamageInfo damage(m_hOwner2, m_hObject);
			damage.m_fDamage = Random(m_fDamage * 0.5f, m_fDamage);
			damage.m_vDir = vDir;
			damage.m_vPos = vPos;
			damage.m_nType = 0x800;
			damage.m_Unknown28 = 0x1e;
			pObject->Unknown20(&damage);
		}
	}

	SoundInfo sound;
	sound.Play3D(g_EyeSounds[2], &vPos, 1, 2, 0);
	g_pServerDE->RemoveObject(m_hObject);
}
