// NodeVolume.h -- CNodeVolume, a part of the level in the net of paths.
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

						CNodeVolume(DBYTE nType=OT_WORLDMODEL);			// 0x10094f00
						~CNodeVolume();									// 0x10094f70

		DECLARE_CLASSHANDLE(CNodeVolume)
		static CNodeVolume*	FromHandle(HOBJECT &hObject);				// 0x10094e80
		static CNodeVolume*	Get(HOBJECT hObject)	{return FromHandle(hObject);}

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10095000
		virtual void	InitialUpdate(int nType);						// 0x100950b0
		virtual void	Update();										// 0x10095210
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10095bb0

		bool		HasLink(ObjectList *pList, char *pName);			// 0x100952e0
		bool		FindLinks();										// 0x100953c0
		bool		GetBox(DVector *pMin, DVector *pMax);				// 0x10095a10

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

		// The link that this volume uses for a volume on a different path.
		CNodeVolume*	SelectLink(DVector vPos, CNodeVolume *pGoal, CNodeVolume *pNot)
		{
			if(!m_nLinks)
				return 0;

			int nGoal = pGoal->m_nIndex;
			int nBestCount = 0;
			int nDirect = -1;
			bool bDirect = false;
			int nBest = 0;
			int nBestLinks = 0;
			float fBestDist = 99999.0f;

			for(int i=0; i < m_nLinks; i++)
			{
				CNodeVolume *pLink = m_pLinks[i];
				if(!pLink || pLink == pNot)
					continue;

				NodePath *pPath = &pLink->m_pPaths[nGoal];
				if(pPath->m_nNext == -1)
				{
					if(pLink->m_nIndex == nGoal)
					{
						nDirect = i;
						bDirect = true;
					}
				}
				else if(pPath->m_nCount > nBestCount)
				{
					DVector vStart, vDiff;
					pLink->GetLinkStart(pGoal, &vStart);
					VEC_SUB(vDiff, vStart, vPos);
					fBestDist = VEC_MAG(vDiff);
					nBest = i;
					nBestLinks = pLink->m_nLinks;
					nBestCount = pLink->m_pPaths[nGoal].m_nCount;
				}
				else if(pPath->m_nCount == nBestCount && nBestCount)
				{
					DVector vStart, vDiff;
					pLink->GetLinkStart(pGoal, &vStart);
					VEC_SUB(vDiff, vStart, vPos);
					float fDist = VEC_MAG(vDiff);
					if(fDist < fBestDist)
					{
						nBest = i;
						fBestDist = fDist;
						nBestLinks = pLink->m_nLinks;
						nBestCount = pLink->m_pPaths[nGoal].m_nCount;
					}
				}
			}

			if(bDirect == true && nBestLinks < 2)
			{
				if(m_pLinks[nDirect]->m_nLinks > 1)
					nBest = nDirect;
			}

			return m_pLinks[nBest];
		}

		int			m_nStep;					// +0x54: the steps of Update
		CNodeVolume	*m_pLinks[NODE_LINKS];		// +0x58
		DVector		m_vStart[NODE_LINKS];		// +0x78
		DVector		m_vEnd[NODE_LINKS];			// +0xd8
		float		m_fDist[NODE_LINKS];		// +0x138: the length of each link
		int			m_nLinks;					// +0x158
		class GraphNode	*m_pNode;				// +0x15c
		int			m_nIndex;					// +0x160
		NodePath	*m_pPaths;					// +0x164: for each volume
		DVector		m_vMin;						// +0x168
		DVector		m_vMax;						// +0x174
};

extern bool		g_Unknown101587e4;			// 0x101587e4: the paths are ready

#endif  // __NODEVOLUME_H__
