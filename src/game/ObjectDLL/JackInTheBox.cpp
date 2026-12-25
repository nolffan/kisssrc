// JackInTheBox.cpp -- jackInBoxItem_t, and jackInTheBox_t, the bomb that the item throws.
//
// object.lto 0x100c8e10 to 0x100ca700.

#include "JackInTheBox.h"
#include "BaseAI.h"
#include "CacheList.h"
#include "ClassName.h"
#include "Damage.h"
#include "ExternalData.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "ServerShell.h"
#include "Sound.h"
#include "Spawner.h"
#include "SphereList.h"
#include "VectorNorm.h"
#include "WeaponAttack.h"
#include "WeaponType.h"

#define JACK_THROW_SPEED	800.0f
#define JACK_UPDATE_TIME	0.05f

JackInTheBoxList	g_JackInTheBoxes;		// 0x1015a5b8


BEGIN_CLASS(jackInBoxItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 48.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(jackInBoxItem_t, pickupItem_t, NULL, NULL, 0)


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInBoxItem_t::PreCreate   [0x100c8fb0]
// ----------------------------------------------------------------------- //

void jackInBoxItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_JACKINTHEBOX];
	pickupItem_t::PreCreate(pCreate, nType);

	g_CacheList.Add(FT_SOUND, "sounds/explosions/explosion1.wav");
	g_CacheList.Add(FT_SOUND, "sprites/particles/explode.spr");
	g_CacheList.Add(FT_SOUND, "sprites/particles/smoke.spr");
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	UseJackInTheBox   [0x100c9000]
//
//	PURPOSE:	Throws a box in the direction of the player.
// ----------------------------------------------------------------------- //

bool UseJackInTheBox(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)
{
	ObjectCreate create;
	jackInTheBox_t *pBox = jackInTheBox_t::Create(&create);

	if(pBox)
	{
		AimFrame aim;

		g_pServerDE->GetRotationVectors(&rRot, &aim.m_vUp, &aim.m_vRight, &aim.m_vForward);
		aim.m_vPos = vPos;
		(DRotation&)aim.m_rRot = rRot;

		pBox->m_hOwner = pPlayer->m_hObject;

		DVector vForward = aim.m_vForward;
		vPos += vForward;
		g_pServerDE->SetObjectPos(pBox->m_hObject, &vPos);

		DVector vVel = vForward * JACK_THROW_SPEED;
		g_pServerDE->Physics()->SetVelocity(pBox->m_hObject, &vVel);
		pBox->m_SolidTimer.Start(0.05f);

		SoundInfo sound;
		sound.PlayVolume("sounds/pickups/jackinthebox/jackthrow.wav", &vPos, 0, 1, 100, 0);
	}

	return true;
}


