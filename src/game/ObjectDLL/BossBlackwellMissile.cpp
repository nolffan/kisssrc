// BossBlackwellMissile.cpp -- CBossBlackwellHatMissile and CBossBlackwellFireBreath.
//
// object.lto 0x10017700 to 0x10018c20. The names are ours, but for the names
// of the classes. CBossBlackwellHatMissile::Steer (0x10017d60) is not written yet.

#include "BossBlackwell.h"
#include "CharMgr.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "SaveLoad.h"

#define MAX_STEP		0.2f


static Curve	s_TurnRate;				// 0x1014ff40: the turn rate of the fire, by time
static Curve	s_HatDamage;			// 0x1014ff48: the damage of the hat, by distance


BEGIN_CLASS(CBossBlackwellHatMissile)
END_CLASS_DEFAULT_FLAGS(CBossBlackwellHatMissile, CBossEffect, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossBlackwellHatMissile)


CBossBlackwellHatMissile::CBossBlackwellHatMissile()
{
	static int s_nFirst = 1;			// 0x1012b840

	if(s_nFirst-- == 1)
		s_HatDamage.SetLine(0.0f, 25.0f, 150.0f, 0.0f);
	m_fTime = 0.0f;
}


CBossBlackwellHatMissile::~CBossBlackwellHatMissile()
{
}


static inline float ClampTime(float fTime)
{
	if(fTime < 0.001f)
		return 0.001f;
	if(fTime > 9999.0f)
		return 9999.0f;
	return fTime;
}


inline void MissilePath::Set(DVector *pFrom, DVector *pTo, float fTime)
{
	fTime = ClampTime(fTime);
	m_vStart = *pFrom;
	m_vDir.x = pTo->x - pFrom->x;
	m_vDir.y = 0.0f;
	m_vDir.z = pTo->z - pFrom->z;
	float fDist = m_vDir.Normalize();
	if(fDist > 9999.0f)
		fDist = 9999.0f;

	float fDrop = pFrom->y - pTo->y;
	if(fDrop < -9999.0f)
		fDrop = -9999.0f;
	else if(fDrop > 9999.0f)
		fDrop = 9999.0f;

	m_fSpeed = fDist / fTime;
	m_fSpeedY = (fTime * fTime * 300.0f - fDrop) / fTime;
}


CBossBlackwellHatMissile* CBossBlackwellHatMissile::Spawn(DVector *pFrom, DVector *pTo, float fTime)
{
	ObjectCreate create((DBYTE)OT_NORMAL);

	*create.m_pPos = *pFrom;
	*create.m_pFlags = 0x8012001;

	CBossBlackwellHatMissile *pMissile = Create(&create);
	if(!pMissile)
		return 0;

	pMissile->m_fTimeLeft = fTime;
	pMissile->m_Path.Set(pFrom, pTo, fTime);
	return pMissile;
}


void CBossBlackwellHatMissile::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	DVector vMin, vMax;
	vMax.x = vMax.y = vMax.z = 10.0f;
	vMin.x = vMin.y = vMin.z = -10.0f;
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 1);
	SetClipToFlags(3);
	SetClipFlags(2);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	ObjectMessage msg(this);
	msg.WriteByte(0x5a);
	msg.WriteByte(2);
}


void CBossBlackwellHatMissile::Update()
{
	if(m_fTimeLeft < -1.0f)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fDelta = g_pServerDE->GetFrameTime();
	if(fDelta > MAX_STEP)
		fDelta = MAX_STEP;
	m_fTime += fDelta;

	DVector vPos;
	m_Path.GetPos(m_fTime, &vPos);
	g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);
	m_fTimeLeft -= fDelta;
	Steer();
}


void CBossBlackwellHatMissile::TouchNotify(ObjectRef hObject, float fForce)
{
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	if(!CBossBlackwellHatMissile::FromHandle(hObject.m_hObject) && !CBossCharacter::FromHandle(hObject.m_hObject))
		Explode();
}


