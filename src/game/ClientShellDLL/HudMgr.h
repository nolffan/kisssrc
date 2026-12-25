// HudMgr.h -- the numbers and the pictures on the screen during the game.
//
// cshell.dll 0x2009f5b0 to 0x200a0bc0. The names are ours.

#ifndef __HUDMGR_H__
#define __HUDMGR_H__

#include "ClientGlobals.h"
#include "HudView.h"
#include "Timer.h"

class CClientShell;
class DisplayMgr;
class HudMgr;

enum HudItemID
{
	HUD_HEALTH,				// 0x200ff270
	HUD_AMMO,				// 0x200ff294
	HUD_INVENTORY,			// 0x200ff2b8
	HUD_WEAPONS,			// 0x200ff330
	HUD_ARMOR,				// 0x200ff354
	HUD_CLUE,				// 0x200ff2e4
	HUD_CHAOS,				// 0x200ff308
	HUD_SCORE,				// 0x200ff378: retail does not make this item
	HUD_TIME,				// 0x200ff39c: retail does not make this item
	HUD_STATS,				// 0x200ff3c0
	HUD_TIMERS,				// 0x200ff3e4
	HUD_INFO,				// 0x200ff408
	NUM_HUDITEMS,

	// The names that other files of the client shell use.
	HUD_3			= HUD_WEAPONS,
	HUD_4			= HUD_ARMOR,
	HUD_9			= HUD_STATS
};

// Where an item is. The coordinates are for a screen of 640 x 480.
enum
{
	HUDPOS_TOP			= 0x01,		// the item slides up
	HUDPOS_BOTTOM		= 0x02,		// from the bottom; the item slides down
	HUDPOS_LEFT			= 0x04,		// the item slides to the left
	HUDPOS_RIGHT		= 0x08,		// from the right; the item slides to the right
	HUDPOS_SCALEX		= 0x10,		// scaled with the width of the screen
	HUDPOS_SCALEY		= 0x20,
	HUDPOS_CENTER		= 0x40		// from the center of the screen
};

struct HudSurface
{
	char			*m_pFile;			// +0x00: NULL ends the list
	HSURFACE		m_hSurface;			// +0x04
	DDWORD			m_nWidth;			// +0x08
	DDWORD			m_nHeight;			// +0x0c
};

struct HudFont
{
	char			*m_pName;			// +0x00: NULL ends the list
	int				m_nFont;			// +0x04: the number in g_HudFonts
};

// For the last argument of the functions that draw.
#define HUDDRAW_CENTER		0x01		// x is the center
#define HUDDRAW_MIDDLE		0x02		// y is the middle

#define HUD_TEXT_SIZE		0x400

// One part of the screen. The size is 0xa0.
class HudItem
{
	public:

						HudItem(int nID, HudMgr *pMgr);					// 0x2009ff00
		virtual			~HudItem();										// slot 0: 0x2009ff80

		virtual void	Update(float fTime) = 0;						// slot 1
		virtual void	Draw(float fTime);								// slot 2: 0x200a0530
		virtual void	GetSize(int *pWidth, int *pHeight);				// slot 3: 0x200a01f0
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a0220
		virtual void	Unknown5(int p1);								// slot 5: 0x200a0a40
		virtual bool	CanAutoHide();									// slot 6: 0x200a0a50
		virtual void	Save(HMESSAGEWRITE hWrite);						// slot 7: 0x200a0a60
		virtual void	Load(HMESSAGEREAD hRead);						// slot 8: 0x200a0b10

		void			LoadSurfaces();									// 0x2009ffe0
		void			SetPos(int x, int y, DDWORD nFlags);			// 0x200a0090
		void			GetPos(int *pX, int *pY);						// 0x200a0110
		void			UpdateSlide(float fTime);						// 0x200a0420
		void			ClipRect(DRect *pRect);							// 0x200a0540
		void			Unknown543(int p1, int p2);						// 0x200a0550: not sure

		// These draw on the main surface.
		HudSurface*		DrawSurface(int x, int y, DBYTE nFlags, int nSurface);	// 0x200a0560
		HudSurface*		DrawSurface(int x, int y, DBYTE nFlags, int nSurface, DRect *pRect);	// 0x200a0610
		void			DrawNumber(int nFont, int x, int y, int n, DBYTE nFlags);	// 0x200a06e0
		void			DrawText(int nFont, int x, int y, char *pText, DBYTE nFlags);	// 0x200a0750
		void			DrawMax(int nFont, int x, int y, int nMax, char *pFormat);	// 0x200a07c0
		void			DrawVertical(int nFont, int x, int y, char *pText, DBYTE nFlags);	// 0x200a0830
		void			DrawFormat(int nFont, int x, int y, int nFlags, char *pFormat, ...);	// 0x200a0920
		void			Enable(bool bEnable);							// 0x200a0980

		// The size of a point of the screen at a distance.
		void			GetPointSize(float fDist, float *pX, float *pY);	// 0x200a0990

		bool			IsVisible()		{return (m_bOn || m_nSlide) && m_bEnabled;}

		float			GetSlideX()		{return m_fSlideX;}
		float			GetSlideY()		{return m_fSlideY;}
		float			GetSlideStop()	{return m_fSlideStop;}

