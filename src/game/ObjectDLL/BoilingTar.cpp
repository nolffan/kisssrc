// BoilingTar.cpp -- CBoilingTar, a volume of hot tar. It hurts all objects in it, not only a player and a monster.
//
// object.lto 0x10031490 to 0x100317e0, and 0x10032430.

#include "BoilingTar.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "Random.h"


BEGIN_CLASS(CBoilingTar)
	ADD_COLORPROP_FLAG(TroughColor, 0.0f, 0.0f, 0.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 32.0f, 32.0f, 40.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 10.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CBoilingTar, CVolume, NULL, NULL, 0)


CBoilingTar::CBoilingTar()
{
	m_fDamage = 5.0f;
	m_fDamageLow = 0.5f;
	m_fDamageHigh = 1.5f;
	m_fDamageInterval = 1.0f;
	m_nGravity = 3;
	m_nFriction = 5;
}


CBoilingTar::~CBoilingTar()
{
}


void CBoilingTar::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_BOILINGTAR;
	CopyPathName(m_SurfaceSprite, "sprites\\world\\watertar.spr");

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 0.0f, 0.0f, 0.0f);
		VEC_SET(m_vCrestColor, 32.0f, 32.0f, 40.0f);
	}

	m_fSurfaceHeight = 10.0f;
}


void CBoilingTar::TouchObject(ContainerPhysics *pPhysics, float fTime)
{
	HOBJECT hObject = pPhysics->m_hObject;
	CBaseClass *pObject = CBaseClass::FromHandle(hObject);
	if(!pObject || pObject->Unknown24() == true || !pObject->Unknown22())
		return;

	TouchItem *pTouch = m_Touches.Find(pPhysics->m_hObject);
	if(!pTouch)
	{
		m_Touches.Add(pPhysics->m_hObject, fTime, m_fExpireTime);
		return;
	}

	if(fTime - pTouch->m_fFirstTime >= m_fDamageInterval)
	{
		float fDamage = RandomSpread(m_fDamage, m_fDamageLow, m_fDamageHigh);

		DVector vPos;
		g_pServerDE->GetObjectPos(pPhysics->m_hObject, &vPos);

		DamageInfo info(fDamage, g_vZero, vPos, m_hObject, m_hObject, 0x10, 2);
		pObject->Unknown20(&info);

		pTouch->m_fFirstTime = fTime;
	}

	pTouch->m_fLastTime = fTime;
}
