// Slime.cpp -- CSlime, a volume of slime.
//
// object.lto 0x100332b0 to 0x10033610.

#include "Slime.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CSlime)
	ADD_COLORPROP_FLAG(TroughColor, 0.0f, 32.0f, 0.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 19.0f, 105.0f, 67.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 1.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CSlime, CVolume, NULL, NULL, 0)


CSlime::CSlime()
{
	m_fDamage = 10.0f;
	m_fDamageLow = 0.5f;
	m_fDamageHigh = 1.25f;
	m_fDamageInterval = 0.5f;
	m_nGravity = 3;
	m_nFriction = 3;
}


CSlime::~CSlime()
{
}


void CSlime::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_SLIME;
	CopyPathName(m_SurfaceSprite, "sprites\\world\\waterslime.spr");

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 0.0f, 32.0f, 0.0f);
		VEC_SET(m_vCrestColor, 19.0f, 105.0f, 67.0f);
	}

	m_fSurfaceHeight = 1.0f;
}
