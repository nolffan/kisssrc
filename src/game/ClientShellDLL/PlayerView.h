// PlayerView.h -- a player as the clients see it. Partial.
//
// The classes (cshell.dll 0x200bfe90 to 0x200c3020) belong to another file: only
// what the effects use is here. The names are ours.

#ifndef __PLAYERVIEW_H__
#define __PLAYERVIEW_H__

#include "ClientGlobals.h"
#include "Pool.h"

#define MAX_PLAYER_VIEWS		0x20

#define VIEWFLAG_ARMOR_FEET		0x08000000
#define VIEWFLAG_VIEW			0xffc00000		// the armor and the weapon

// The player at the time of the death. The size is 0x18.
struct ViewDeath
{
	float			m_fYaw;				// +0x00
	float			m_fPitch;			// +0x04
	D_WORD			m_nAnim;			// +0x08
	HMODELANIM		m_hAnim;			// +0x0c
	int				m_nCharacter;		// +0x10
	bool			m_bSet;				// +0x14
};

// The size is 0x458.
class PlayerView
{
	public:

						PlayerView();						// 0x200bfff0
						~PlayerView();						// 0x200c0060

		void			Init();								// 0x200c0100
		void			CreateWeapons();					// 0x200c02a0
		void			SetFlags(DDWORD dwNew, DDWORD dwOld, bool bNew);	// 0x200c0810
		void			Update();							// 0x200c1560: each frame
		void			ShowNodes();						// 0x200c1b50
		void			Term();								// 0x200c1ca0

		DBYTE			m_nID;					// +0x000
		DDWORD			m_Unknown04[2];
		int				m_nCharacter;			// +0x00c: 0 to 3
		DDWORD			m_Unknown10[4];
		DDWORD			m_dwUserFlags;			// +0x020
		DDWORD			m_Unknown24[59];
		HLOCALOBJ		m_hObject;				// +0x110: of the server: it has the legs
		HLOCALOBJ		m_hTorso;				// +0x114
		DDWORD			m_Unknown118[16];
		float			m_fPitch;				// +0x158
		float			m_fYaw;					// +0x15c
		float			m_fTorsoYaw;			// +0x160
		D_WORD			m_nAnim;				// +0x164
		bool			m_bLoop;				// +0x166
		bool			m_bTurn;				// +0x167: the torso turns to m_fYaw
		bool			m_bNewAnim;				// +0x168
		bool			m_Unknown169;
		bool			m_bDead;				// +0x16a
		bool			m_bMask;				// +0x16b
		ViewDeath		m_Death;				// +0x16c
		DDWORD			m_Unknown184[13];
		bool			m_Unknown1b8;
		bool			m_bGone;				// +0x1b9
		DDWORD			m_Unknown1bc[167];
};

// An object of the pool.
class ViewPoolItem
{
	public:

						ViewPoolItem()		{m_bUsed = false; m_pNextFree = 0;}

		virtual void	Init()				{}
		virtual void	Term()				{}

		bool			m_bUsed;			// +0x04
		ViewPoolItem	*m_pNextFree;		// +0x08
};

// An item of the list. The size is 0x468.
class PlayerViewItem : public ViewPoolItem
{
	public:

						PlayerViewItem()	{m_pNext = 0;}		// 0x200be9c0

		PlayerView		m_View;				// +0x00c
		PlayerViewItem	*m_pNext;			// +0x464
};

// The size is 0x14.
class PlayerViewList : public Pool<PlayerViewItem>
{
	public:

						PlayerViewList();	// not known here
						~PlayerViewList();	// 0x200bfc10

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

		// Gives the player with this number, or makes it. NULL if there is no room.
		PlayerView*		Add(DBYTE nID)
		{
			if(m_nCount >= MAX_PLAYER_VIEWS)
				return 0;

			PlayerView *pView = Find(nID);
			if(!pView)
			{
				PlayerViewItem *pItem = Alloc();
				if(!pItem)
					return 0;
				if(!m_pFirst)
				{
					m_pFirst = pItem;
					pItem->m_pNext = 0;
				}
				else
				{
					pItem->m_pNext = m_pFirst;
					m_pFirst = pItem;
				}
				pView = &pItem->m_View;
				pView->Init();
				pView->m_nID = nID;
				pView->CreateWeapons();
				m_nCount++;
			}
			return pView;
		}

		void			DeleteAll()
		{
			PlayerViewItem *pNext;
			for(PlayerViewItem *pItem = m_pFirst; pItem; pItem = pNext)
			{
				pNext = pItem->m_pNext;
				pItem->m_View.Term();
				Free(pItem);
			}
			m_nCount = 0;
			m_pFirst = 0;
		}

		int				m_nCount;			// +0x0c
		PlayerViewItem	*m_pFirst;			// +0x10
};

#endif  // __PLAYERVIEW_H__
