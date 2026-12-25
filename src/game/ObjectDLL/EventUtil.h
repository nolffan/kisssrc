// EventUtil.h -- what some events of the scripts have in common.
//
// object.lto. The names are ours. Retail has a copy in each function.

#ifndef __EVENTUTIL_H__
#define __EVENTUTIL_H__

#include "CharMgr.h"
#include "ObjectGroup.h"

inline ObjectGroup* FindObjectGroup(char *pName)
{
	for(int i=0; i < g_pObjectGroupMgr->m_nItems; i++)
	{
		if(stricmp(g_pObjectGroupMgr->m_pItems[i]->GetName(), pName) == 0)
			return g_pObjectGroupMgr->m_pItems[i];
	}
	return 0;
}

// The position of the first object of the group. The name "player" gives the player.
inline bool GetGroupPos(char *pName, DVector *pPos)
{
	if(stricmp(pName, "player") == 0)
	{
		GetPlayerPos(pPos);
		return true;
	}

	ObjectGroup *pGroup = FindObjectGroup(pName);
	if(pGroup)
	{
		HOBJECT hObject = pGroup->GetFirst();
		if(hObject)
		{
			g_pServerDE->GetObjectPos(hObject, pPos);
			return true;
		}
	}
	return false;
}

#endif  // __EVENTUTIL_H__
