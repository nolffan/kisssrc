// ColdTar.cpp -- CColdTar, a volume of cold tar. It hurts an object when the eyes are below the surface.
//
// object.lto 0x100318b0 to 0x10031da0.

#include "ColdTar.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"


BEGIN_CLASS(CColdTar)
	ADD_COLORPROP_FLAG(TroughColor, 0.0f, 0.0f, 0.0f, PF_HIDDEN)
	ADD_COLORPROP_FLAG(CrestColor, 32.0f, 32.0f, 40.0f, PF_HIDDEN)
	ADD_REALPROP_FLAG(SurfaceHeight, 1.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CColdTar, CVolume, NULL, NULL, 0)


CColdTar::CColdTar()
{
	m_fDamage = 0.0f;
	m_fDamageLow = 0.0f;
	m_fDamageHigh = 0.0f;
	m_nGravity = 1;
	m_nFriction = 6;
}


CColdTar::~CColdTar()
{
}


void CColdTar::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_COLDTAR;
	CopyPathName(m_SurfaceSprite, "sprites/world/watertar.spr");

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

	m_fSurfaceHeight = 1.0f;
}


// NOTE:	CColdTar and CQuickSand have the same code. The linker keeps one of them.
void CColdTar::AffectPhysics(void *pData)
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
