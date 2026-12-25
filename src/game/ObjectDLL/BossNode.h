// BossNode.h -- CBossNode and CBossNodeMgr, the points that a flying boss moves between.
//
// object.lto 0x10007900 to 0x10008ab0. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSNODE_H__
#define __BOSSNODE_H__

#include <string.h>
#include "BaseClass.h"
#include "SafeRef.h"

#define MAX_BOSSNODES		256
#define MAX_BOSSNODEMGRS	2
#define MAX_BOSSNODELINKS	12
#define MAX_BOSSNODENAMES	4
#define BOSSNODENAME_LEN	64

class CBossNodeMgr;

// The size is 0x2b4.
class CBossNode : public CBaseClass
{
	public:

						CBossNode(DBYTE nType=OT_WORLDMODEL);		// 0x10008100
		virtual			~CBossNode();								// 0x100081c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10008220
		virtual void	InitialUpdate(int nType);					// 0x100083a0
		virtual void	Update();									// 0x100083d0

		void			LinkNodes();							// 0x100085a0
		bool			IsBlocked();							// 0x10008a10: an object of LinkOnRemove is there
		void			SetMgr(int nMgr);						// 0x10008a30
		CBossNode*		GetRandomLink();						// 0x10008a50

		bool			IsDontLink(char *pName)
		{
			for(int i=0; i < m_nDontLinks; i++)
			{
				if(stricmp(pName, m_DontLink[i]) == 0)
					return true;
			}
			return false;
		}

		float			m_fMaxLinkDist;							// +0x54
		CBossNode		*m_Links[MAX_BOSSNODELINKS];			// +0x58
		int				m_nLinks;								// +0x88
		char			m_DontLink[MAX_BOSSNODENAMES][BOSSNODENAME_LEN];		// +0x8c
		int				m_nDontLinks;							// +0x18c
		int				m_nStep;								// +0x190
		float			m_fMaxLinkDistSqr;						// +0x194
		int				m_nMgr;									// +0x198
		CBossNodeMgr	*m_pMgr;								// +0x19c
		char			m_LinkOnRemove[MAX_BOSSNODENAMES][BOSSNODENAME_LEN];	// +0x1a0
		int				m_nLinkOnRemoves;						// +0x2a0
		SafeRef			m_hLinkOnRemove[MAX_BOSSNODENAMES];		// +0x2a4
};

struct BossNodeEntry
{
						BossNodeEntry()		{m_pNode = 0; m_bLinked = false;}

		CBossNode		*m_pNode;
		bool			m_bLinked;
};

// The size is 0x860.
class CBossNodeMgr : public CBaseClass
{
	public:

						CBossNodeMgr(DBYTE nType=OT_NORMAL);		// 0x10007d60
		virtual			~CBossNodeMgr();							// 0x10007dd0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10007de0
		virtual void	InitialUpdate(int nType);					// 0x10007e00

		CBossNode*		FindNearest(DVector *pPos, float fMaxDist);			// 0x10007e20
		CBossNode*		FindNextNode(DVector *pPos, DVector *pTarget);		// 0x10007ed0: the link nearest to pTarget
		CBossNode*		FindFarthest(DVector *pPos, float fMaxDist);		// 0x10007f80
		CBossNode*		FindByName(char *pName);							// 0x10008090
		void			SetLinked(CBossNode *pNode, bool bLinked);			// 0x100089d0

		void			AddNode(CBossNode *pNode)
		{
			m_Nodes[m_nNodes].m_pNode = pNode;
			m_Nodes[m_nNodes].m_bLinked = false;
			m_nNodes++;
		}

		CBossNode*		GetFirst()
		{
			m_nCurNode = 0;
			return m_Nodes[0].m_pNode;
		}

		CBossNode*		GetNext()
		{
			m_nCurNode++;
			if(m_nCurNode < m_nNodes)
				return m_Nodes[m_nCurNode].m_pNode;
			return 0;
		}

		BossNodeEntry	m_Nodes[MAX_BOSSNODES];			// +0x54
		int				m_nNodes;						// +0x854
		int				m_nCurNode;						// +0x858
		DDWORD			m_Unknown85c;					// no code of the class uses it
};

// The managers of the level.
class BossNodeMgrList
{
	public:

						BossNodeMgrList()
							{Clear();}

		void			Clear()
		{
			memset(m_pMgrs, 0, sizeof(m_pMgrs));
			m_nMgrs = 0;
		}

		int				m_nMgrs;						// 0x1014f680
		CBossNodeMgr	*m_pMgrs[MAX_BOSSNODEMGRS];		// 0x1014f684
};

extern BossNodeMgrList	g_BossNodeMgrs;					// 0x1014f680

void	ClearBossNodeMgrs();								// 0x10007d40

#endif  // __BOSSNODE_H__
