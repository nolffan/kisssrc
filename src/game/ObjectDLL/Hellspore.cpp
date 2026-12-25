// Hellspore.cpp -- CHellspore, a plant that shoots.
//
// object.lto 0x1003c4f0 to 0x1003d400.

#include <windows.h>
#include "Hellspore.h"
#include "BaseAI.h"
#include "BossCommon.h"
#include "CacheList.h"
#include "Damage.h"
#include "LevelStats.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "ServerShell.h"
#include "Sound.h"
#include "TriggerBrush.h"


BEGIN_CLASS(CHellspore)
	ADD_REALPROP_FLAG(Speed, 750.0f, 0)
END_CLASS_DEFAULT_FLAGS(CHellspore, CBaseClass, NULL, NULL, 0)


BEGIN_CLASS(CProjectileHellspore)
END_CLASS_DEFAULT_FLAGS(CProjectileHellspore, CBaseClass, NULL, NULL, CF_HIDDEN)


#define HELLSPORE_LIFETIME		4.0f

extern ObjectCreate		g_ObjectCreate;		// 0x101558f0 (name ours)

static HMODELANIM	s_hAmbient = (HMODELANIM)-1;		// 0x1012ea78
static HMODELANIM	s_hAttack = (HMODELANIM)-1;		// 0x1012ea7c

// One for each realm.
static char		*s_pSkins[] =				// 0x1012ea80
{
	"skins\\creatures\\hellspore.dtx",
	"skins\\creatures\\hellspore.dtx",
	"skins\\creatures\\hellspore.dtx",
};

static char		*s_pModels[] =				// 0x1012ea8c
{
	"models\\creatures\\hellspore.abc",
	"models\\creatures\\hellspore.abc",
	"models\\creatures\\hellspore.abc",
};

static char		*s_pSprites[] =				// 0x1012ea98
{
	"sprites/effects/hellsporew.spr",
	"sprites/effects/hellsporee.spr",
	"sprites/effects/hellsporea.spr",
	"sprites/effects/hellsporef.spr",
	"sprites/credits/lightning.spr",
};

static char		*s_pFireSound = "sounds/environment/hellsporefire.wav";	// 0x1012eaac
static char		*s_pHitSound = "sounds/environment/hellsporehit.wav";	// 0x1012eab0

static int		s_nUnknown28[] =	{2, 4, 8, 16, 30};		// 0x1012eab4: DamageInfo::m_Unknown28
static int		s_nInit = 1;								// 0x1012eac8


static NamedList<CHellspore>	s_List(50);		// 0x10152ac8


static void AddToList(CHellspore *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CHellspore *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CHellspore* CHellspore::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


// throw(): retail has no exception frame in the destructor.
static void RemoveFromList(CHellspore *pItem) throw()
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10152ac0


CHellspore::CHellspore() : CBaseClass(OT_MODEL)
{
	m_bShooting = false;
	m_Unknown74 = 0.0f;
	m_nRealm = 0;
	m_fSpeed = 750.0f;
}


CHellspore::~CHellspore()
{
	RemoveFromList(this);
}


void CHellspore::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(g_pServerShell->m_GameInfo.m_nType)
	{
		*pCreate->m_pUnknown04 |= 2;
		return;
	}

	if(nType == 1 || nType == 2)
	{
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_ANIMTRANSITION | FLAG_NOLIGHT | FLAG_BOXPHYSICS | FLAG_MODELKEYS;

		PropReader prop;
		prop.GetString16(m_Name, "Name");
		m_Name.ToLower();
		prop.GetFloat(&m_fSpeed, "Speed");

		m_nRealm = g_LevelStats.m_nRealm;
		pCreate->SetFilename(s_pModels[m_nRealm]);
		pCreate->SetSkinName(s_pSkins[m_nRealm]);
	}

	g_CacheList.Add(FT_SPRITE, s_pSprites[g_LevelStats.m_nRealm]);
	g_CacheList.Add(FT_SOUND, s_pFireSound);
	g_CacheList.Add(FT_SOUND, s_pHitSound);
}


void CHellspore::InitialUpdate(int nType)
{
	AddToList(this);
	SetNextUpdate(0.001f);

	float r, g, b, a;
	if(GetColor(m_hObject, &r, &g, &b, &a))
		SetColor(m_hObject, r, g, b, 0.9f);

	if(s_nInit-- == 1)
	{
		s_hAmbient = g_pServerDE->GetAnimIndex(m_hObject, "AmbA");
		s_hAttack = g_pServerDE->GetAnimIndex(m_hObject, "AttackA");
	}

	m_Anim.SetLooping(s_hAmbient, this);
}


void CHellspore::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	if(!pArgs || pArgs->argc < 1)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp("makebullet", pArgs->argv[i]) == 0 && m_bShooting)
			Shoot();
	}
}


