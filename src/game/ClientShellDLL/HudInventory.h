// HudInventory.h -- the items that the player has, in a row at the top of the screen.
//
// cshell.dll 0x200a0f40 to 0x200a2e40. The names are ours.

#ifndef __HUDINVENTORY_H__
#define __HUDINVENTORY_H__

#include "EffectDecls.h"
#include "HudMgr.h"
#include "Inventory.h"

#define NUM_INVENTORY_MODELS	10
#define NUM_INVENTORY_PLACES	11
#define MAX_INVENTORY_KEYS		4

// The model of an item and the polygon behind it. The size is 0x104.
struct HudItemModel
{
	ObjectRef		m_hModel;			// +0x00
	ObjectRef		m_hUnknown04;		// +0x04: always NULL
	StripPoly		m_Poly;				// +0x08
	int				m_nItem;			// +0xfc: 0 if free, NUM_ITEMS for a place without an item
	float			m_fAngle;			// +0x100
};

// A place in the row. The size is 0x10.
struct HudItemPlace
{
	InventoryNode	*m_pNode;			// +0x00
	float			m_fX;				// +0x04: on the screen
	float			m_fY;				// +0x08
	float			m_fScale;			// +0x0c
};

// The size is 0xbdc.
class HudInventory : public HudItem
{
	public:

						HudInventory(int nID, HudMgr *pMgr);			// 0x200a0f40
		virtual			~HudInventory();								// slot 0: 0x200a11f0

		virtual void	Update(float fTime);							// slot 1: 0x200a1740
		virtual void	Draw(float fTime);								// slot 2: 0x200a19a0
		virtual void	GetSize(int *pWidth, int *pHeight);				// slot 3: 0x200a1240
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a1260
		virtual bool	CanAutoHide();									// slot 6: 0x200a2e20

		void			Unknown1990();									// 0x200a1990: empty
		void			UpdatePlaces();									// 0x200a19d0
		void			UpdateMove(float fTime);						// 0x200a1b90
		void			DrawItems(float fTime);							// 0x200a1d00
		InventoryNode*	GetFirst();										// 0x200a28b0
		InventoryNode*	GetLast();										// 0x200a28f0
		InventoryNode*	GetNext(int nItem, bool bWrap);					// 0x200a2930
		InventoryNode*	GetPrev(int nItem, bool bWrap);					// 0x200a2980
		HudItemModel*	FindModel(int nItem);							// 0x200a29d0
		HudItemModel*	CreateModel(int nItem);							// 0x200a2a10
		void			FreeModel(HudItemModel *pModel);				// 0x200a2c70
		void			FreeModels();									// 0x200a2d00
		HudItemModel*	CreateEmpty();									// 0x200a2d30
		void			FreeEmpty();									// 0x200a2e00

		HudItemModel	m_Models[NUM_INVENTORY_MODELS];	// +0x0a0
		HudItemPlace	m_Places[NUM_INVENTORY_PLACES];	// +0xac8: 5 is the center
		int				m_nItem;			// +0xb78: the item in the center, or 0
		int				m_nNextItem;		// +0xb7c
		int				m_nFrame;			// +0xb80: the frame of the last UpdatePlaces
		Timer			m_Timer;			// +0xb84: nothing starts it
		float			m_fNextTime;		// +0xb98: the arrow is bright until this is 0
		float			m_fPrevTime;		// +0xb9c
		Timer			m_MoveTimer;		// +0xba0
		int				m_nMove;			// +0xbb4: 1 to the next item, -1 to the item before
		float			m_fMove;			// +0xbb8: in degrees
		int				m_nKeys[MAX_INVENTORY_KEYS];	// +0xbbc: 1 for "prev", -1 for "next"
		int				m_nNumKeys;			// +0xbcc
		bool			m_bWrap;			// +0xbd0: Draw sets it to false
		ObjectRef		m_hContainer;		// +0xbd4: for the polygons. Nothing deletes it.
		bool			m_bInfo;			// +0xbd8: the keys go to HudInfo
};

#endif  // __HUDINVENTORY_H__
