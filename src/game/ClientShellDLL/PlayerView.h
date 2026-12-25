// PlayerView.h -- a player as the clients see it: the parts of the body, the weapon and the name.
//
// cshell.dll 0x200bfe90 to 0x200c3020. The names are ours.

#ifndef __PLAYERVIEW_H__
#define __PLAYERVIEW_H__

#include "ClientGlobals.h"
#include "PolyStrip.h"
#include "Pool.h"
#include "Rotation.h"

#define NUM_VIEW_PARTS			16
#define NUM_VIEW_ATTACHMENTS	5
#define NUM_VIEW_WEAPONS		13
#define MAX_PLAYER_VIEWS		0x20

// The user flags of a player.
#define VIEWFLAG_WEAPONSHIFT	22
#define VIEWFLAG_WEAPONMASK		0x0f
#define VIEWFLAG_ARMOR_HANDS	0x04000000		// the parts of the armor
#define VIEWFLAG_ARMOR_FEET		0x08000000
#define VIEWFLAG_ARMOR_HIPS		0x10000000
#define VIEWFLAG_ARMOR_TORSO	0x20000000
#define VIEWFLAG_ARMOR_SHOULDERS	0x40000000
#define VIEWFLAG_ARMOR_HEAD		0x80000000
#define VIEWFLAG_ARMOR			0xfc000000
#define VIEWFLAG_VIEW			0xffc00000		// the armor and the weapon

class WeaponEffect;
struct PlayerAttachment;

// Another model on a node. The size is 0x0c.
struct ViewAttachment
{
	HLOCALOBJ		m_hObject;			// +0x00
	int				m_nNode;			// +0x04: PART_
	bool			m_bCopyAnim;		// +0x08: it has the animation of the torso
};

// The player at the time of the death. Nothing reads the most of it. The size is 0x18.
struct ViewDeath
{
					ViewDeath()			{m_bSet = false;}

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

						PlayerView();							// 0x200bfff0
						~PlayerView();							// 0x200c0060

		void			Init();									// 0x200c0100
		void			ClearWeapons();							// 0x200c0240: each weapon is s_NoWeapon
		void			CreateWeapons();						// 0x200c02a0
		void			StopWeapons();							// 0x200c05a0
		void			Copy(PlayerView *pOther);				// 0x200c05d0

		// The flags are VIEWFLAG_ values. With bNew it makes the torso again.
		void			SetFlags(DDWORD dwNew, DDWORD dwOld, bool bNew);	// 0x200c0810
		void			UpdateArmor(DDWORD dwNew, DDWORD dwOld);			// 0x200c0990
		void			AddArmor(int nPart);								// 0x200c0b40
		void			RemoveArmor(int nPart);								// 0x200c0db0
		void			RemoveAll();										// 0x200c0e50
		void			UpdateAttachments(DDWORD dwNew, DDWORD dwOld, PlayerAttachment *pTable);	// 0x200c0ee0
		void			UpdateStarbearer(DDWORD dwNew, DDWORD dwOld);		// 0x200c0fa0
		void			UpdateBeastKing(DDWORD dwNew, DDWORD dwOld);		// 0x200c0fc0
		void			UpdateCelestial(DDWORD dwNew, DDWORD dwOld);		// 0x200c0fe0
		void			UpdateDemon(DDWORD dwNew, DDWORD dwOld);			// 0x200c1000
		void			AddAttachment(PlayerAttachment *pInfo);				// 0x200c1020
		void			RemoveAttachment(PlayerAttachment *pInfo, DDWORD dwFlags);	// 0x200c1230
		void			UpdateWeapon(int nNew, int nOld, DDWORD dwNew, DDWORD dwOld);	// 0x200c12c0
		void			RemoveWeapon(int nWeapon);							// 0x200c1370
		void			AddWeapon(int nWeapon);								// 0x200c1430

		void			Update();								// 0x200c1560: each frame
		HLOCALOBJ		CreatePart(char *pModel, char *pSkin, bool bColor);	// 0x200c1960
		void			ShowNodes();							// 0x200c1b50
		void			Show(bool bShow);						// 0x200c1bd0
		void			Term();									// 0x200c1ca0
		void			HideNodes(int nBody, bool bHide);		// 0x200c1d50: 1 = the nodes of the torso model

