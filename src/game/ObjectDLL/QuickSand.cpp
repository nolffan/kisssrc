// QuickSand.cpp -- CQuickSand, a volume of quicksand. It hurts an object when the eyes are below the surface.
//
// object.lto 0x10032f60 to 0x100332a0, and 0x10031bf0.

#include "QuickSand.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"


BEGIN_CLASS(CQuickSand)
	ADD_COLORPROP_FLAG(TroughColor, 68.0f, 54.0f, 33.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 128.0f, 100.0f, 54.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 2.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CQuickSand, CVolume, NULL, NULL, 0)


CQuickSand::CQuickSand()
{
	m_fDamage = 0.0f;
	m_fDamageLow = 0.0f;
	m_fDamageHigh = 0.0f;
	m_nGravity = 1;
	m_nFriction = 6;
}


CQuickSand::~CQuickSand()
{
}


void CQuickSand::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_QUICKSAND;
	CopyPathName(m_SurfaceSprite, "sprites/world/waterquick.spr");

	if(m_SurfaceSprite[0])
	{
		VEC_SET(m_vTroughColor, 128.0f, 128.0f, 128.0f);
		VEC_SET(m_vCrestColor, 255.0f, 255.0f, 255.0f);
	}
	else
	{
		VEC_SET(m_vTroughColor, 68.0f, 54.0f, 33.0f);
		VEC_SET(m_vCrestColor, 128.0f, 100.0f, 54.0f);
	}

	m_fSurfaceHeight = 2.0f;
}


// NOTE:	CColdTar and CQuickSand have the same code. The linker keeps one of them.
void CQuickSand::AffectPhysics(void *pData)
{
	ContainerPhysics *pPhysics = (ContainerPhysics*)pData;
	if(!pPhysics->m_hObject)
		return;

	CVolume::AffectPhysics(pData);

	CBaseClass *pObject = GetObjectOf(pPhysics->m_hObject);
	if(!pObject)
		return;

	CPlayerObj *pPlayer = GetPlayer(pPhysics->m_hObject);

	DVector vMin, vMax, vPos;
	DVector vVolMin, vVolMax, vVolPos;
	g_pServerDE->GetObjectDims(pPhysics->m_hObject, &vMin, &vMax);
	g_pServerDE->GetObjectPos(pPhysics->m_hObject, &vPos);
	g_pServerDE->GetObjectDims(m_hObject, &vVolMin, &vVolMax);
	g_pServerDE->GetObjectPos(m_hObject, &vVolPos);

	float fSurface = vVolPos.y + vVolMax.y;
	float fEyes;
	if(pPlayer)
	{
		DVector vEyes;
		pPlayer->GetEyeOffset(&vEyes);
		fEyes = vEyes.y + vPos.y;
	}
	else
		fEyes = vMax.y + vPos.y;

	if(fEyes - 3.0f < fSurface && !pObject->Unknown24() && pObject->Unknown22() == true)
	{
		DamageInfo info(25.0f, g_vZero, vPos, m_hObject, m_hObject, 0x10, 1);
		pObject->Unknown20(&info);
	}
}
