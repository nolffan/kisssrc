// PlayerView.h -- a player as the clients see it: the parts of the body, the weapon and the name.
//
// cshell.dll 0x200bfe90 to 0x200c3020. The names are ours.

#ifndef __PLAYERVIEW_H__
#define __PLAYERVIEW_H__

#include "ClientGlobals.h"
#include "Rotation.h"
#include "Pool.h"

#define NUM_VIEW_PARTS			16
#define NUM_VIEW_ATTACHMENTS	5
#define NUM_VIEW_WEAPONS		13
#define MAX_PLAYER_VIEWS		0x20

class WeaponEffect;

// Another model on a node. The size is 0x0c.
struct ViewAttachment
{
	HLOCALOBJ		m_hObject;			// +0x00
	int				m_nNode;			// +0x04: PART_
	bool			m_bCopyAnim;		// +0x08: it has the animation of the torso
};

// A lightning between two parts of the body: a model instance. The class is
// that of 0x200b36e0. The size is 0x140.
struct ViewLightning
{
	DBYTE			m_Unknown00[0x134];
	float			m_fWidth;			// +0x134
	DBYTE			m_Unknown138[8];
};

// The size is 0x458.
class PlayerView
{
	public:

		void			Term();									// 0x200c1ca0
		void			Show(bool bShow);						// 0x200c1bd0
		void			SetAngles(float fYaw, float fPitch);	// 0x200c1da0
		void			OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200c2600

		// The arguments bLoop, bRestart and bMask are not sure.
		void			PlayAnim(int nAnim, bool bLoop, bool bRestart, bool bMask);		// 0x200c2670

		DBYTE			m_nID;					// +0x00
		float			m_fScore;				// +0x04
		DDWORD			m_Unknown08;
		int				m_nCharacter;			// +0x0c: 0 to 3
		int				m_nWeapon;				// +0x10
		DDWORD			m_dwFlags;				// +0x14
		int				m_nColor;				// +0x18
		int				m_nPing;				// +0x1c
		DDWORD			m_dwUserFlags;			// +0x20
		DVector			m_vColor;				// +0x24
		char			m_Name[0x21];			// +0x30
		char			m_Title[0x41];			// +0x51
		HLOCALOBJ		m_hParts[NUM_VIEW_PARTS];	// +0x94
		ViewAttachment	m_Attachments[NUM_VIEW_ATTACHMENTS];	// +0xd4
		HLOCALOBJ		m_hObject;				// +0x110
		HLOCALOBJ		m_hTorso;				// +0x114
		DRotation		m_rWaist;				// +0x118
		DVector			m_vPos;					// +0x128
		DVector			m_Unknown134;
		DVector			m_Unknown140;
		DVector			m_Unknown14c;
		float			m_fPitch;				// +0x158
		float			m_fYaw;					// +0x15c
		float			m_fTorsoYaw;			// +0x160
		D_WORD			m_nAnim;				// +0x164
		bool			m_bLoop;				// +0x166
		bool			m_Unknown167;
		bool			m_bNewAnim;				// +0x168
		bool			m_Unknown169;
		bool			m_bDead;				// +0x16a
		bool			m_bMask;				// +0x16b: the mask of the character is on
		DBYTE			m_Unknown16c[0x14];
		bool			m_Unknown180;
		WeaponEffect	*m_pWeapons[NUM_VIEW_WEAPONS];	// +0x184
		bool			m_Unknown1b8;
		bool			m_bGone;				// +0x1b9
		ViewLightning	m_Lightning[2];			// +0x1bc
		float			m_fLightning[7];		// +0x43c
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

		void			Sort();						// 0x200bfd40: with the scores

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

		void			Free(PlayerViewItem *pItem)
		{
			if(pItem - m_pItems < m_nMax)
			{
				pItem->Clear();
				if(pItem)
				{
					pItem->m_pNextFree = m_pFree;
					pItem->m_bUsed = false;
					m_pFree = pItem;
				}
			}
		}

		int				m_nMax;				// +0x00
		PlayerViewItem	*m_pItems;			// +0x04
		PlayerViewItem	*m_pFree;			// +0x08
		int				m_nCount;			// +0x0c
		PlayerViewItem	*m_pFirst;			// +0x10
};

#endif  // __PLAYERVIEW_H__
