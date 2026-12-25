// JackInTheBox.h -- jackInBoxItem_t, and jackInTheBox_t, the bomb that the item throws.
//
// object.lto 0x100c8e10 to 0x100ca700. The names of the classes and of the
// properties are in the retail binary. The other names are ours.

#ifndef __JACKINTHEBOX_H__
#define __JACKINTHEBOX_H__

#include "PickupItem.h"

class jackInBoxItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c8fb0
};


// The size is 0xfc.
class jackInTheBox_t : public CBaseClass
{
	public:

						jackInTheBox_t(DBYTE nType=OT_MODEL);		// 0x100c9380
						~jackInTheBox_t();							// 0x100c9510

		DECLARE_GAMECLASS(jackInTheBox_t)		// 0x100c92b0, 0x100c9330

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c9580
		virtual void	InitialUpdate(int nType);					// 0x100c9630
		virtual void	Update();									// 0x100c97c0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100c9d70
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100ca570
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100ca510
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100c97b0

		void			Explode();									// 0x100ca070

		HOBJECT			m_hOwner;				// +0x54: the player
		DVector			m_vHitNormal;			// +0x58
		float			m_fLastTime;			// +0x64
		Timer			m_Timer68;				// +0x68: not used
		Timer			m_ExplodeTimer;			// +0x7c
		Timer			m_PeekTimer;			// +0x90
		Timer			m_CloseTimer;			// +0xa4
		Timer			m_SolidTimer;			// +0xb8
		Timer			m_ArmTimer;				// +0xcc
		float			m_fAngle;				// +0xe0: degrees for each update
		bool			m_bOnGround;			// +0xe4
		bool			m_bStopNext;			// +0xe5

		// From the external data.
		float			m_fDamageRange;			// +0xe8
		float			m_fMinDamage;			// +0xec
		float			m_fMaxDamage;			// +0xf0
		float			m_fActivateRange;		// +0xf4
		float			m_fPlayerActivateRange;	// +0xf8
};


#define MAX_JACK_BOXES		40

// The boxes that are in the level.
class JackInTheBoxList
{
	public:

					JackInTheBoxList();					// 0x100ca620
					~JackInTheBoxList()					{}

		void		Add(ObjectRef hBox);				// 0x100ca640
		void		Remove(ObjectRef hBox);				// 0x100ca660
		void		RemoveAt(int nIndex);				// 0x100ca690
		void		Clear();							// 0x100ca6a0
		void		RemoveOwner(HOBJECT hOwner);		// 0x100ca6c0

		HOBJECT		m_hBoxes[MAX_JACK_BOXES];
};

extern JackInTheBoxList	g_JackInTheBoxes;		// 0x1015a5b8

#endif  // __JACKINTHEBOX_H__
