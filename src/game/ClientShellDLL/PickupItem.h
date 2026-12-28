// PickupItem.h -- how the items look that a player can take.
//
// cshell.dll 0x2007b660 to 0x2007e900. The names are ours.
//
// The parts of all items of one kind move in the same manner: for each kind
// there is an item without an object, and the visible items copy its parts.

#ifndef __PICKUPITEM_H__
#define __PICKUPITEM_H__

#include "SfxMgr.h"
#include "Rotation.h"
#include "Timer.h"

#define SFX_PICKUPITEM		0x41

// The kinds. The numbers agree with the bits ITEMFLAG_SFX0 to 7 of ItemTypes.h.
#define PICKUPSFX_SWIRL		0
#define PICKUPSFX_FIRE		1
#define PICKUPSFX_FOUNTAIN	2
#define PICKUPSFX_RING		3
#define PICKUPSFX_TURN		5
#define PICKUPSFX_ARMOR		6
#define PICKUPSFX_WEAPON	7

// The bits for Attach: the color. Without a bit the color is white.
#define PICKUPCOLOR_RED		0x1000
#define PICKUPCOLOR_BLUE	0x2000
#define PICKUPCOLOR_CYAN	0x4000		// 0.5, 0.96, 0.964
#define PICKUPCOLOR_GREEN	0x8000

// An item that moves up and down. The size is 0x54.
class PickupItem
{
	public:

						PickupItem();								// 0x2007bc90
						// The deleting destructor is at 0x2007bcd0.
		virtual			~PickupItem();								// 0x2007bcf0

		virtual void	Attach(ObjectRef object, DDWORD dwFlags);	// 0x2007bd00
		virtual void	Update(float fTime);						// 0x2007bf50

		float			GetRed()			{return m_fRed;}
		float			GetGreen()			{return m_fGreen;}
		float			GetBlue()			{return m_fBlue;}
		void			Appear(float fTime);						// 0x2007bdd0
		void			Float(float fTime);							// 0x2007bee0
		void			Turn(float fTime)
		{
			if(!m_bAppearing)
			{
				Rotation rot;
				g_pClientDE->GetObjectRotation(m_Object.m_hObject, &rot);
				g_pClientDE->EulerRotateY(&rot, fTime * MATH_PI);
				g_pClientDE->SetObjectRotation(m_Object.m_hObject, &rot);
			}
		}

		ObjectRef		m_Object;					// +0x04
		float			m_fRed;						// +0x08
		float			m_fGreen;					// +0x0c
		float			m_fBlue;					// +0x10
		bool			m_bVisible;					// +0x14
		float			m_fAppearTime;				// +0x18
		bool			m_bAppearing;				// +0x1c
		float			m_fMinTurn;					// +0x20: the smallest speed at the end of Appear
		bool			m_bStill;					// +0x24: the object of the server does not move
		float			m_fAngle;					// +0x28: of the motion up and down
		DVector			m_vPos;						// +0x2c
		DVector			m_vLastPos;					// +0x38
		int				m_nStillFrames;				// +0x44
		DVector			m_vShownPos;				// +0x48
#ifdef KISSSRC_MODERN
		float			m_fStillTime;
#endif
};

// Sprites that go around the item from the top to the bottom.

// The size is 0x48.
class SwirlPart
{
	public:

						SwirlPart()									// 0x2007c330
		{
			m_bUsed = false;
		}
						~SwirlPart();								// 0x2007c350

		void			Create(PickupItem *pItem, bool bSource, int nIndex);	// 0x2007c360
		void			Remove();									// 0x2007c560
		bool			Update(float fTime);						// 0x2007c5a0: false at the end
		float			GetAlpha()			{return m_fAlpha;}
		bool			Move(float fTime);							// 0x2007c6b0

		ObjectRef		m_Object;					// +0x00
		PickupItem		*m_pItem;					// +0x04
		bool			m_bSource;					// +0x08: the other parts copy this part
		int				m_nIndex;					// +0x0c
		bool			m_bUsed;					// +0x10
		DDWORD			m_Unknown14;
		float			m_fPitch;					// +0x18: degrees
		float			m_fYaw;						// +0x1c: degrees
		float			m_fSpeed;					// +0x20: of the pitch
		DVector			m_vOffset;					// +0x24
		Rotation		m_Rot;						// +0x30
		DDWORD			m_Unknown40;
		float			m_fAlpha;					// +0x44
};

