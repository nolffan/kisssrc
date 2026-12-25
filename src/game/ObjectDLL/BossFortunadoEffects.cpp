// BossFortunadoEffects.cpp -- CBossFortunadoGasCloud and CBossFortunadoMissile.
//
// object.lto 0x1001cd30 to 0x1001ddd0. The names are ours, but for the names
// of the classes.

#include "BossFortunado.h"
#include "Barrel.h"
#include "CharMgr.h"
#include "ObjectCalls.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "SphereList.h"

#define GAS_TIME			2.0f
#define FADEIN_TIME			0.3f
#define MISSILE_SPIN_SPEED	18.849556f		// radians in one second


BEGIN_CLASS(CBossFortunadoGasCloud)
END_CLASS_DEFAULT_FLAGS(CBossFortunadoGasCloud, CBossEffect, NULL, NULL, CF_HIDDEN)

BEGIN_CLASS(CBossFortunadoMissile)
END_CLASS_DEFAULT_FLAGS(CBossFortunadoMissile, CBossEffect, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossFortunadoMissile)


CBossFortunadoGasCloud* CBossFortunadoGasCloud::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CBossFortunadoGasCloud");
	return (CBossFortunadoGasCloud*)g_pServerDE->CreateObject(hClass, pStruct);
}


static Curve	s_GasRadius;			// 0x101501a8: the radius of the gas, by time
static Curve	s_MissileDamage;		// 0x101501a0: the damage of a missile, by distance


CBossFortunadoGasCloud::CBossFortunadoGasCloud() : CBossEffect(OT_NORMAL)
{
	static int s_nFirst = 1;			// 0x1012bca0

	if(s_nFirst-- == 1)
		s_GasRadius.SetLine(0.0f, 50.0f, GAS_TIME, 250.0f);
	m_fTime = 0.0f;
}


CBossFortunadoGasCloud::~CBossFortunadoGasCloud()
{
}


CBossFortunadoGasCloud* CBossFortunadoGasCloud::Spawn(DVector *pPos)
{
	ObjectCreate create((DBYTE)OT_NORMAL);

	*create.m_pPos = *pPos;
	return Create(&create);
}


void CBossFortunadoGasCloud::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType != 3)
		*pCreate->m_pFlags = 0x1000001;
}


void CBossFortunadoGasCloud::InitialUpdate(int nType)
{
	GetPos(m_hObject, &m_vPos);
	SetNext(m_hObject, 0.001f);

	if(nType != 3)
	{
		DVector vMin, vMax;
		vMax.x = vMax.y = vMax.z = 200.0f;
		vMin.x = vMin.y = vMin.z = -200.0f;
		SetDims(&vMin, &vMax, false);

		ObjectMessage msg(this);
		msg.WriteByte(0x57);
		msg.WriteByte(1);
	}
}


void CBossFortunadoGasCloud::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > 0.2f)
		fTime = 0.2f;

	m_fTime += fTime;
	if(m_fTime >= GAS_TIME)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	DVector vPlayer;
	float fRadius = s_GasRadius.Get(m_fTime);
	GetPlayerPos(&vPlayer);
	if(LineLengthXZ(vPlayer.x - m_vPos.x, vPlayer.z - m_vPos.z) < fRadius)
	{
		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
		{
			DamageInfo damage(fTime * 50.0f, g_vZero, vPlayer, m_hObject, m_hObject, 0x100, 1);
			pPlayer->Unknown20(&damage);
		}
	}
}


void CBossFortunadoGasCloud::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	SaveFloat(hWrite, m_fTime);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
}


void CBossFortunadoGasCloud::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
}


CBossFortunadoMissile::CBossFortunadoMissile()
{
	static int s_nFirst = 1;			// 0x1012bca4

	if(s_nFirst-- == 1)
		s_MissileDamage.SetLine(0.0f, 40.0f, 150.0f, 0.0f);
	m_bThrown = false;
	m_fSpeed = 300.0f;
	m_fTime = 0.0f;
}


