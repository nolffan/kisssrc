// Blood.cpp -- CBlood, a volume of blood.
//
// object.lto 0x10031100 to 0x10031460.

#include "Blood.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CBlood)
	ADD_COLORPROP_FLAG(TroughColor, 32.0f, 0.0f, 0.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 128.0f, 0.0f, 0.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 5.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CBlood, CVolume, NULL, NULL, 0)


CBlood::CBlood()
{
	m_fDamage = 0.0f;
	m_fDamageLow = 0.0f;
	m_fDamageHigh = 0.0f;
	m_fDamageInterval = 0.5f;
	m_nGravity = 3;
	m_nFriction = 4;
}


CBlood::~CBlood()
{
}


void CBlood::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_BLOOD;

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 32.0f, 0.0f, 0.0f);
		VEC_SET(m_vCrestColor, 128.0f, 0.0f, 0.0f);
	}

	m_fSurfaceHeight = 5.0f;
	CopyPathName(m_SurfaceSprite, "sprites\\world\\waterblood.spr");
	m_fXScaleMin = 1.0f;
	m_fXScaleMax = 1.0f;
	m_fYScaleMin = 1.0f;
	m_fYScaleMax = 1.0f;
}
