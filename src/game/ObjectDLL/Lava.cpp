// Lava.cpp -- CLava, a volume of lava.
//
// object.lto 0x100329c0 to 0x10032f50.

#include "Lava.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "Random.h"


BEGIN_CLASS(CLava)
	ADD_COLORPROP_FLAG(TroughColor, 128.0f, 64.0f, 0.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 255.0f, 216.0f, 0.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 4.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CLava, CVolume, NULL, NULL, 0)


CLava::CLava()
{
	m_fDamage = 25.0f;
	m_fDamageLow = 0.75f;
	m_fDamageHigh = 1.25f;
	m_fDamageInterval = 0.25f;
	m_nGravity = 3;
	m_nFriction = 4;
}


CLava::~CLava()
{
}


void CLava::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_LAVA;

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 128.0f, 64.0f, 0.0f);
		VEC_SET(m_vCrestColor, 255.0f, 216.0f, 0.0f);
	}

	m_fSurfaceHeight = 4.0f;
	CopyPathOnly(m_SurfaceSprite, "sprites\\world\\waterlava.spr");
	m_fXScaleMin = 2.0f;
	m_fXScaleMax = 4.0f;
	m_fYScaleMin = 2.0f;
	m_fYScaleMax = 4.0f;
}


void CLava::TouchObject(ContainerPhysics *pPhysics, float fTime)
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

		DamageInfo info(fDamage, g_vZero, vPos, m_hObject, m_hObject, 0x10, 2, false, 4);
		pObject->Unknown20(&info);

		pTouch->m_fFirstTime = fTime;
	}

	pTouch->m_fLastTime = fTime;
}