CBossFortunadoMissile::~CBossFortunadoMissile()
{
}


CBossFortunadoMissile* CBossFortunadoMissile::Spawn(float fScale)
{
	ObjectCreate create((DBYTE)OT_MODEL);

	create.SetFilename("models\\creatures\\pin.abc");
	create.SetSkinName("skins\\creatures\\pin.dtx");
	*create.m_pFlags = 0x8012001;

	CBossFortunadoMissile *pMissile = Create(&create);
	if(!pMissile)
		return 0;

	DVector vScale(fScale, fScale, fScale);
	g_pServerDE->ScaleObject(pMissile->m_hObject, &vScale);
	return pMissile;
}


void CBossFortunadoMissile::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	DVector vMin, vMax;
	g_pServerDE->GetModelAnimUserDims(m_hObject, &vMin, &vMax, g_pServerDE->GetModelAnimation(m_hObject));
	SetDims(&vMin, &vMax, true);
	SetClipToFlags(3);
	SetClipFlags(2);

	SetAlphaOf(m_hObject, 0.0f);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	ObjectMessage msg(this);
	msg.WriteByte(0x57);
	msg.WriteByte(2);
}


void CBossFortunadoMissile::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > 0.2f)
		fTime = 0.2f;

	float fAlpha;
	m_fTime += fTime;
	if(m_fTime > FADEIN_TIME)
		fAlpha = 1.0f;
	else
		fAlpha = m_fTime * (1.0f/FADEIN_TIME);

	SetAlphaOf(m_hObject, fAlpha);

	if(m_bThrown)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		float fDist = fTime * m_fSpeed;
		vPos.x += fDist * m_vDir.x;
		vPos.y += fDist * m_vDir.y;
		vPos.z += fDist * m_vDir.z;
		g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);

		Rotation rRot;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		rRot.RotateAroundAxis(&m_vSpinAxis, fTime * MISSILE_SPIN_SPEED);
		g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	}
}


void CBossFortunadoMissile::TouchNotify(ObjectRef hObject, float fForce)
{
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	if(!CBossCharacter::FromHandle(hObject.m_hObject))
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		AddExplosion(&vPos);
		DamageObjects(&vPos);
		g_pServerDE->RemoveObject(m_hObject);
	}
}


void CBossFortunadoMissile::Throw(DVector *pDir, float fSpeed)
{
	m_bThrown = true;
	m_vDir = *pDir;
	m_fSpeed = fSpeed;
	m_vSpinAxis.x = pDir->z;
	m_vSpinAxis.y = pDir->y;
	m_vSpinAxis.z = -pDir->x;
	m_vSpinAxis.y = 0.0f;
	m_vSpinAxis.Normalize();
}


void CBossFortunadoMissile::DamageObjects(DVector *pPos)
{
	SphereList list(pPos, 150.0f);
	HOBJECT hObject = 0;
	ObjectLink *pLink;

	while((pLink = list.GetNext()) != 0)
	{
		DVector vPos;
		Direction vDir;
		hObject = pLink->m_hObject;

		g_pServerDE->GetObjectPos(hObject, &vPos);
		VEC_SUB(vDir, vPos, *pPos);
		float fDist = vDir.Normalize();
		float fDamage = s_MissileDamage.Get(fDist);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject);
		if(pPlayer)
		{
			DamageInfo damage(fDamage, vDir, vPos, m_hObject, m_hObject, 0x20, 1);
			pPlayer->Unknown20(&damage);
		}
		else
		{
			CBarrel *pBarrel = CBarrel::FromHandle(hObject);
			if(pBarrel)
			{
				DamageInfo damage(fDamage, vDir, vPos, m_hObject, m_hObject, 0x20, 1);
				pBarrel->Unknown20(&damage);
			}
		}
	}
}


void CBossFortunadoMissile::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bThrown);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSpinAxis);
}


void CBossFortunadoMissile::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bThrown = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSpinAxis);
}
