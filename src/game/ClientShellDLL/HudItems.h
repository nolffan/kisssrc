// HudItems.h -- the simple items of the HUD.
//
// cshell.dll 0x200a0bc0 to 0x200a49b0. The names are ours.

#ifndef __HUDITEMS_H__
#define __HUDITEMS_H__

#include "HudMgr.h"

// The health. The size is 0xa4.
class HudHealth : public HudItem
{
	public:

						HudHealth(int nID, HudMgr *pMgr);				// 0x200a0bc0
		virtual			~HudHealth()	{}							// slot 0: 0x200a0c90

		virtual void	Update(float fTime);							// slot 1: 0x200a0ca0

		float			m_fHealth;			// +0xa0
};

// The ammo of the weapon in the hand. The size is 0xa4.
class HudAmmo : public HudItem
{
	public:

						HudAmmo(int nID, HudMgr *pMgr);				// 0x200a0d80
		virtual			~HudAmmo()	{}							// slot 0: 0x200a0e50

		virtual void	Update(float fTime);							// slot 1: 0x200a0e60

		DDWORD			m_Unknowna0;
};

// What the player can do: a picture that a trigger sets for each frame.
// The size is 0xbc.
class HudClue : public HudItem
{
	public:

						HudClue(int nID, HudMgr *pMgr);					// 0x200a2e40
		virtual			~HudClue()	{}									// slot 0: 0x200a2f30

		virtual void	Update(float fTime);							// slot 1: 0x200a2fa0
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a2f40

		int				m_nClue;			// +0xa0: -1 for none
		int				m_nItem;			// +0xa4: the small picture, or -1
		Timer			m_Timer;			// +0xa8
};

// A state of the player: a picture that goes on and off. The size is 0x2c.
struct HudState
{
					HudState();													// 0x200a3780

	void			Init(int nSurface, int nTimer, int nPriority);				// 0x200a37a0
	void			Save(HMESSAGEWRITE hWrite);									// 0x200a37c0
	void			Load(HMESSAGEREAD hRead);									// 0x200a3830

	int				m_nTimer;				// +0x00: a HudTimerID, or -1
	int				m_nSurface;				// +0x04
	bool			m_bOn;					// +0x08
	Timer			m_Timer;				// +0x0c: to the next change of m_bBright
	int				m_bBright;				// +0x20
	bool			m_bBeat;				// +0x24
	int				m_nPriority;			// +0x28: the item shows only the highest
};

enum
{
	HUDSTATE_INVULNERABLE,
	HUDSTATE_RAGE,
	HUDSTATE_CHAOSHEART,
	HUDSTATE_PURE,
	HUDSTATE_HAWKEYES,
	HUDSTATE_DROWNING,
	HUDSTATE_DROWN_BLOOD,
	HUDSTATE_DROWN_DAMAGE,
	NUM_HUDSTATES
};

// The states of the player, for example the chaos heart. The size is 0x200.
class HudChaos : public HudItem
{
	public:

						HudChaos(int nID, HudMgr *pMgr);				// 0x200a30c0
		virtual			~HudChaos()	{}									// slot 0: 0x200a3230

		virtual void	Update(float fTime);							// slot 1: 0x200a32a0
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a3240
		virtual void	Unknown5(int p1);								// slot 5: 0x200a36f0
		virtual void	Save(HMESSAGEWRITE hWrite);						// slot 7: 0x200a3720
		virtual void	Load(HMESSAGEREAD hRead);						// slot 8: 0x200a3750

		void			SetState(int nState);							// 0x200a3670
		void			ClearState(int nState);							// 0x200a36b0
		void			Reset();										// 0x200a36d0

		HudState		m_States[NUM_HUDSTATES];	// +0xa0
};

// The weapons that the player has. The size is 0xa0.
class HudWeapons : public HudItem
{
	public:

						HudWeapons(int nID, HudMgr *pMgr);				// 0x200a38b0
		virtual			~HudWeapons()	{}							// slot 0: 0x200a3970

		virtual void	Update(float fTime);							// slot 1: 0x200a3980
};

// The parts of the armor. The size is 0xa4.
class HudArmor : public HudItem
{
	public:

						HudArmor(int nID, HudMgr *pMgr);				// 0x200a3b20
		virtual			~HudArmor()	{}							// slot 0: 0x200a3bf0

		virtual void	Update(float fTime);							// slot 1: 0x200a3c00

		DDWORD			m_nArmor;			// +0xa0: from PlayerView::m_dwFlags
};

// Retail does not make this item: HudStats has its place. The size is 0xa0.
class HudScore : public HudItem
{
	public:

						HudScore(int nID, HudMgr *pMgr);				// 0x200a3d10
		virtual			~HudScore()	{}							// slot 0: 0x200a3dd0

		virtual void	Update(float fTime);							// slot 1: 0x200a3de0
};

// Retail does not make this item: HudTimers has its place. The size is 0x12c.
class HudTime : public HudItem
{
	public:

						HudTime(int nID, HudMgr *pMgr);					// 0x200a3df0
		virtual			~HudTime()	{}									// slot 0: 0x200a3ed0

		virtual void	Update(float fTime);							// slot 1: 0x200a3f90
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a3ee0
		virtual void	Save(HMESSAGEWRITE hWrite);						// slot 7: 0x200a3fe0
		virtual void	Load(HMESSAGEREAD hRead);						// slot 8: 0x200a4010

		float			GetFraction(int nTimer);						// 0x200a3fa0

		Timer			m_Timers[NUM_HUDTIMERS];	// +0xa0
};

// The numbers of the level, or the best players of a network game. The size is 0xa0.
class HudStats : public HudItem
{
	public:

						HudStats(int nID, HudMgr *pMgr);				// 0x200a4040
		virtual			~HudStats()	{}							// slot 0: 0x200a4100

		virtual void	Update(float fTime);							// slot 1: 0x200a4150
		virtual void	GetSize(int *pWidth, int *pHeight);				// slot 3: 0x200a4110
};

#endif  // __HUDITEMS_H__
