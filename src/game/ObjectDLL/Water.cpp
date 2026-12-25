// Water.cpp -- CWater, a volume of water.
//
// object.lto 0x100365d0 to 0x10036980.

#include "Water.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CWater)
	ADD_COLORPROP_FLAG(TroughColor, 64.0f, 64.0f, 128.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 192.0f, 192.0f, 255.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 7.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CWater, CVolume, NULL, NULL, 0)


CWater::CWater()
{
	m_nGravity = 3;
	m_nFriction = 2;
	CopyPathName(m_SurfaceSprite, "sprites\\world\\waterplain.spr");
}


CWater::~CWater()
{
}


void CWater::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);

	if(!m_SurfaceSprite[0])
		CopyPathName(m_SurfaceSprite, "sprites\\world\\waterplain.spr");

	*pCreate->m_pContainerCode = CC_WATER;

	if(m_SurfaceSprite[0])
	{
		m_fSurfaceHeight = 7.0f;
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 64.0f, 64.0f, 128.0f);
		VEC_SET(m_vCrestColor, 192.0f, 192.0f, 255.0f);
		m_fSurfaceHeight = 7.0f;
	}
}
