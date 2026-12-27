// WeaponType.cpp -- the data of the weapons.
//
// object.lto 0x10053a90 to 0x10053f40. The names are ours.

#include "WeaponType.h"
#include "Random.h"
#include "Trace.h"
#include "VectorNorm.h"
#ifndef CLIENTSHELL
#include "BaseClass.h"
#include "CacheList.h"
#endif


WeaponType::WeaponType()
{
}


WeaponType::~WeaponType()
{
}


void WeaponType::ClearAnims()
{
	for(WeaponModel *pModel = m_pModels; pModel->m_pModel != WEAPONLIST_END; pModel++)
	{
		for(WeaponAnim *pAnim = pModel->m_Anims; pAnim->m_pName != WEAPONLIST_END; pAnim++)
			pAnim->m_nIndex = -1;
	}
}


float WeaponType::GetDamage()
{
	return GetDamage(m_fMinDamage, m_fMaxDamage);
}


float WeaponType::GetDamage(float fMin, float fMax)
{
	return RandomSpread((fMax - fMin) * 0.5f, 1.0f) + fMin;
}


// True if something other than hTarget is between two points.
bool WeaponType::IsBlocked(DVector vFrom, DVector vTo, HOBJECT hTarget)
{
	bool bBlocked = false;
	DVector vDir;
	vDir = vTo - vFrom;
	float fLength = vDir.Mag();
	Normalize(&vDir);

	TraceInfo hit;
	hit.TraceDir(vFrom, vDir, fLength, INTERSECT_OBJECTS | INTERSECT_HPOLY | IGNORE_NONSOLID, FilterWorld, 0, 0x4043);
#ifdef CLIENTSHELL
	if(hit.m_hObject != hTarget)
	{
		HOBJECT hWorld = 0;
		g_pPhysicsLT->GetWorldObject(&hWorld);
		if(hit.m_hObject == hWorld)
			return true;
	}
#else
	if(hit.m_hObject != hTarget)
	{
		CBaseClass *pObject = GetObjectOf(hit.m_hObject);
		if(pObject && !pObject->Unknown22())
			bBlocked = true;
		HOBJECT hObject = hit.m_hObject;
		if(hObject == g_pGameDE->GetWorldObject())
			return true;
	}
#endif

	return bBlocked;
}


#ifndef CLIENTSHELL
void WeaponType::Cache()
{
	for(WeaponModel *pModel = m_pModels; pModel->m_pModel != WEAPONLIST_END; pModel++)
	{
		g_CacheList.Add(FT_MODEL, pModel->m_pModel);
		if(pModel->m_pSkin)
			g_CacheList.Add(FT_TEXTURE, pModel->m_pSkin);
	}

	for(char **ppSprite = m_pSprites; *ppSprite != WEAPONLIST_END; ppSprite++)
		g_CacheList.Add(FT_SPRITE, *ppSprite);

	for(char **ppSound = m_pSounds; *ppSound != WEAPONLIST_END; ppSound++)
	{
		if(*ppSound)
			g_CacheList.Add(FT_SOUND, *ppSound);
	}
}


void ObjectRef::Set(CBaseClass *pObject)
{
	m_hObject = pObject->m_hObject;
}
#endif  // CLIENTSHELL
