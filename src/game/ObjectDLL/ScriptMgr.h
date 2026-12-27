// ScriptMgr.h -- CScriptMgr, which loads the scripts of the monsters, and CScriptRunner.
//
// object.lto 0x10096fd0 to 0x10097a60. The names of the members are ours.

#ifndef __SCRIPTMGR_H__
#define __SCRIPTMGR_H__

#include "BaseClass.h"
#include "AIScript.h"

template<class T>
struct ListNode
{
				ListNode()		{m_pNext = 0;}

	T			m_pItem;
	ListNode	*m_pNext;
};

// A list of pointers. The new items are the first ones.
template<class T>
class PtrLinkList
{
	public:

					PtrLinkList()	{m_pFirst = 0; m_nItems = 0;}
					~PtrLinkList()
		{
			while(m_pFirst)
			{
				ListNode<T> *pNext = m_pFirst->m_pNext;
				delete m_pFirst;
				m_pFirst = pNext;
			}
			m_nItems = 0;
		}

		void		Add(T pItem)
		{
			ListNode<T> *pNode = new ListNode<T>;
			pNode->m_pItem = pItem;
			pNode->m_pNext = m_pFirst;
			m_pFirst = pNode;
			m_nItems++;
		}

		void		DeleteItems()
		{
			while(m_pFirst)
			{
				ListNode<T> *pNext = m_pFirst->m_pNext;
				if(m_pFirst->m_pItem)
				{
					delete m_pFirst->m_pItem;
					m_pFirst->m_pItem = 0;
				}
				delete m_pFirst;
				m_pFirst = pNext;
			}
			m_nItems = 0;
		}

		ListNode<T>	*m_pFirst;
		int			m_nItems;
};

#define SCRIPTPATH_LEN	0x7f

// The size is 0xe0.
class CScriptMgr : public CBaseClass
{
	public:

						CScriptMgr() : CBaseClass(OT_NORMAL)		// in 0x10097090
						{
							m_bLoaded = false;
							m_pMaster = 0;
						}
						~CScriptMgr();									// 0x10097140

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10097200
		virtual void	InitialUpdate(int nType);						// 0x100972e0
		virtual void	Update();										// 0x10097310

		AIScript*		FindScript(char *pName)
		{
			if(m_bLoaded)
			{
				for(ListNode<AIScript*> *pNode=m_Scripts.m_pFirst; pNode; pNode=pNode->m_pNext)
				{
					AIScript *pScript = pNode->m_pItem;
					if(pScript && !stricmp(pScript->m_Name, pName))
						return pScript;
				}
			}
			return 0;
		}

		PtrLinkList<AIScript*>	m_Scripts;		// +0x54
		AIScript		*m_pMaster;				// +0x5c
		char			m_MasterScript[SCRIPTPATH_LEN];	// +0x60
		bool			m_bLoaded;				// +0xdf
};

// Starts a script for a group or for a monster. The size is 0x154.
class CScriptRunner : public CBaseClass
{
	public:

						CScriptRunner() : CBaseClass(OT_NORMAL)	{m_bDone = false;}	// in 0x10097510

		virtual DDWORD	ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead);	// 0x100978c0
		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100975a0
		virtual void	InitialUpdate(int nType);						// 0x100976f0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10097990
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10097920

		void			Run();											// 0x10097720

		char			m_TargetGroup[64];		// +0x54
		char			m_TargetMonster[127];	// +0x94
		char			m_ScriptName[64];		// +0x113
		bool			m_bDone;				// +0x153
};

extern CScriptMgr	*g_pScriptMgr;				// 0x10158868

#endif  // __SCRIPTMGR_H__
