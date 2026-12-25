// LevelEffectQuestBox.h -- CLevelEffectQuestBox, a box that gives an item to the player.
//
// object.lto 0x10040d80 to 0x10041560. The names of the functions and of the members are ours.

#ifndef __LEVELEFFECTQUESTBOX_H__
#define __LEVELEFFECTQUESTBOX_H__

#include "AnimState.h"
#include "BaseClass.h"
#include "SafeRef.h"
#include "StrCopy.h"

// The size is 0x88.
class pickupItem_t;

class CLevelEffectQuestBox : public CBaseClass
{
	public:

						CLevelEffectQuestBox();					// 0x10040df0
		virtual			~CLevelEffectQuestBox();				// 0x10040e80

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10040ef0
		virtual void	InitialUpdate(int nType);							// 0x10040fe0
		virtual void	Update();											// 0x100410b0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10041480
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100413f0
		virtual void	Unknown18(DDWORD p1);					// 0x100411a0: a player uses it

		void			Open(pickupItem_t *pItem);				// 0x10041220

		FixedString<32>	m_ItemName;				// +0x54
		SafeRef			m_Item;					// +0x74
		bool			m_bActive;				// +0x78: false if there is no item
		bool			m_bItemFound;			// +0x79
		bool			m_bOpened;				// +0x7a: the player cannot use it again for 3 s
		float			m_fOpenTime;			// +0x7c
		AnimState		m_Anim;					// +0x80
};

#endif  // __LEVELEFFECTQUESTBOX_H__