void CBossBlackwellHatMissile::Explode()
{
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	AddExplosion(&vPos);
	DamagePlayers(&vPos);
	g_pServerDE->RemoveObject(m_hObject);
}


// The objects in a sphere. The destructor releases the list.
class SphereList
{
	public:

						SphereList(DVector *pPos, float fRadius)
		{
			m_pList = g_pServerDE->FindObjectsTouchingSphere(pPos, fRadius);
			m_pLink = 0;
			m_hObject = 0;
		}

						~SphereList()
		{
			if(m_pList)
				g_pServerDE->RelinquishList(m_pList);
		}

		bool			Next()
		{
			if(m_pLink)
			{
				m_pLink = m_pLink->m_pNext;
				if(!m_pLink)
					return false;
			}
			else
			{
				if(!m_pList || m_pList->m_nInList < 1)
					return false;
				m_pLink = m_pList->m_pFirstLink;
			}
			m_hObject = m_pLink->m_hObject;
			return true;
		}

		HOBJECT			m_hObject;
		ObjectList		*m_pList;
		ObjectLink		*m_pLink;
};


void CBossBlackwellHatMissile::DamagePlayers(DVector *pPos)
{
	SphereList list(pPos, 150.0f);

	while(list.Next())
	{
		DVector vPos;
		Direction vDir;

		g_pServerDE->GetObjectPos(list.m_hObject, &vPos);
		VEC_SUB(vDir, vPos, *pPos);
		float fDist = vDir.Normalize();
		float fDamage = s_HatDamage.Get(fDist);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(list.m_hObject);
		if(pPlayer)
		{
			DamageInfo damage(fDamage, vDir, vPos, m_hObject, m_hObject, 0x20, 0x10);
			pPlayer->Unknown20(&damage);
		}
	}
}


void CBossBlackwellHatMissile::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	SaveFloat(hWrite, m_fTimeLeft);
	SaveFloat(hWrite, m_fTime);

	MissilePath *pPath = &m_Path;
	g_pServerDE->WriteToMessageVector(hWrite, &pPath->m_vStart);
	g_pServerDE->WriteToMessageVector(hWrite, &pPath->m_vDir);
	SaveFloat(hWrite, pPath->m_fSpeedY);
	SaveFloat(hWrite, pPath->m_fSpeed);
}


void CBossBlackwellHatMissile::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	m_fTimeLeft = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);

	MissilePath *pPath = &m_Path;
	g_pServerDE->ReadFromMessageVector(hRead, &pPath->m_vStart);
	g_pServerDE->ReadFromMessageVector(hRead, &pPath->m_vDir);
	pPath->m_fSpeedY = g_pServerDE->ReadFromMessageFloat(hRead);
	pPath->m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
}


void CBossBlackwellHatMissile::Unknown20(DamageInfo *pDamage)
{
	if(pDamage->m_Unknown28 == 2)
		Explode();
}


BEGIN_CLASS(CBossBlackwellFireBreath)
END_CLASS_DEFAULT_FLAGS(CBossBlackwellFireBreath, CBossEffect, NULL, NULL, CF_HIDDEN)


CBossBlackwellFireBreath* CBossBlackwellFireBreath::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CBossBlackwellFireBreath");
	return (CBossBlackwellFireBreath*)g_pServerDE->CreateObject(hClass, pStruct);
}


CBossBlackwellFireBreath::CBossBlackwellFireBreath()
{
	static int s_nFirst = 1;			// 0x1012b878

	if(s_nFirst-- == 1)
	{
		s_TurnRate.AddPoint(0.0f, 0.0f);
		s_TurnRate.AddPoint(0.2f, 4.71238899f);
		s_TurnRate.AddPoint(0.5f, 7.53982258f);
		s_TurnRate.AddPoint(0.8f, 4.71238899f);
		s_TurnRate.AddPoint(1.0f, 0.25f);
	}
	m_fTime = 0.0f;
	m_bSteer = true;
}


