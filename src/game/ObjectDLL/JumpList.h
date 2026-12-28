// JumpList.h -- a list of jump points (CJumpStart). (The names are ours.)
//
// object.lto. The code is in the range of CBladeMaster, 0x1007b570 to
// 0x1007c5b0, and inline.

#ifndef __JUMPLIST_H__
#define __JUMPLIST_H__

#include "DeadList.h"

class CJumpStart;

// The size is 0x18.
class JumpNode : public PoolItem
{
	public:

						JumpNode()		{m_pPrev = 0; m_pNext = 0;}

		virtual void	Init()			{m_pObject = 0;}	// 0x1006d3d0

		CBaseClass		*m_pObject;			// +0x0c
		JumpNode		*m_pPrev;			// +0x10
		JumpNode		*m_pNext;			// +0x14
};

// The first node is the newest. The size is 0x18.
class JumpList : public Pool<JumpNode>
{
	public:

						JumpList(int nMax) : Pool<JumpNode>(nMax)
		{
			m_pHead = 0;
			m_pTail = 0;
			m_nItems = 0;
		}

						~JumpList()		{Clear();}			// 0x1007bc40

		// Frees only the last node: the next node of the last node is always 0.
		// This is a retail error. The list lives for a short time only.
		void			Clear()								// 0x1007bcf0
		{
			if(m_pTail || m_pHead)
			{
				JumpNode *pNode = m_pTail;
				while(pNode)
				{
#ifdef KISSSRC_MODERN
					JumpNode *pNext = pNode->m_pPrev;
#else
					JumpNode *pNext = m_pTail->m_pNext;
#endif
					FreeInUse(pNode);
					pNode = pNext;
				}
				m_pTail = 0;
				m_pHead = 0;
				m_nItems = 0;
			}
		}

		void			Add(CBaseClass *pObject)
		{
			JumpNode *pNode = Alloc();
			if(!pNode)
				return;
			pNode->m_pObject = pObject;
			if(pNode < m_pItems || pNode - m_pItems >= m_nMax)
				return;

			if(!m_pHead || !m_pTail)
			{
				m_pHead = pNode;
				pNode->m_pPrev = 0;
				m_pHead->m_pNext = 0;
				m_pTail = pNode;
				pNode->m_pPrev = 0;
				m_pTail->m_pNext = 0;
				m_nItems = 1;
			}
			else
			{
				m_pHead->m_pPrev = pNode;
				pNode->m_pNext = m_pHead;
				pNode->m_pPrev = 0;
				m_pHead = pNode;
				m_nItems++;
			}
		}

		JumpNode		*m_pHead;			// +0x0c
		JumpNode		*m_pTail;			// +0x10
		int				m_nItems;			// +0x14
};

#endif  // __JUMPLIST_H__
