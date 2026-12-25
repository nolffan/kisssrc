// PlayerDecls.h -- what the weapons and the HUD use of the players of a network game.
//
// The classes belong to the files PlayerView.h and NetClient.h of the client
// shell, which have all of their members. This file has the same guards, so
// that a source file gets only one of the two. The names are ours.

#ifndef __PLAYERDECLS_H__
#define __PLAYERDECLS_H__

#include "ClientGlobals.h"
#include "Rotation.h"

#ifndef __PLAYERVIEW_H__
#define __PLAYERVIEW_H__

#define NUM_VIEW_PARTS			16
#define NUM_VIEW_WEAPONS		13

class WeaponEffect;

// A model at a node of the player. The size is 0x0c.
struct ViewAttachment
{
	HLOCALOBJ		m_hObject;				// +0x00
	DDWORD			m_Unknown04[2];
};

#define NUM_VIEW_ATTACHMENTS	5

// The size is 0x458.
class PlayerView
{
	public:

						~PlayerView();							// 0x200c0060

		void			SetFlags(DDWORD dwNew, DDWORD dwOld, bool bNew);	// 0x200c0810
		void			UpdateArmor(DDWORD dwNew, DDWORD dwOld);	// 0x200c0990
		void			Update();								// 0x200c1560
		void			ShowNodes();							// 0x200c1b50
		void			Show(bool bShow);						// 0x200c1bd0
		void			Term();									// 0x200c1ca0
		void			Gib();									// 0x200c2830: the body breaks

		DBYTE			m_nID;					// +0x00
		float			m_fScore;				// +0x04
		DDWORD			m_Unknown08;
		int				m_nCharacter;			// +0x0c: 0 to 3
		int				m_nWeapon;				// +0x10
		DDWORD			m_dwFlags;				// +0x14
		int				m_nColor;				// +0x18
		D_WORD			m_nPing;				// +0x1c
		DDWORD			m_dwUserFlags;			// +0x20
		DVector			m_vColor;				// +0x24
		char			m_Name[0x21];			// +0x30
		char			m_Title[0x41];			// +0x51
		HLOCALOBJ		m_hParts[NUM_VIEW_PARTS];	// +0x94
		ViewAttachment	m_Attachments[NUM_VIEW_ATTACHMENTS];	// +0xd4
		HLOCALOBJ		m_hObject;				// +0x110
		HLOCALOBJ		m_hTorso;				// +0x114
		DBYTE			m_Unknown118[0x6c];
		WeaponEffect	*m_pWeapons[NUM_VIEW_WEAPONS];	// +0x184
		bool			m_Unknown1b8;
		bool			m_bGone;				// +0x1b9
		DBYTE			m_Unknown1ba[0x29e];
};

// An item of the list. The size is 0x468.
class PlayerViewItem
{
	public:

		virtual void	Init();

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


#ifndef __NETCLIENT_H__
#define __NETCLIENT_H__

#include "ClientData.h"

// The size is 0x2a98.
class NetClient
{
	public:

		DBYTE			m_Unknown0000[0x296c];
		PlayerViewList	m_Views;				// +0x296c
		int				m_nCharacter;			// +0x2980: of this client
		DBYTE			m_nID;					// +0x2984: of this client
		ClientData		m_Data;					// +0x2988
};

extern NetClient	g_NetClient;		// 0x201c5db0

#endif  // __NETCLIENT_H__


#ifndef __CAMERASTATES_H__
#define __CAMERASTATES_H__

void	GetViewRotation(Rotation *pRot);				// 0x200aafa0: without the recoil of the weapon
bool	IsPlayerCamera();								// 0x200ab020

#endif  // __CAMERASTATES_H__


#ifndef __MOVEMGR_H__
#define __MOVEMGR_H__

// Moves the player. The size is 0x1ec.
class MoveMgr
{
	public:

		bool			ReadSceneCommands();						// 0x200a7f80: false if no scene moves the player
		void			SetTarget(DVector vPos);					// 0x200be630: the player goes to this point
		void			ClearTarget();								// 0x200be650
		bool			IsBlocked();								// 0x200be670: the speed is not that of the target
		void			SetTargetSpeed(float fSpeed);				// 0x200be6f0
		bool			IsAtTarget(float fDist, bool bMove);		// 0x200be720

		DBYTE			m_Unknown00[0x44];
		DDWORD			m_dwFlags;				// +0x44: CONTROL_
};

// The box of the player. The class does not own them, but its file does.
extern DVector	g_vPlayerMin;		// 0x201c5d88: -20, -48, -20
extern DVector	g_vPlayerMax;		// 0x201c5d78: 20, 48, 20

#endif  // __MOVEMGR_H__


#ifndef __CLIENTINVENTORY_H__
#define __CLIENTINVENTORY_H__

#include "Inventory.h"

// The items of the player of this client. The size is 0x14.
class ClientInventory : public Inventory
{
	public:

		bool			Remove(int nID, int nCount, bool bSend);	// 0x200b8230

		CClientShell	*m_pShell;				// +0x10
};

#endif  // __CLIENTINVENTORY_H__


// The two models of a weapon in the hand of another player: a weapon can have one for each hand.
struct WeaponEffectModel
{
	HLOCALOBJ		m_hModels[3];			// +0x00
};

// The weapon that another player has. Only one member is known.
class WeaponEffect
{
	public:

		DBYTE				m_Unknown00[0x3c];
		WeaponEffectModel	*m_pModel;			// +0x3c
};

#endif  // __PLAYERDECLS_H__