void CHellspore::Shoot()
{
	DVector vPos, vForward;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	Rotation rot;
	g_pServerDE->GetObjectRotation(m_hObject, &rot);
	rot.GetForward(&vForward);
	vPos.x += vForward.x * 8.0f;
	vPos.y += vForward.y * 8.0f;
	vPos.z += vForward.z * 8.0f;

	g_ObjectCreate.Clear();
	*g_ObjectCreate.m_pPos = vPos;
	*g_ObjectCreate.m_pRotation = rot;
	*g_ObjectCreate.m_pUserData = m_nRealm;

	CProjectileHellspore *pProjectile = CProjectileHellspore::Create(&g_ObjectCreate);
	if(pProjectile)
	{
		pProjectile->Launch(m_fSpeed, &vForward);
		SoundInfo sound;
		sound.Play3D(s_pFireSound, &vPos, 1, 1, 0);
	}
}


void CHellspore::Start()
{
	if(m_bShooting != true)
	{
		m_bShooting = true;
		m_Anim.SetLooping(s_hAttack, this);
	}
}


void CHellspore::Stop()
{
	if(m_bShooting)
	{
		m_bShooting = false;
		m_Anim.SetLooping(s_hAmbient, this);
	}
}


char* CHellspore::GetName()
{
	return m_Name;
}


void CHellspore::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nRealm);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShooting);
	SaveFloat(hWrite, m_Unknown74);
	SaveFloat(hWrite, m_fSpeed);
}


void CHellspore::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nRealm = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bShooting = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_Unknown74 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
}


CProjectileHellspore* CProjectileHellspore::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CProjectileHellspore");
	return (CProjectileHellspore*)g_pServerDE->CreateObject(hClass, pStruct);
}


CProjectileHellspore::CProjectileHellspore()
{
	m_fTime = 0.0f;
	m_fSpeed = 0.0f;
}


CProjectileHellspore::~CProjectileHellspore()
{
}


void CProjectileHellspore::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_nRealm = *pCreate->m_pUserData;
	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	pCreate->SetFilename("models\\effects\\spike.abc");
	*pCreate->m_pFlags = FLAG_YROTATION | FLAG_TOUCH_NOTIFY | FLAG_FORCECLIENTUPDATE | FLAG_REMOVEIFOUTSIDE;
}


void CProjectileHellspore::InitialUpdate(int nType)
{
	SetNextUpdate(0.001f);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	DVector vSpin;
	vSpin.x = Random(0.0f, 2.0f * MATH_CIRCLE) - MATH_CIRCLE;
	vSpin.y = Random(0.0f, 2.0f * MATH_CIRCLE) - MATH_CIRCLE;
	vSpin.z = Random(0.0f, 2.0f * MATH_CIRCLE) - MATH_CIRCLE;
	AddSpriteTrail(this, &vSpin, s_pSprites[g_LevelStats.m_nRealm], 0.25f);

	{
		DVector vMin, vMax;
		vMax.x = vMax.y = vMax.z = 4.0f;
		vMin.x = vMin.y = vMin.z = -4.0f;
		g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	}

	DVector vScale;
	vScale.x = vScale.y = vScale.z = 2.0f;
	g_pServerDE->ScaleObject(m_hObject, &vScale);
	SetColor(m_hObject, 0.0f, 0.3f, 0.0f, 1.0f);
	SetClipToFlags(3);
	SetClipFlags(2);
}


void CProjectileHellspore::Update()
{
	m_fTime = g_pServerDE->GetFrameTime() + m_fTime;
	if(m_fTime >= HELLSPORE_LIFETIME)
	{
		Explode();
		return;
	}
	SetNextUpdate(0.001f);
}


void CProjectileHellspore::TouchNotify(ObjectRef hObject, float fForce)
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
	if(pPlayer)
	{
		DamageInfo damage(20.0f, m_vDir, vPos, m_hObject, m_hObject, 0x800, s_nUnknown28[g_LevelStats.m_nRealm]);
		pPlayer->Unknown20(&damage);
	}
	else
	{
		CBaseAI *pMonster = CBaseAI::FromHandle(hObject.m_hObject);
		if(pMonster)
		{
			DamageInfo damage(20.0f, m_vDir, vPos, m_hObject, m_hObject, 0x800, s_nUnknown28[g_LevelStats.m_nRealm]);
			pMonster->Unknown20(&damage);
		}
		else if(CTriggerBrush::FromHandle(hObject.m_hObject))
		{
			// It goes through the trigger.
			g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
			DVector vVel;
			VEC_MULSCALAR(vVel, m_vDir, m_fSpeed);
			g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
			return;
		}
	}

	Explode();
}


void CProjectileHellspore::Explode()
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	AddBurst(&vPos, s_pSprites[g_LevelStats.m_nRealm], 0.5f, 1);

	SoundInfo sound;
	sound.Play3D(s_pHitSound, &vPos, 1, 1, 0);
	g_pServerDE->RemoveObject(m_hObject);
}


void CProjectileHellspore::Launch(float fSpeed, DVector *pDir)
{
	m_vDir = *pDir;
	m_fSpeed = fSpeed;

	DVector vVel;
	VEC_MULSCALAR(vVel, *pDir, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
	SetClipToFlags(3);
	SetClipFlags(0);
}


void CProjectileHellspore::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nRealm);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fTime);
}


void CProjectileHellspore::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_nRealm = g_pServerDE->ReadFromMessageDWord(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
