// CharMgr.h -- the lists of the players, of the monsters and of one more type.
//
// object.lto 0x1007cf00 to 0x1007d490. The names are ours, but for the name of the class.

#ifndef __CHARMGR_H__
#define __CHARMGR_H__

#include "cpp_server_de.h"

enum CharType
{
	CHAR_PLAYER,
	CHAR_TYPE1,
	CHAR_TYPE2
};

struct CharNode
{
				CharNode()		{m_pNext = 0;}

	HOBJECT		m_hObject;
	CharNode	*m_pNext;
};

int		CompareHandles(HOBJECT h1, HOBJECT h2);	// 0x1007d200: 0 if they are equal

class CharList
{
	public:

					CharList()	{m_pHead = 0; m_nCount = 0;}
					~CharList()	{Clear();}

		void		Clear()
		{
			while(m_pHead)
			{
				CharNode *pNext = m_pHead->m_pNext;
				delete m_pHead;
				m_pHead = pNext;
			}
			m_nCount = 0;
		}

		void		Add(HOBJECT hObject);

		void		Copy(CharList *pOther)
		{
			Clear();
			for(CharNode *pNode = pOther->m_pHead; pNode; pNode = pNode->m_pNext)
				Add(pNode->m_hObject);
		}

		bool		Has(HOBJECT hObject)
		{
			for(CharNode *pNode = m_pHead; pNode; pNode = pNode->m_pNext)
			{
				if(pNode->m_hObject == hObject)
					return true;
			}
			return false;
		}

		// Puts the objects of this list that pOther does not have into pMissing.
		void		GetMissing(CharList *pOther, CharList *pMissing)
		{
			pMissing->Clear();
			for(CharNode *pNode = m_pHead; pNode; pNode = pNode->m_pNext)
			{
				if(!pOther->Has(pNode->m_hObject))
					pMissing->Add(pNode->m_hObject);
			}
		}

		CharNode*	Find(HOBJECT hObject)
		{
			for(CharNode *pNode=m_pHead; pNode; pNode=pNode->m_pNext)
			{
				if(CompareHandles(hObject, pNode->m_hObject) == 0)
					return pNode;
			}
			return 0;
		}

		void		Remove(CharNode *pNode)
		{
			CharNode *pPrev = 0;
			CharNode *pCur = m_pHead;
			while(pCur && pCur != pNode)
			{
				pPrev = pCur;
				pCur = pCur->m_pNext;
			}
			if(pCur)
			{
				CharNode *pNext = pCur->m_pNext;
				if(pPrev)
					pPrev->m_pNext = pNext;
				else
					m_pHead = pNext;
				m_nCount--;
				delete pCur;
			}
		}

		CharNode	*m_pHead;
		int			m_nCount;
};

struct CharIter
{
	CharList	m_List;
	CharNode	*m_pCur;
};

int		CompareHandles(HOBJECT h1, HOBJECT h2);

// The size is 0x28.
class CharMgr
{
	public:

					CharMgr();
					~CharMgr();

		bool		Add(HOBJECT hObject, int nType);
		bool		Remove(HOBJECT hObject, int nType);
		HOBJECT		GetFirst(int nType);
		HOBJECT		GetNext(HOBJECT hObject, int nType);
		HOBJECT		GetNext(int nType);
		void		Clear();

		DDWORD		m_Unknown00;
		CharIter	m_Players;			// +0x04
		CharIter	m_Type2;			// +0x10
		CharIter	m_Type1;			// +0x1c
};

extern CharMgr	*g_pCharMgr;			// 0x10157724

// The first player. There must be one.
void	GetPlayerPos(DVector *pPos);	// 0x1007d400
void	GetPlayerObject(HOBJECT *phObject);	// 0x1007d430

#endif  // __CHARMGR_H__