#define NUM_SWIRLPARTS		24

// The size is 0x71c.
class SwirlPickup : public PickupItem
{
	public:

						SwirlPickup(bool bSource);					// 0x2007c110
						// The deleting destructor is at 0x2007c180.
						~SwirlPickup();								// 0x2007c1a0
		virtual void	Update(float fTime);						// 0x2007c220

		SwirlPart*		GetFreePart()
		{
			for(int i=0; i < NUM_SWIRLPARTS; i++)
			{
				if(!m_Parts[i].m_bUsed)
					return &m_Parts[i];
			}
			return 0;
		}

		bool			m_bSource;					// +0x54
		DDWORD			m_Unknown58;
		SwirlPart		m_Parts[NUM_SWIRLPARTS];	// +0x5c
};

// An item that only turns. The size is 0x54.
class TurnPickup : public PickupItem
{
	public:

						TurnPickup();								// 0x2007c7c0
						// The deleting destructor is at 0x2007c7e0.
						~TurnPickup();								// 0x2007c800
		virtual void	Update(float fTime);						// 0x2007c820
};

// Flames that go up.

// The size is 0x50.
class FirePart
{
	public:

						FirePart()									// 0x2007cba0
		{
			m_bUsed = false;
		}
						~FirePart();								// 0x2007cbd0

		void			Create(PickupItem *pItem, bool bSource, int nIndex, float fSize);	// 0x2007cbe0
		void			Remove();									// 0x2007ce10
		bool			Update(float fTime);						// 0x2007ce50
		float			GetAlpha()			{return m_fAlpha;}
		bool			Move(float fTime);							// 0x2007cfa0

		ObjectRef		m_Object;					// +0x00
		PickupItem		*m_pItem;					// +0x04
		bool			m_bSource;					// +0x08
		int				m_nIndex;					// +0x0c
		bool			m_bUsed;					// +0x10
		float			m_fSize;					// +0x14
		DVector			m_vOffset;					// +0x18
		Rotation		m_Rot;						// +0x24
		float			m_fScale;					// +0x34
		float			m_fAlpha;					// +0x38
		Timer			m_Timer;					// +0x3c
};

#define NUM_FIREPARTS		24

// The size is 0x7f0.
class FirePickup : public PickupItem
{
	public:

						FirePickup(bool bSource);					// 0x2007c8b0
						// The deleting destructor is at 0x2007c940.
						~FirePickup();								// 0x2007c960
		virtual void	Attach(ObjectRef object, DDWORD dwFlags);	// 0x2007c9e0
		virtual void	Update(float fTime);						// 0x2007ca70

		FirePart*		GetFreePart()
		{
			for(int i=0; i < NUM_FIREPARTS; i++)
			{
				if(!m_Parts[i].m_bUsed)
					return &m_Parts[i];
			}
			return 0;
		}

		bool			m_bSource;					// +0x54
		float			m_fSize;					// +0x58
		FirePart		m_Parts[NUM_FIREPARTS];		// +0x5c
		Timer			m_Timer;					// +0x7dc
};

// Sprites that jump out of the item.

// The size is 0x54.
class FountainPart
{
	public:

						FountainPart()								// 0x2007d2a0
		{
			m_bUsed = false;
		}
						~FountainPart();							// 0x2007d2d0

		void			Create(PickupItem *pItem, bool bSource, int nIndex);	// 0x2007d2e0
		void			Remove();									// 0x2007d540
		bool			Update(float fTime);						// 0x2007d580
		float			GetScale()			{return m_fScale;}
		float			GetAlpha()			{return m_fAlpha;}
		bool			Move(float fTime);							// 0x2007d6b0

		ObjectRef		m_Object;					// +0x00
		PickupItem		*m_pItem;					// +0x04
		bool			m_bSource;					// +0x08
		int				m_nIndex;					// +0x0c
		bool			m_bUsed;					// +0x10
		Timer			m_Timer;					// +0x14
		float			m_fRise;					// +0x28
		float			m_fYaw;						// +0x2c: degrees
		DVector			m_vOffset;					// +0x30
		Rotation		m_Rot;						// +0x3c
		float			m_fScale;					// +0x4c
		float			m_fAlpha;					// +0x50
};