BEGIN_CLASS(jackInTheBox_t)
END_CLASS_DEFAULT_FLAGS(jackInTheBox_t, CBaseClass, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(jackInTheBox_t)		// 0x100c92b0, 0x100c9330


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::jackInTheBox_t   [0x100c9380]
// ----------------------------------------------------------------------- //

jackInTheBox_t::jackInTheBox_t(DBYTE nType) : CBaseClass(nType), m_hOwner(0)
{
	m_fAngle = RandomInt(10) + 10.0f;
	m_fLastTime = 0.0f;
	m_bOnGround = false;
	m_bStopNext = false;

	m_fDamageRange = 500.0f;
	m_fMinDamage = 1.0f;
	m_fMaxDamage = 30.0f;
	m_fActivateRange = 400.0f;
	m_fPlayerActivateRange = 200.0f;
	g_ExternalData.GetFloat("JackInTheBox", "DamageRange", &m_fDamageRange);
	g_ExternalData.GetFloat("JackInTheBox", "MinDamage", &m_fMinDamage);
	g_ExternalData.GetFloat("JackInTheBox", "MaxDamage", &m_fMaxDamage);
	g_ExternalData.GetFloat("JackInTheBox", "ActivateRange", &m_fActivateRange);
	g_ExternalData.GetFloat("JackInTheBox", "PlayerActivateRange", &m_fPlayerActivateRange);
}


jackInTheBox_t::~jackInTheBox_t()
{
	g_JackInTheBoxes.Remove(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::PreCreate   [0x100c9580]
// ----------------------------------------------------------------------- //

void jackInTheBox_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 3)
		return;

	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	pCreate->SetFilename(g_ItemTypes[ITEM_JACKINTHEBOX].m_pModel);
	pCreate->SetSkinName(g_ItemTypes[ITEM_JACKINTHEBOX].m_pSkin);
	*pCreate->m_pFlags = 0x34803;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::InitialUpdate   [0x100c9630]
// ----------------------------------------------------------------------- //

void jackInTheBox_t::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType == 3)
		return;

	DVector vScale(2.0f, 2.0f, 2.0f);
	g_pServerDE->ScaleObject(m_hObject, &vScale);

	g_pServerDE->SetModelLooping(m_hObject, DFALSE);
	HMODELANIM hAnim = g_pServerDE->GetAnimIndex(m_hObject, "closed");
	g_pServerDE->SetModelAnimation(m_hObject, hAnim);

	DVector vMin, vMax;
	GetAnimDims(m_hObject, &vMin, &vMax, hAnim);
	vMin.x += vMin.x;
	vMin.y += vMin.y;
	vMin.z += vMin.z;
	vMax.x += vMax.x;
	vMax.y += vMax.y;
	vMax.z += vMax.z;
	g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	g_pServerDE->SetNextUpdate(m_hObject, JACK_UPDATE_TIME);
	m_ArmTimer.Start(0.5f);
	g_JackInTheBoxes.Add(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::Unknown20   [0x100c97b0]
//
//	PURPOSE:	A box that has damage explodes.
// ----------------------------------------------------------------------- //

void jackInTheBox_t::Unknown20(DamageInfo *pDamage)
{
	m_ExplodeTimer.Start(0.01f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::Update   [0x100c97c0]
// ----------------------------------------------------------------------- //

void jackInTheBox_t::Update()
{
	g_pServerDE->SetObjectFlags2(m_hObject, GetFlags2(m_hObject) & ~2);

	float fTime = g_pServerDE->GetTime();
	float fDelta = fTime - m_fLastTime;
	m_fLastTime = fTime;
	g_pServerDE->SetNextUpdate(m_hObject, JACK_UPDATE_TIME);

	if(m_SolidTimer.IsDone(fDelta))
		SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_SOLID);

	DVector vVel, vPos;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	if(!m_bOnGround)
	{
		Rotation rRot;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		g_pServerDE->EulerRotateY(&rRot, DEG_TO_RAD(m_fAngle));
		g_pServerDE->SetObjectRotation(m_hObject, &rRot);

		DVector vUnused;
		g_pServerDE->GetVelocity(m_hObject, &vUnused);
	}

	if(m_ExplodeTimer.IsActive())
	{
		if(m_ExplodeTimer.IsDone(fDelta))
		{
			g_JackInTheBoxes.Remove(m_hObject);
			g_pServerDE->RemoveObject(m_hObject);
			Explode();
		}
		return;
	}

	if(m_bOnGround && m_PeekTimer.IsDone(fDelta))
	{
		g_pServerDE->SetModelLooping(m_hObject, DFALSE);
		HMODELANIM hAnim = g_pServerDE->GetAnimIndex(m_hObject, "peek");
		g_pServerDE->ResetModelAnimation(m_hObject);
		g_pServerDE->SetModelAnimation(m_hObject, hAnim);
		m_PeekTimer.Start(RandomInt(4) + 4.0f);

		SoundInfo sound;
		sound.PlayVolume("sounds/pickups/jackinthebox/jackpeep.wav", &vPos, 0, 1, 50, 0);
		m_CloseTimer.Start(2.5f);
	}

	if(m_CloseTimer.IsDone(fDelta))
	{
		SoundInfo sound;
		sound.PlayVolume("sounds/pickups/jackinthebox/jackclose.wav", &vPos, 0, 1, 50, 0);
	}

	m_ArmTimer.Update(fDelta);
	if(m_ArmTimer.IsActive())
		return;

	float fRange = m_fActivateRange;
	SphereList list(&vPos, fRange);
	ObjectLink *pLink;

	while(pLink = list.GetNext())
	{
		HOBJECT hObject = pLink->m_hObject;
		bool bActivate = false;

		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject);
		if(pPlayer)
		{
			DVector vPlayer;
			g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPlayer);
			vPlayer -= vPos;

			// NOTE: in a single-player game, a player that is near does not start the box.
			if(g_pServerShell->GetGameInfo()->m_nType || vPlayer.Mag() > m_fPlayerActivateRange)
				bActivate = pPlayer->m_nState == 1;
		}

		CBaseAI *pAI = CBaseAI::FromHandle(hObject);
		if(pAI)
			bActivate = !pAI->Unknown24();

		if(IsClassName("CBossCharacter", hObject))
			bActivate = true;

		CSpawner *pSpawner = CSpawner::FromHandle(hObject);
		if((pSpawner && (pSpawner->m_Unknown2b8 == 1 || pSpawner->m_Unknown2b8 == 2)) || bActivate)
		{
			g_pServerDE->SetModelLooping(m_hObject, DFALSE);
			g_pServerDE->SetModelAnimation(m_hObject, g_pServerDE->GetAnimIndex(m_hObject, "spring"));
			m_ExplodeTimer.Start(1.2f);

			SoundInfo sound;
			sound.PlayVolume("sounds/pickups/jackinthebox/jackpop.wav", &vPos, 0, 1, 50, 0);

			DVector vJump(Random(-100.0f, 100.0f), 200.0f, Random(-100.0f, 100.0f));
			DVector vCur;
			g_pPhysicsLT->GetVelocity(m_hObject, &vCur);
			vCur += vJump;
			g_pPhysicsLT->SetVelocity(m_hObject, &vCur);
			g_pServerDE->SetObjectFlags(m_hObject, g_pServerDE->GetObjectFlags(m_hObject) | FLAG_TOUCH_NOTIFY | FLAG_SOLID);
			break;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::TouchNotify   [0x100c9d70]
// ----------------------------------------------------------------------- //

void jackInTheBox_t::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
		return;
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
		return;
	if(info.m_hObject == m_hOwner)
		return;

	DDWORD dwFlags = GetFlags(m_hObject);
	DVector vVel;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	m_vHitNormal = info.m_Plane.m_Normal;

	if(m_bStopNext)
	{
		SetFlags(m_hObject, dwFlags & ~FLAG_TOUCH_NOTIFY);
		vVel = -info.m_vStopVel;
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);

		if(!m_bOnGround)
			m_PeekTimer.Start(RandomInt(4) + 4.0f);
		m_bOnGround = true;
		return;
	}

	float fDot = vVel.Dot(info.m_Plane.m_Normal);
	DVector vNormal = info.m_Plane.m_Normal * DVector(fDot, fDot, fDot);
	DVector vBounce = vVel - vNormal * 2.0f;
	vVel = vBounce * 0.45f;
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	SetFlags2(m_hObject, GetFlags2(m_hObject) | 2);
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);

	if(vVel.Mag() < 225.0f)
	{
		CollisionInfo standInfo;
		g_pPhysicsLT->GetStandingOn(m_hObject, &standInfo);
		if(standInfo.m_Plane.m_Normal.y > 0.85f)
			m_bStopNext = true;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::Explode   [0x100ca070]
//
//	PURPOSE:	Gives damage to the objects in the range, and pushes them.
// ----------------------------------------------------------------------- //

void jackInTheBox_t::Explode()
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	SendExplosion(1, vPos, m_vHitNormal);

	SphereList list(&vPos, m_fDamageRange);
	ObjectLink *pLink;

	while(pLink = list.GetNext())
	{
		HOBJECT hObject = pLink->m_hObject;
		CBaseClass::FromHandle(hObject);

		DVector vObject;
		g_pServerDE->GetObjectPos(hObject, &vObject);

		DVector vDir = vObject - vPos;
		float fDistance = vDir.Mag();
		Normalize(&vDir);

		if(g_Draco.IsBlocked(vPos, vObject, fDistance))
			continue;

		float fScale = 1.0f - fDistance / m_fDamageRange;
		DamageInfo damage((m_fMaxDamage - m_fMinDamage) * fScale * fScale + m_fMinDamage,
			vDir, vObject, m_hObject, m_hOwner, 0x20, 1);

		CBaseClass *pObject = (CBaseClass*)g_pServerDE->HandleToObject(hObject);
		pObject->Unknown20(&damage);
		if(pObject->Unknown21())
			continue;

		CPlayerObj *pPlayer = CPlayerObj::FromObject(pObject);
		if(pPlayer)
		{
			DVector vPush = vDir * 1000.0f * fScale;
			if(vPush.y < 0.01f)
				vPush.y = 0.01f;
			pPlayer->AddVelocity(&vPush);
		}
		else
		{
			DVector vVel;
			g_pServerDE->Physics()->GetVelocity(pObject->m_hObject, &vVel);
			vVel += vDir * 500.0f * fScale;
			g_pServerDE->Physics()->SetVelocity(pObject->m_hObject, &vVel);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	jackInTheBox_t::SaveObject   [0x100ca510]
//
//	NOTE:		It does not save the data of the base class, the owner and
//				m_vHitNormal.
// ----------------------------------------------------------------------- //

void jackInTheBox_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	m_ExplodeTimer.Save(hWrite);
	m_SolidTimer.Save(hWrite);
	SaveFloat(hWrite, m_fAngle);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnGround);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopNext);
}


void jackInTheBox_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_ExplodeTimer.Load(hRead);
	m_SolidTimer.Load(hRead);
	m_fAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bOnGround = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bStopNext = g_pServerDE->ReadFromMessageByte(hRead) != 0;

	m_PeekTimer.Start(RandomInt(4) + 4.0f);
	m_CloseTimer.Start(2.5f);
	m_ArmTimer.Start(0.5f);
}


// ----------------------------------------------------------------------- //
//	JackInTheBoxList   [0x100ca620 to 0x100ca700]
// ----------------------------------------------------------------------- //

JackInTheBoxList::JackInTheBoxList()
{
	memset(this, 0, sizeof(*this));
	Clear();
}


void JackInTheBoxList::Add(ObjectRef hBox)
{
	for(int i=0; i < MAX_JACK_BOXES; i++)
	{
		if(!m_hBoxes[i])
		{
			m_hBoxes[i] = hBox.m_hObject;
			return;
		}
	}
}


void JackInTheBoxList::Remove(ObjectRef hBox)
{
	for(int i=0; i < MAX_JACK_BOXES; i++)
	{
		if(m_hBoxes[i] == hBox.m_hObject)
		{
			RemoveAt(i);
			return;
		}
	}
}


void JackInTheBoxList::RemoveAt(int nIndex)
{
	m_hBoxes[nIndex] = 0;
}


void JackInTheBoxList::Clear()
{
	for(int i=0; i < MAX_JACK_BOXES; i++)
		RemoveAt(i);
}


void JackInTheBoxList::RemoveOwner(HOBJECT hOwner)
{
	for(int i=0; i < MAX_JACK_BOXES; i++)
	{
		jackInTheBox_t *pBox = jackInTheBox_t::FromHandle(m_hBoxes[i]);
		if(pBox && pBox->m_hOwner == hOwner)
		{
			pBox->m_hOwner = 0;
			RemoveAt(i);
		}
	}
}
