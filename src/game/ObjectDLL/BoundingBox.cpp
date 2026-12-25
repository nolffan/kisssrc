// BoundingBox.cpp -- CBoundingBox, an invisible box that gives its events to its owner.
//
// object.lto 0x100d5c10 to 0x100d6480.

#include <math.h>
#include "BoundingBox.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CBoundingBox)
END_CLASS_DEFAULT_FLAGS(CBoundingBox, CBaseClass, NULL, NULL, CF_HIDDEN | CF_ALWAYSLOAD)

BEGIN_CLASS(CBoundingBoxSave)
END_CLASS_DEFAULT_FLAGS(CBoundingBoxSave, CBaseClass, NULL, NULL, CF_HIDDEN)


IMPLEMENT_GAMECLASS(CBoundingBox)
IMPLEMENT_CREATE(CBoundingBoxSave)


CBoundingBox::CBoundingBox(DBYTE nType) : CBaseClass(nType)
{
	m_hOwner = 0;
}


CBoundingBox::~CBoundingBox()
{
	if(m_hOwner)
	{
		CBaseClass *pOwner = GetObjectOf(m_hOwner);
		if(pOwner)
			pOwner->Unknown19((DDWORD)this);
	}
	m_hOwner = 0;
}


CBaseClass* CreateUseBox(DVector *pCorner1, DVector *pCorner2, HOBJECT hOwner, DDWORD dwFlags)
{
	DVector vPos, vMin, vMax;

	VEC_ADD(vPos, *pCorner1, *pCorner2);
	VEC_MULSCALAR(vPos, vPos, 0.5f);
	VEC_SUB(vMax, *pCorner1, vPos);
	vMax.x = (float)fabs(vMax.x);
	vMax.y = (float)fabs(vMax.y);
	vMax.z = (float)fabs(vMax.z);

	if(vMax.x > 0.0f && vMax.y > 0.0f && vMax.z > 0.0f)
	{
		VEC_MULSCALAR(vMin, vMax, -1.0f);
		return CreateBox(&vPos, &vMin, &vMax, hOwner, dwFlags);
	}
	return 0;
}


CBaseClass* CreateBox(DVector *pPos, DVector *pMin, DVector *pMax, HOBJECT hOwner, DDWORD dwFlags)
{
	if(!hOwner)
		return 0;

	ObjectCreate create((DBYTE)0);
	DVector *pDst = create.m_pPos;
	VEC_COPY(*pDst, *pPos);

	CBoundingBox *pBox = CBoundingBox::Create(&create);
	if(!pBox)
		return 0;

	g_pServerDE->Physics()->SetObjectDims(pBox->m_hObject, pMin, pMax, 0);
	pBox->m_hOwner = hOwner;
	pBox->SetClipFlags((D_WORD)dwFlags);
	pBox->SetClipToFlags(0);
	return pBox;
}


void CBoundingBox::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	*pCreate->m_pFlags |= 0x1202000;
	*pCreate->m_pFlags &= ~FLAG_VISIBLE;
	*pCreate->m_pNextUpdate = 0.001f;
}


void CBoundingBox::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
}


void CBoundingBox::TouchNotify(ObjectRef hObject, float fForce)
{
	if(m_hOwner)
	{
		CBaseClass *pOwner = GetObjectOf(m_hOwner);
		if(pOwner)
			pOwner->Unknown6((DDWORD)this, hObject, fForce);
	}
}


void CBoundingBox::Unknown20(DamageInfo *pDamage)
{
	if(m_hOwner)
	{
		CBaseClass *pOwner = GetObjectOf(m_hOwner);
		if(pOwner)
			pOwner->Unknown20(pDamage);
	}
}


void CBoundingBox::Unknown18(DDWORD p1)
{
	if(m_hOwner)
	{
		CBaseClass *pOwner = GetObjectOf(m_hOwner);
		if(pOwner)
			pOwner->Unknown18(p1);
	}
}


DBYTE CBoundingBox::Unknown25()
{
	if(m_hOwner)
	{
		CBaseClass *pOwner = GetObjectOf(m_hOwner);
		if(pOwner)
			return pOwner->Unknown25();
	}
	return false;
}


void CBoundingBox::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
}


void CBoundingBox::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hOwner);
}


CBoundingBoxSave::CBoundingBoxSave(DBYTE nType) : CBoundingBox(nType)
{
	m_hOwner = 0;
}


CBoundingBoxSave::~CBoundingBoxSave()
{
	if(m_hOwner)
	{
		CBaseClass *pOwner = GetObjectOf(m_hOwner);
		if(pOwner)
			pOwner->Unknown19((DDWORD)this);
	}
	m_hOwner = 0;
}


CBaseClass* AddHitBox(DVector *pPos, DVector *pMin, DVector *pMax, HOBJECT hOwner, DDWORD dwClipFlags)
{
	if(!hOwner)
		return 0;

	ObjectCreate create((DBYTE)0);
	DVector *pDst = create.m_pPos;
	VEC_COPY(*pDst, *pPos);

	CBoundingBoxSave *pBox = CBoundingBoxSave::Create(&create);
	if(!pBox)
		return 0;

	g_pServerDE->Physics()->SetObjectDims(pBox->m_hObject, pMin, pMax, 0);
	pBox->m_hOwner = hOwner;
	pBox->SetClipFlags((D_WORD)dwClipFlags);
	pBox->SetClipToFlags(0);
	return pBox;
}
