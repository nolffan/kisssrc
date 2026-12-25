// ElectrifiedWater.cpp -- CElectrifiedWater, a volume of water that hurts all objects in it.
//
// object.lto 0x100320e0 to 0x10032650.

#include "ElectrifiedWater.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "Random.h"


BEGIN_CLASS(CElectrifiedWater)
	ADD_COLORPROP_FLAG(TroughColor, 0.0f, 0.0f, 32.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 128.0f, 128.0f, 255.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 12.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CElectrifiedWater, CVolume, NULL, NULL, 0)


CElectrifiedWater::CElectrifiedWater()
{
	m_fDamage = 10.0f;
	m_fDamageLow = 0.5f;
	m_fDamageHigh = 1.5f;
	m_fDamageInterval = 0.1f;
}


CElectrifiedWater::~CElectrifiedWater()
{
}


void CElectrifiedWater::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_ELECTRIFIEDWATER;
	CopyPathOnly(m_SurfaceSprite, "sprites\\world\\waterelect.spr");

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 0.0f, 0.0f, 32.0f);
		VEC_SET(m_vCrestColor, 192.0f, 192.0f, 255.0f);
	}

	m_fSurfaceHeight = 12.0f;
}


void CElectrifiedWater::TouchObject(ContainerPhysics *pPhysics, float fTime)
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
