// NodeGraph.cpp -- the net of the node volumes, to find the paths. (The names are ours.)
//
// object.lto 0x10087b80 to 0x10087e00.

#include "NodeGraph.h"

NodeGraph	g_NodeGraph;						// 0x10157c30
NodeGraph	*g_pNodeGraph = &g_NodeGraph;


// ----------------------------------------------------------------------- //
//	ROUTINE:	NodeGraph::BuildPaths   [0x10087be0]
//
//	PURPOSE:	Finds the shortest path from each node to a node (Dijkstra). The
//				table gives the next node, and the number of nodes between.
// ----------------------------------------------------------------------- //

void NodeGraph::BuildPaths(int nStart, NodePath **ppPaths)
{
	if(nStart == 0)
		g_pServerDE->DebugOut("Building path table.");
	else if(nStart < m_nNodes)
		g_pServerDE->DebugOut(".");
	else
		g_pServerDE->DebugOut(".\n");

	int i;
	for(i=0; i < m_nNodes; i++)
	{
		if(m_pNodes[i])
		{
			m_pNodes[i]->m_bDone = false;
			m_pNodes[i]->m_fDist = NO_DIST;
			m_pNodes[i]->m_nPrev = -1;
		}
	}
	if(m_pNodes[nStart])
		m_pNodes[nStart]->m_fDist = 0.0f;

	int nBest, nDone;
	do
	{
		float fBest = NO_DIST;
		nBest = -1;
		nDone = 0;

		for(i=0; i < m_nNodes; i++)
		{
			if(m_pNodes[i] && !m_pNodes[i]->m_bDone)
			{
				if(m_pNodes[i]->m_fDist <= fBest && m_pNodes[i]->m_fDist != NO_DIST)
				{
					fBest = m_pNodes[i]->m_fDist;
					nBest = i;
				}
			}
			else
				nDone++;
		}

		if(nDone < m_nNodes && nBest != -1)
		{
			GraphNode *pBest = m_pNodes[nBest];
			pBest->m_bDone = true;
			for(int j=0; j < pBest->m_nCount; j++)
			{
				GraphNode *pNode = m_pNodes[pBest->GetLink(j)];
				if(pNode && !pNode->m_bDone)
				{
					float fDist = pBest->m_fDist + pBest->GetLinkDist(j);
					if(pNode->m_fDist > fDist)
					{
						pNode->m_fDist = fDist;
						pNode->m_nPrev = nBest;
					}
				}
			}
		}
	}
	while(nDone < m_nNodes && nBest != -1);

	NodePath *pPaths = new NodePath[m_nNodes];
	for(i=0; i < m_nNodes; i++)
	{
		if(i == nStart)
		{
			pPaths[i].m_nNext = -1;
			pPaths[i].m_nCount = 0;
		}
		else
		{
			short nCount = 0;
			int nNode = i;
			if(m_pNodes[i])
			{
				int nPrev = m_pNodes[i]->m_nPrev;
				while(nPrev != nStart && nPrev != -1)
				{
					nNode = nPrev;
					nCount++;
					nPrev = m_pNodes[nPrev]->m_nPrev;
				}
				if(nPrev == -1)
					nNode = -1;
			}
			pPaths[i].m_nNext = (short)nNode;
			pPaths[i].m_nCount = nCount;
		}
	}
	*ppPaths = pPaths;
}
