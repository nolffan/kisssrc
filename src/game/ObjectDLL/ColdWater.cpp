// ColdWater.cpp -- CColdWater, a volume of cold water.
//
// object.lto 0x10031db0 to 0x100320d0.

#include "ColdWater.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CColdWater)
	ADD_COLORPROP_FLAG(TroughColor, 0.0f, 0.0f, 128.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 255.0f, 255.0f, 255.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 2.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CColdWater, CVolume, NULL, NULL, 0)


CColdWater::CColdWater()
{
	m_fDamage = 5.0f;
	m_fDamageLow = 0.5f;
	m_fDamageHigh = 1.5f;
	m_fDamageInterval = 1.0f;
}


CColdWater::~CColdWater()
{
}


void CColdWater::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_COLDWATER;
	CopyPathName(m_SurfaceSprite, "sprites\\world\\watercold.spr");

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 64.0f, 64.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}

	m_fSurfaceHeight = 2.0f;
}
