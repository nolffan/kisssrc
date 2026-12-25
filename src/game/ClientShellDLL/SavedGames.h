// SavedGames.h -- what the menus to save and to load a game have in common.
//
// The names are ours.

#ifndef __SAVEDGAMES_H__
#define __SAVEDGAMES_H__

#include "ClientGlobals.h"
#include "SaveFile.h"

#define NUM_SAVE_WEAPONS	12
#define NUM_SAVE_ARMOR		6
#define NUM_CHARACTERS		4

class SavedGames : public SaveList<SaveFolderNode>
{
	public:

		// SaveFolder starts with the list, and its function uses only the list.
		SaveFolderNode* Add(int nType, char *pName)
		{
			return ((SaveFolder*)this)->Add(nType, pName);
		}

		SaveFolderNode* Get(int nGame)
		{
			SaveFolderNode *pNode = m_pFirst;
			for(int i=0; pNode; i++)
			{
				if(i == nGame)
					return pNode;
				pNode = pNode->m_pNext;
			}
			return 0;
		}
};

#endif  // __SAVEDGAMES_H__
