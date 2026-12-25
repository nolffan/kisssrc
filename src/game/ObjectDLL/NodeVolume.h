// NodeVolume.h -- CNodeVolume, a part of the level in the net of paths. Not complete.
//
// object.lto 0x10094ce0 to 0x10095a00. The names of the members are ours.

#ifndef __NODEVOLUME_H__
#define __NODEVOLUME_H__

#include "BaseClass.h"
#include "Random.h"

#define NODE_LINKS	8

struct NodePath
{
	short		m_nNext;			// the index of the next volume on the path
	short		m_nCount;			// how many volumes there are on the path
};

// The size is 0x180.
class CNodeVolume : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CNodeVolume)		// 0x10094e80

		// The start of the link that goes to a volume. If there is more than
		// one link, the function selects one. (0x10074090)
		bool		GetLinkStart(CNodeVolume *pGoal, DVector *pPos)
		{
			if(m_pPaths)
			{
				int nNext = m_pPaths[pGoal->m_nIndex].m_nNext;
				int nFound = 0;
				int nLinks[NODE_LINKS];

				for(int i=0; i < m_nLinks; i++)
				{
					if(m_pLinks[i]->m_nIndex == nNext)
						nLinks[nFound++] = i;
				}

				if(nFound)
				{
					*pPos = m_vStart[nLinks[RandomInt(0, nFound-1)]];
					return true;
				}
			}

			pPos->z = pPos->y = pPos->x = 0.0f;
			return false;
		}

		// The end of the first link that goes to a volume.
		bool		GetLinkEnd(CNodeVolume *pGoal, DVector *pPos)
		{
			if(m_pPaths)
			{
				for(int i=0; i < m_nLinks; i++)
				{
					if(m_pLinks[i]->m_nIndex == m_pPaths[pGoal->m_nIndex].m_nNext)
					{
						*pPos = m_vEnd[i];
						return true;
					}
				}
			}
			return false;
		}

		DDWORD		m_Unknown54;
		CNodeVolume	*m_pLinks[NODE_LINKS];		// +0x58
		DVector		m_vStart[NODE_LINKS];		// +0x78
		DVector		m_vEnd[NODE_LINKS];			// +0xd8
		DBYTE		m_Unknown138[0x20];
		int			m_nLinks;					// +0x158
		DDWORD		m_Unknown15c;
		int			m_nIndex;					// +0x160
		NodePath	*m_pPaths;					// +0x164: for each volume
		DBYTE		m_Unknown168[0x18];
};

#endif  // __NODEVOLUME_H__