CBossBlackwellFireBreath::~CBossBlackwellFireBreath()
{
}


CBossBlackwellFireBreath* CBossBlackwellFireBreath::Spawn(DVector *pPos, DVector *pDir)
{
	ObjectCreate create((DBYTE)OT_NORMAL);

	*create.m_pPos = *pPos;
	*create.m_pFlags = 0x8012001;

	CBossBlackwellFireBreath *pFire = Create(&create);
	pFire->m_vDir = *pDir;			// retail does not look for NULL
	return pFire;
}


void CBossBlackwellFireBreath::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	DVector vMin, vMax;
	vMax.x = vMax.y = vMax.z = 10.0f;
	vMin.x = vMin.y = vMin.z = -10.0f;
	SetDims(&vMin, &vMax, true);
	SetClipToFlags(3);
	SetClipFlags(2);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	DVector vPlayer, vPos;
	GetPlayerPos(&vPlayer);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	float fX = vPlayer.x - vPos.x;
	float fZ = vPlayer.z - vPos.z;
	float fDist = fX*fX + fZ*fZ;
	if(fDist <= 0.00001)
		fDist = 0.0f;
	else
		fDist = (float)sqrt(fDist);
	m_fSpeed = fDist < 500.0f ? 500.0f : fDist;

	ObjectMessage msg(this);
	msg.WriteByte(0x5a);
	msg.WriteByte(3);
}


void CBossBlackwellFireBreath::SetDims(DVector *pMin, DVector *pMax, bool bFlag)
{
	g_pServerDE->Physics()->SetObjectDims(m_hObject, pMin, pMax, bFlag != 0);
}


void CBossBlackwellFireBreath::Update()
{
	if(m_fTime >= 10.0f)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fDelta = g_pServerDE->GetFrameTime();
	if(fDelta > MAX_STEP)
		fDelta = MAX_STEP;
	m_fTime += fDelta;

	DVector vPos, vNew;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	Steer(&vPos, fDelta);
	float fDist = fDelta * m_fSpeed;
	vNew.x = fDist * m_vDir.x + vPos.x;
	vNew.y = fDist * m_vDir.y + vPos.y;
	vNew.z = fDist * m_vDir.z + vPos.z;
	g_pServerDE->Physics()->MoveObject(m_hObject, &vNew, 0);
}


void CBossBlackwellFireBreath::Steer(DVector *pPos, float fDelta)
{
	if(m_bSteer)
	{
		DVector vPlayer, vOld;
		Direction vTo;

		GetPlayerPos(&vPlayer);
		vTo.x = vPlayer.x - pPos->x;
		vTo.y = 0.0f;
		vTo.z = vPlayer.z - pPos->z;
		float fDist = vTo.Normalize();
		vOld = m_vDir;
		TurnVector(&vOld, &vTo, s_TurnRate.Get(m_fTime), fDelta, &m_vDir);
		if(fDist < 50.0f)
			m_bSteer = false;
	}
}


void CBossBlackwellFireBreath::TouchNotify(ObjectRef hObject, float fForce)
{
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	if(!CBossBlackwellHatMissile::FromHandle(hObject.m_hObject) && !CBossCharacter::FromHandle(hObject.m_hObject))
	{
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
		if(pPlayer)
		{
			DamageInfo damage(25.0f, g_vZero, g_vZero, m_hObject, m_hObject, 0x20, 0x10);
			pPlayer->Unknown20(&damage);
		}
		Remove();
	}
}


void CBossBlackwellFireBreath::Remove()
{
	g_pServerDE->RemoveObject(m_hObject);
}


void CBossBlackwellFireBreath::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	SaveFloat(hWrite, m_fTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSteer);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	SaveFloat(hWrite, m_fSpeed);
}


void CBossBlackwellFireBreath::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bSteer = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
}
