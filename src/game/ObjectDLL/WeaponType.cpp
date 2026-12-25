// WeaponType.cpp -- the data of the weapons.
//
// object.lto 0x10053a90 to 0x10053f40. The names are ours.

#include "WeaponType.h"
#include "CacheList.h"
#include "Random.h"
#include "RayCast.h"
#include "VectorNorm.h"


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


// True if the world or an object of the game is between two points.
bool WeaponType::IsBlocked(DVector vFrom, DVector vTo, float fDistance)
{
	bool bBlocked = false;
	DVector vDir;
	VEC_SUB(vDir, vTo, vFrom);
	float fLength = VEC_MAG(vDir);
	Normalize(&vDir);

	RayHit hit;
	hit.Cast(vFrom, vDir, fLength, INTERSECT_OBJECTS | INTERSECT_HPOLY | IGNORE_NONSOLID, FilterWorld, 0, 0x4043);
	if(hit.m_hObject)
	{
		HOBJECT hObject = hit.m_hObject;
		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(pObject && !pObject->Unknown22())
			bBlocked = true;
		if(hit.m_hObject == g_pServerDE->GetWorldObject())
			return true;
	}

	return bBlocked;
}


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