#define NUM_FOUNTAINPARTS	24

// The size is 0x84c.
class FountainPickup : public PickupItem
{
	public:

						FountainPickup(bool bSource);				// 0x2007d040
						// The deleting destructor is at 0x2007d0d0.
						~FountainPickup();							// 0x2007d0f0
		virtual void	Update(float fTime);						// 0x2007d170

		FountainPart*	GetFreePart()
		{
			for(int i=0; i < NUM_FOUNTAINPARTS; i++)
			{
				if(!m_Parts[i].m_bUsed)
					return &m_Parts[i];
			}
			return 0;
		}

		bool			m_bSource;					// +0x54
		FountainPart	m_Parts[NUM_FOUNTAINPARTS];	// +0x58
		Timer			m_Timer;					// +0x838
};

// A ring of sprites that goes from the top to the bottom.

// The size is 0x48.
class RingPart
{
	public:

						RingPart()									// 0x2007dad0
		{
			m_bUsed = false;
		}
						// The deleting destructor is at 0x2007db00.
		virtual			~RingPart();								// 0x2007db20

		void			Create(PickupItem *pItem, bool bSource, int nIndex, float fPitch, float fYaw);	// 0x2007db30
		void			Remove();									// 0x2007dd10
		bool			Update(float fTime);						// 0x2007dd60
		float			GetAlpha()			{return m_fAlpha;}
		bool			Move(float fTime);							// 0x2007de80

		ObjectRef		m_Object;					// +0x04
		PickupItem		*m_pItem;					// +0x08
		bool			m_bSource;					// +0x0c
		int				m_nIndex;					// +0x10
		float			m_fPitch;					// +0x14
		float			m_fYaw;						// +0x18
		bool			m_bUsed;					// +0x1c
		DVector			m_vOffset;					// +0x20
		Rotation		m_Rot;						// +0x2c
		float			m_fAlpha;					// +0x3c
		float			m_fSpeed;					// +0x40
		float			m_Unknown44;				// +0x44: 1
};

#define NUM_RINGPARTS		16

// The size is 0x4f0.
class RingPickup : public PickupItem
{
	public:

						RingPickup(bool bSource);					// 0x2007d850
						// The deleting destructor is at 0x2007d900.
						~RingPickup();								// 0x2007d920
		virtual void	Update(float fTime);						// 0x2007d9a0

		bool			m_bSource;					// +0x54
		RingPart		m_Parts[NUM_RINGPARTS];		// +0x58
		Timer			m_Timer;					// +0x4d8
		float			m_fPitch;					// +0x4ec
};

// The model of the client depends on the character of the player. The size is 0x5c.
class ArmorPickup : public PickupItem
{
	public:

						ArmorPickup(int nItem);						// 0x2007df90
						// The deleting destructor is at 0x2007e1c0.
						~ArmorPickup();								// 0x2007e1e0
		virtual void	Attach(ObjectRef object, DDWORD dwFlags);	// 0x2007e270
		virtual void	Update(float fTime);						// 0x2007e2f0

		ObjectRef		m_Model;					// +0x54
		SwirlPickup		*m_pSwirl;					// +0x58
};

// The best weapon of the character. The size is 0x5c.
class WeaponPickup : public PickupItem
{
	public:

						WeaponPickup();								// 0x2007e410
						// The deleting destructor is at 0x2007e660.
						~WeaponPickup();							// 0x2007e680
		virtual void	Attach(ObjectRef object, DDWORD dwFlags);	// 0x2007e710
		virtual void	Update(float fTime);						// 0x2007e790

		ObjectRef		m_Model;					// +0x54
		SwirlPickup		*m_pSwirl;					// +0x58
};

#define MAX_PICKUPITEMS		75

class PickupItemCreator : public SfxCreator
{
	public:

						PickupItemCreator();						// 0x2007b660
						~PickupItemCreator();						// 0x2007b7e0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2007b8b0
		virtual void	Update(float fTime);						// 0x2007bae0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2007bbd0
		virtual void	Clear()				{m_List.DeleteAll();}	// 0x2007bc50

		OwnerPtrList<PickupItem>	m_List;			// +0x04, ~: 0x2007e8b0
};

#endif  // __PICKUPITEM_H__