		int				m_nID;				// +0x04
		CClientShell	*m_pShell;			// +0x08
		HudMgr			*m_pMgr;			// +0x0c
		int				m_nX;				// +0x10
		int				m_nY;				// +0x14
		DDWORD			m_nPosFlags;		// +0x18
		float			m_fScaleX;			// +0x1c
		float			m_fScaleY;			// +0x20
		DDWORD			m_Unknown24;
		DisplayMgr		*m_pDisplay;		// +0x28
		HDECOLOR		m_hTransparent;		// +0x2c
		HSURFACE		m_hScreen;			// +0x30
		int				m_nScreenWidth;		// +0x34
		int				m_nScreenHeight;	// +0x38
		HudSurface		*m_pSurfaces;		// +0x3c
		HudFont			*m_pFonts;			// +0x40
		bool			m_bEnabled;			// +0x44
		bool			m_bOn;				// +0x45
		int				m_nWidth;			// +0x48: from GetSize
		int				m_nHeight;			// +0x4c
		int				m_nSlide;			// +0x50: 1 or -1 when the item slides
		Timer			m_SlideTimer;		// +0x54
		float			m_fSlideX;			// +0x68
		float			m_fSlideY;			// +0x6c
		float			m_fSlideStop;		// +0x70
		bool			m_Unknown74;
		bool			m_bAutoHide;		// +0x75
		Timer			m_HideTimer;		// +0x78
		char			m_Key[16];			// +0x8c: the name of the key
		int				m_nCommand;			// +0x9c: the command of the key
};

// The data of the command "timer".
struct HudTimerData
{
	float			m_fDuration;		// +0x00
	float			m_fElapsed;			// +0x04
	int				m_nTimer;			// +0x08: a HudTimerID
};

enum HudTimerID
{
	HUDTIMER_0,
	HUDTIMER_FREEAMMO,				// the weapons do not need ammo
	HUDTIMER_CHARGE,				// the attacks have ATTACK_CHARGE
	HUDTIMER_3,
	HUDTIMER_HAWKEYES,
	HUDTIMER_5,
	HUDTIMER_6,
	NUM_HUDTIMERS
};

// The time of the level, and the times of the items that work for a limited time.
// The size is 0x12c.
class HudTimers : public HudItem
{
	public:

						HudTimers(int nID, HudMgr *pMgr);				// 0x200a43b0
		virtual			~HudTimers()	{}								// slot 0: 0x200a4490

		virtual void	Update(float fTime);							// slot 1: 0x200a44c0
		virtual void	GetSize(int *pWidth, int *pHeight);				// slot 3: 0x200a44a0
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a4690
		virtual void	Unknown5(int p1);								// slot 5: 0x200a4920
		virtual void	Save(HMESSAGEWRITE hWrite);						// slot 7: 0x200a4950
		virtual void	Load(HMESSAGEREAD hRead);						// slot 8: 0x200a4980

		void			DrawScore(float fTime);							// 0x200a4540
		void			DrawTime(float fTime);							// 0x200a4740
		float			GetFraction(int nTimer);						// 0x200a48e0

		Timer			m_Timers[NUM_HUDTIMERS];	// +0xa0
};

extern HudFont	g_HudFontList[];		// 0x20113560: all items use these fonts

// The size is 0x11c.
class HudMgr
{
	public:

						HudMgr();								// 0x2009f5b0
						~HudMgr();								// 0x2009f640

		void			Init(CClientShell *pShell);				// 0x2009f6b0
		void			Update(float fTime);					// 0x2009f920
		void			Draw(float fTime);						// 0x2009f9b0
		void			ReadKeys();								// 0x2009fa30
		void			Enable(bool bEnable);					// 0x2009fad0
		void			Command(int nItem, char *pCommand);		// 0x2009fae0
		void			Command(int nItem, char *pCommand, void *pData);	// 0x2009fb00
		bool			IsOn();									// 0x2009fb30
		void			SetOn(bool bOn);						// 0x2009fb40
		void			ShowMore();								// 0x2009fb50
		void			ShowLess();								// 0x2009fbc0
		int				FindNearestLayout(int *pCount);			// 0x2009fc20
		int				FindLayout();							// 0x2009fcc0
		void			SetLayout();							// 0x2009fd10
		void			Unknown9fd70(int p1);					// 0x2009fd70: slot 5 of all items
		bool			IsVisible();							// 0x2009fda0
		void			Save(HMESSAGEWRITE hWrite);				// 0x2009fea0
		void			Load(HMESSAGEREAD hRead);				// 0x2009fed0

		bool			IsItemVisible(int nItem)
		{
			return m_pItems[nItem] && m_pItems[nItem]->IsVisible();
		}

		HudTimers*		GetTimers()		{return (HudTimers*)m_pItems[HUD_TIMERS];}

		CClientShell	*m_pShell;				// +0x00
		HudItem			*m_pItems[NUM_HUDITEMS];	// +0x04
		DisplayMgr		*m_pDisplay;			// +0x34
		bool			m_bEnabled;				// +0x38
		bool			m_bOn;					// +0x39
		int				m_nLayout;				// +0x3c: -1 if the items are not a layout
		HudView			m_View;					// +0x40
		float			m_fHealth;				// +0x110: from MID_PLAYER_INFOCHANGE
		float			m_Unknown114;
		float			m_Unknown118;
};

#endif  // __HUDMGR_H__
