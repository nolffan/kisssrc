// SoulSoup.cpp -- CSoulSoup, a volume of souls.
//
// object.lto 0x10033620 to 0x10033960.

#include "SoulSoup.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CSoulSoup)
	ADD_COLORPROP_FLAG(TroughColor, 79.0f, 32.0f, 32.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 192.0f, 79.0f, 79.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 7.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CSoulSoup, CVolume, NULL, NULL, 0)


CSoulSoup::CSoulSoup()
{
	m_fDamage = 25.0f;
	m_fDamageLow = 0.75f;
	m_fDamageHigh = 1.25f;
	m_fDamageInterval = 0.5f;
	m_nGravity = 3;
	m_nFriction = 3;
}


CSoulSoup::~CSoulSoup()
{
}


void CSoulSoup::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_SOULSOUP;
	CopyPathOnly(m_SurfaceSprite, "sprites\\world\\watersoul.spr");

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 79.0f, 32.0f, 32.0f);
		VEC_SET(m_vCrestColor, 192.0f, 79.0f, 79.0f);
	}

	m_fSurfaceHeight = 3.5f;
}
