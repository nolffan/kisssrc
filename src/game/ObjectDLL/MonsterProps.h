// MonsterProps.h -- gives the properties of a spawner to its monster. (The names are ours.)
//
// object.lto: inline in 0x10094140 and 0x1009c740.

#ifndef __MONSTERPROPS_H__
#define __MONSTERPROPS_H__

#include "BaseMonster.h"
#include "MonsterSpawner.h"

inline void SetMonsterScript(CBaseMonster *pMonster, char *pScript)
{
	unsigned int i, j;
	for(i=0, j=0; i < STARTSCRIPT_LEN-1 && pScript[i]; i++, j++)
	{
		if(pScript[i] == '\\')
		{
			pMonster->m_StartScript[j] = '/';
			if(pScript[i+1] == '\\')
				i++;
		}
		else
			pMonster->m_StartScript[j] = pScript[i];
	}

	if(i < STARTSCRIPT_LEN-1)
		pMonster->m_StartScript[j] = 0;
	else
		pMonster->m_StartScript[STARTSCRIPT_LEN-1] = 0;

	if(pMonster->m_StartScript[0])
		pMonster->m_bStartScript = true;
	else
		pMonster->m_bStartScript = false;
}

inline void CopyMonsterProps(CMonsterSpawner *pSpawner, CBaseMonster *pMonster)
{
	SetMonsterScript(pMonster, pSpawner->m_StartScript);
	pMonster->m_bAlertGroup = pSpawner->m_bAlertGroup;
	pMonster->m_fGroupAlertRange = pSpawner->m_fGroupAlertRange;
	pMonster->m_bAlertNear = pSpawner->m_bAlertNear;
	pMonster->m_fNearAlertRange = pSpawner->m_fNearAlertRange;
	pMonster->m_bDeaf = pSpawner->m_bDeaf;
}

#endif  // __MONSTERPROPS_H__