		void			SetAngles(float fYaw, float fPitch);	// 0x200c1da0
		void			ReadState();							// 0x200c1dd0
		void			PlaceDeadTorso();						// 0x200c1fe0
		void			PlaceTorso();							// 0x200c2040
		void			PlaceHead(HLOCALOBJ hHead, DVector *pPos, DRotation *pRot);		// 0x200c2430
		void			PlaceLockedTorso();						// 0x200c2550
		void			PlaceLockedHead(HLOCALOBJ hHead, DVector *pPos, DRotation *pRot);	// 0x200c25e0

		void			OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200c2600
		void			PlayAnim(D_WORD nAnim, bool bLoop, bool bRestart, bool bMask);		// 0x200c2670
		void			UpdateColor(DVector *pColor);			// 0x200c26e0: it does not use pColor
		void			StopEffects();							// 0x200c2790
		void			Gib();									// 0x200c2830: the body breaks
		bool			UpdateLightning(float fTime, bool bOn);	// 0x200c2a50

		WeaponEffect*	GetWeapon()			{return m_pWeapons[m_nWeapon];}

		DBYTE			m_nID;					// +0x00
		float			m_fScore;				// +0x04
		DDWORD			m_Unknown08;
		int				m_nCharacter;			// +0x0c: 0 to 3
		int				m_nWeapon;				// +0x10
		DDWORD			m_dwFlags;				// +0x14: VIEWFLAG_ARMOR
		int				m_nColor;				// +0x18
		int				m_nPing;				// +0x1c
		DDWORD			m_dwUserFlags;			// +0x20
		DVector			m_vColor;				// +0x24
		char			m_Name[0x21];			// +0x30
		char			m_Title[0x41];			// +0x51
		HLOCALOBJ		m_hParts[NUM_VIEW_PARTS];	// +0x94
		ViewAttachment	m_Attachments[NUM_VIEW_ATTACHMENTS];	// +0xd4
		HLOCALOBJ		m_hObject;				// +0x110: of the server: it has the legs
		HLOCALOBJ		m_hTorso;				// +0x114
		DRotation		m_rWaist;				// +0x118
		DVector			m_vPos;					// +0x128
		DVector			m_vUp;					// +0x134: of the waist
		DVector			m_vRight;				// +0x140
		DVector			m_vForward;				// +0x14c
		float			m_fPitch;				// +0x158
		float			m_fYaw;					// +0x15c
		float			m_fTorsoYaw;			// +0x160
		D_WORD			m_nAnim;				// +0x164
		bool			m_bLoop;				// +0x166
		bool			m_bTurn;				// +0x167: the torso turns to m_fYaw
		bool			m_bNewAnim;				// +0x168
		bool			m_Unknown169;
		bool			m_bDead;				// +0x16a
		bool			m_bMask;				// +0x16b: the mask of the character is on
		ViewDeath		m_Death;				// +0x16c
		WeaponEffect	*m_pWeapons[NUM_VIEW_WEAPONS];	// +0x184
		bool			m_Unknown1b8;
		bool			m_bGone;				// +0x1b9
		PolyStrip		m_Lightning[2];			// +0x1bc
		float			m_fAngle1;				// +0x43c: of the first cylinder
		float			m_fAngle2;				// +0x440
		float			m_fPhase;				// +0x444: 0 to 90, for the size
		StripColor		m_LightningColor;		// +0x448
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

						PlayerViewList() : Pool<PlayerViewItem>(MAX_PLAYER_VIEWS)
						{
							m_pFirst = 0;
						}
						~PlayerViewList()			{DeleteAll();}		// 0x200bfc10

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

		void			Remove(DBYTE nID)
		{
			PlayerViewItem *pPrev = 0;
			for(PlayerViewItem *pItem = m_pFirst; pItem; pItem = pItem->m_pNext)
			{
				if(pItem->m_View.m_nID == nID)
				{
					if(!pPrev)
						m_pFirst = pItem->m_pNext;
					else
						pPrev->m_pNext = pItem->m_pNext;
					pItem->m_View.Term();
					Free(pItem);
					m_nCount--;
					return;
				}
				pPrev = pItem;
			}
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

		int				m_nCount;			// +0x0c
		PlayerViewItem	*m_pFirst;			// +0x10
};

#endif  // __PLAYERVIEW_H__
