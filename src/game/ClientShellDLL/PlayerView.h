// PlayerView.h -- a player as the clients see it. Partial.
//
// The classes (cshell.dll 0x200bfe90 to 0x200c3020) belong to another file: only
// what the effects use is here. The names are ours.

#ifndef __PLAYERVIEW_H__
#define __PLAYERVIEW_H__

#include "ClientGlobals.h"

// The size is 0x458.
class PlayerView
{
	public:

		DBYTE			m_nID;					// +0x000
		DDWORD			m_Unknown04[67];
		HLOCALOBJ		m_hObject;				// +0x110
		DDWORD			m_Unknown114[209];
};

// An item of the list. The size is 0x468.
class PlayerViewItem
{
	public:

		virtual void	Unknown0();
		virtual void	Clear();

		bool			m_bUsed;			// +0x004
		PlayerViewItem	*m_pNextFree;		// +0x008
		PlayerView		m_View;				// +0x00c
		PlayerViewItem	*m_pNext;			// +0x464
};

// The size is 0x14.
class PlayerViewList
{
	public:

		// NULL if there is no player with this number.
		PlayerView*		Find(DBYTE nID)
		{
			for(PlayerViewItem *pItem = m_pFirst; pItem; pItem = pItem->m_pNext)
			{
				if(pItem->m_View.m_nID == nID)
					return &pItem->m_View;
			}
			return 0;
		}

		int				m_nMax;				// +0x00
		PlayerViewItem	*m_pItems;			// +0x04
		PlayerViewItem	*m_pFree;			// +0x08
		int				m_nCount;			// +0x0c
		PlayerViewItem	*m_pFirst;			// +0x10
};

#endif  // __PLAYERVIEW_H__
