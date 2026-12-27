// StumpFireball.cpp -- CStumpFireball, which CStump throws.
//
// object.lto 0x100a9b90 to 0x100aa350.

#include <math.h>
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "Stump.h"
#include "StumpFireball.h"

BEGIN_CLASS(CStumpFireball)
END_CLASS_DEFAULT(CStumpFireball, CBaseProjectile, NULL, NULL)

IMPLEMENT_CREATE(CStumpFireball)


CStumpFireball::CStumpFireball(DBYTE nType) : CBaseProjectile(nType)
{
	m_fDamage = g_fStumpFireballDamage;
	m_fSpeed = g_fStumpFireballSpeed;
	m_Unknown68 = true;
}


CStumpFireball::~CStumpFireball()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStumpFireball::PreCreate   [0x100a9cb0]
// ----------------------------------------------------------------------- //

void CStumpFireball::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseProjectile::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags = 0x1014000;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStumpFireball::InitialUpdate   [0x100a9cf0]
// ----------------------------------------------------------------------- //

void CStumpFireball::InitialUpdate(int nType)
{
	CBaseProjectile::InitialUpdate(nType);

	if(nType != 3)
	{
		DVector vMin, vMax;
		VEC_SET(vMin, -4.0f, -4.0f, -4.0f);
		VEC_SET(vMax, 4.0f, 4.0f, 4.0f);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStumpFireball::TouchNotify   [0x100a9d90]
// ----------------------------------------------------------------------- //

void CStumpFireball::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
	{
		DebugPrintf("CStumpFireball::TouchNotify: NULL object");
		return;
	}
	if(info.m_hObject == m_hOwner)
		return;

	DVector vVel, vPos;
	DDWORD dwFlags = g_pServerDE->GetObjectFlags(info.m_hObject);
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	VEC_NORM(vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	if(dwFlags & FLAG_SOLID)
	{
		if(CStump::Get(info.m_hObject))
			return;

		DamageInfo damage(m_fDamage, vVel, vPos, m_hObject, m_hOwner, 0, 0x10);
		CStump *pOwner = CStump::FromHandle(m_hOwner.m_hObject);
		if(pOwner)
		{
			CPlayerObj *pPlayer = CPlayerObj::Get(info.m_hObject);
			if(pPlayer)
			{
				pOwner->DamagePlayer(pPlayer, &damage);
				VEC_MULSCALAR(vVel, vVel, 50.0f);
				pPlayer->AddVelocity(&vVel);
				Remove(true);
				return;
			}

			CBaseClass *pObject = CBaseClass::Get(info.m_hObject);
			if(pObject)
			{
				pObject->Unknown20(&damage);
				Remove(true);
				return;
			}
		}
		else
		{
			CBaseClass *pObject = CBaseClass::Get(info.m_hObject);
			if(pObject)
			{
				pObject->Unknown20(&damage);
				CPlayerObj::FromHandle(info.m_hObject);
				Remove(true);
				return;
			}
		}
	}
	else if(info.m_hObject != g_pServerDE->GetWorldObject())
		return;

	Remove(true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStumpFireball::Launch   [0x100aa050]
// ----------------------------------------------------------------------- //

void CStumpFireball::Launch(DVector *pDir)
{
	DVector vVel, vDir;

	VEC_MULSCALAR(vVel, *pDir, m_fSpeed);
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);

	ObjectMessage msg(this);
	msg.WriteByte(0xd);
	msg.WriteWord((D_WORD)m_fSpeed);
	g_pServerDE->GetVelocity(m_hObject, &vDir);
	VEC_NORM(vDir);
	msg.WriteVector(vDir);
	msg.SetSFXMessage();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStumpFireball::Remove   [0x100aa170]
// ----------------------------------------------------------------------- //

void CStumpFireball::Remove(bool bEffect)
{
	if(bEffect == true)
	{
		DVector vPos, vVel, vAdd;

		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, 0x39);
		g_pServerDE->WriteToMessageObject(hWrite, 0);
		g_pServerDE->WriteToMessageByte(hWrite, 0xe);
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		VEC_NORM(vVel);
		VEC_MULSCALAR(vVel, vVel, -1.0f);
		VEC_ADD(vAdd, vVel, vVel);
		VEC_ADD(vPos, vPos, vAdd);
		g_pServerDE->WriteToMessageCompPosition(hWrite, &vPos);
		g_pServerDE->WriteToMessageCompVector(hWrite, &vVel);
		g_pServerDE->EndMessage(hWrite);

		SoundInfo sound;
		sound.Play3D("sounds/monsters/unipsycho/unifirehit.wav", &vPos, 0, 2, 0);
	}
	g_pServerDE->RemoveObject(m_hObject);
}


void CStumpFireball::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseProjectile::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown68);
}


void CStumpFireball::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseProjectile::LoadObject(hRead, dwParam);
	LoadBool(hRead, &m_Unknown68);
}
