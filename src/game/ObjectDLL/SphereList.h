// SphereList.h -- the objects that touch a sphere. (The names are ours.)

#ifndef __SPHERELIST_H__
#define __SPHERELIST_H__

#include "cpp_server_de.h"

extern ServerDE	*g_pServerDE;

class SphereList
{
	public:

		SphereList(DVector *pPos, float fRadius)
		{
			m_pList = g_pServerDE->FindObjectsTouchingSphere(pPos, fRadius);
			m_pLink = 0;
		}

		~SphereList()						// 0x100172f0
		{
			if(m_pList)
			{
				g_pServerDE->RelinquishList(m_pList);
				m_pList = 0;
			}
			m_pLink = 0;
		}

		ObjectLink*	GetNext()
		{
			if(m_pLink)
				m_pLink = m_pLink->m_pNext;
			else if(m_pList && m_pList->m_nInList >= 1)
				m_pLink = m_pList->m_pFirstLink;
			else
				m_pLink = 0;

			return m_pLink;
		}

		// The same, but with the handle. False at the end of the list.
		bool		GetNextObject(HOBJECT *phObject)
		{
			if(m_pLink)
			{
				m_pLink = m_pLink->m_pNext;
				if(!m_pLink)
					return false;
			}
			else
			{
				if(!m_pList || m_pList->m_nInList < 1)
					return false;
				m_pLink = m_pList->m_pFirstLink;
			}

			*phObject = m_pLink->m_hObject;
			return true;
		}

		ObjectList	*m_pList;			// +0x00
		ObjectLink	*m_pLink;			// +0x04
};

#endif  // __SPHERELIST_H__
