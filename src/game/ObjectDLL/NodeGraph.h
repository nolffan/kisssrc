// NodeGraph.h -- the net of the node volumes, to find the paths. (The names are ours.)
//
// object.lto 0x10087b80 to 0x10087e00.

#ifndef __NODEGRAPH_H__
#define __NODEGRAPH_H__

#include <string.h>
#include "NodeVolume.h"

#define NO_DIST		1000000000.0f

// The size is 0x50.
class GraphNode
{
	public:

						GraphNode()
		{
			for(int i=0; i < NODE_LINKS; i++)
				m_nLinks[i] = -1;
			m_bDone = false;
			m_fDist = NO_DIST;
			m_nPrev = -1;
			m_nCount = 0;
		}

		void			AddLink(int nNode, float fDist)
		{
			if(m_nCount < NODE_LINKS)
			{
				m_nLinks[m_nCount] = nNode;
				m_fDists[m_nCount] = fDist;
				m_nCount++;
			}
		}

		int				GetLink(int i)
						{return (i < m_nCount && i < NODE_LINKS) ? m_nLinks[i] : 0;}
		float			GetLinkDist(int i)
						{return (i >= m_nCount) ? -1.0f : m_fDists[i];}

		int				m_nLinks[NODE_LINKS];	// +0x00: indexes of nodes
		float			m_fDists[NODE_LINKS];	// +0x20
		bool			m_bDone;				// +0x40
		int				m_nCount;				// +0x44
		float			m_fDist;				// +0x48: from the start
		int				m_nPrev;				// +0x4c
};

class NodeGraph
{
	public:

						NodeGraph()								// 0x10087b90
		{
			m_pNodes = 0;
			m_nMax = 0;
			m_nNodes = 0;
		}
						~NodeGraph()							// 0x10087bc0
		{
			if(m_pNodes)
				delete[] m_pNodes;
		}

		// Gives the index, or -1.
		int				Add(GraphNode *pNode)
		{
			if(m_nNodes >= m_nMax)
			{
				int nOld = m_nMax;
				m_nMax += 32;
				GraphNode **pNew = new GraphNode*[m_nMax];
				if(!pNew)
					return -1;
				memset(pNew, 0, m_nMax * sizeof(GraphNode*));
				for(int i=0; i < nOld; i++)
					pNew[i] = m_pNodes[i];
				if(m_pNodes)
					delete[] m_pNodes;
				m_pNodes = pNew;
			}
			m_pNodes[m_nNodes] = pNode;
			m_nNodes++;
			return m_nNodes - 1;
		}

		void			Clear()
		{
			memset(m_pNodes, 0, m_nMax * sizeof(GraphNode*));
			m_nNodes = 0;
		}

		void			BuildPaths(int nStart, NodePath **ppPaths);	// 0x10087be0

		GraphNode		**m_pNodes;			// +0x00
		int				m_nMax;				// +0x04
		int				m_nNodes;			// +0x08
};

extern NodeGraph	*g_pNodeGraph;			// 0x101367ac

#endif  // __NODEGRAPH_H__
