// ScreenMgr.h -- the pictures that replace the game for some time: the pause, the scores, the start of a level.
//
// cshell.dll 0x200abc60 to 0x200ad8c0. The names are ours.

#ifndef __SCREENMGR_H__
#define __SCREENMGR_H__

#include "ClientGlobals.h"
#include "BitmapFont.h"

#include "DisplayMgr.h"

enum ScreenType
{
	SCREEN_NONE			= -1,
	SCREEN_CONNECT		= 0,
	SCREEN_PAUSE		= 1,
	SCREEN_INTERMISSION	= 2,		// the end of a level of a network game
	SCREEN_PAUSETEXT	= 3,
	SCREEN_SCORES		= 4,
	SCREEN_LOADING		= 5,
	NUM_SCREENS
};

// The base class. The size is 8.
class Screen
{
	public:

						Screen();						// 0x200abc60
		virtual			~Screen();						// slot 0: 0x200abc90
		virtual void	SetDisplay();					// slot 1: 0x200abca0. No function calls it
		virtual void	Init();							// slot 2: 0x200abcb0
		virtual void	Draw(HSURFACE hDest);			// slot 3: 0x200abcd0
		virtual void	Term();							// slot 4: 0x200abce0
		virtual void	Close();						// slot 5: 0x200abcf0
		virtual bool	OnKey(int *pKey);				// slot 6: 0x200abd00. false: the screen must close

		DisplayMgr		*m_pDisplay;			// +0x04
};

#define NUM_SCORE_ICONS		8

// The sizes are 0x10, and there are 8 of them. The names are not sure.
struct ScoreColumn
{
						ScoreColumn()			{m_nState = 0; m_Unknown00 = 0; m_nTime = 0; m_nIcon = 0;}
		void			Init(int nIcon)			{m_nIcon = nIcon; m_Unknown00 = 0; m_nTime = 0;}

		int				m_Unknown00;
		int				m_nIcon;				// +0x04
		int				m_nTime;				// +0x08
		int				m_nState;				// +0x0c
};

// The size is 0xa4.
struct ScoreColumns
{
						ScoreColumns()			{m_Unknowna0 = 0;}

		ScoreColumn		m_Columns[NUM_SCORE_ICONS];	// +0x00
		DBYTE			m_Unknown80[0x20];
		int				m_Unknowna0;
};

// The scores at the end of a level. The size is 0xdc.
class IntermissionScreen : public Screen
{
	public:

						IntermissionScreen();			// 0x200abd10
		virtual			~IntermissionScreen();			// 0x200abd70
		virtual void	SetDisplay();					// 0x200abdc0
		virtual void	Init();							// 0x200abdd0
		virtual void	Draw(HSURFACE hDest);			// 0x200ac090
		virtual void	Term();							// 0x200ac170
		virtual void	Close();						// 0x200ac1e0

		void			DrawPlayer(HSURFACE hDest, DDWORD x, DDWORD y, int nIcon, int nPlace, char *pName, int nScore, int nPing);	// 0x200ac210
		void			DrawPlayers(HSURFACE hDest, DDWORD x, DDWORD y);		// 0x200ac3d0
		void			DrawTeamPlayers(HSURFACE hDest, DDWORD x, DDWORD y);	// 0x200ac480

		BitmapFont		*m_pFont;				// +0x08
		HSURFACE		m_hBackground;			// +0x0c
		HSURFACE		m_hIcons[NUM_SCORE_ICONS];	// +0x10
		HDECOLOR		m_hTransparent;			// +0x30
		bool			m_bHud;					// +0x34: the HUD was on
		ScoreColumns	m_Columns;				// +0x38
};

// The size is 0x10.
class ConnectScreen : public Screen
{
	public:

						ConnectScreen();				// 0x200ac520
		virtual			~ConnectScreen();				// 0x200ac560
		virtual void	SetDisplay();					// 0x200ac5b0
		virtual void	Init();							// 0x200ac5c0
		virtual void	Draw(HSURFACE hDest);			// 0x200ac660
		virtual void	Term();							// 0x200ac6e0
		virtual void	Close();						// 0x200ac730

		BitmapFont		*m_pFont;				// +0x08
		HSURFACE		m_hBackground;			// +0x0c
};

// The size is 0x0c.
class PauseScreen : public Screen
{
	public:

						PauseScreen();					// 0x200ac740
		virtual			~PauseScreen();					// 0x200ac780
		virtual void	SetDisplay();					// 0x200ac7d0
		virtual void	Init();							// 0x200ac7e0
		virtual void	Draw(HSURFACE hDest);			// 0x200ac820
		virtual void	Term();							// 0x200ac930
		virtual void	Close();						// 0x200ac960
		virtual bool	OnKey(int *pKey);				// 0x200ac970

		HSURFACE		m_hPicture;				// +0x08
};

// The scores during a network game. The size is 0xd8.
class ScoreScreen : public Screen
{
	public:

						ScoreScreen();					// 0x200ac9a0
		virtual			~ScoreScreen();					// 0x200aca00
		virtual void	SetDisplay();					// 0x200aca50
		virtual void	Init();							// 0x200aca60
		virtual void	Draw(HSURFACE hDest);			// 0x200acce0
		virtual void	Term();							// 0x200ace00
		virtual void	Close();						// 0x200ace70

		void			DrawPlayer(HSURFACE hDest, DDWORD x, DDWORD y, int nIcon, int nPlace, char *pName, int nScore, int nPing);	// 0x200ace80
		void			DrawPlayers(HSURFACE hDest, DDWORD x, DDWORD y);		// 0x200ad040
		void			DrawTeamPlayers(HSURFACE hDest, DDWORD x, DDWORD y);	// 0x200ad0f0

		BitmapFont		*m_pFont;				// +0x08
		HSURFACE		m_hBar;					// +0x0c
		HSURFACE		m_hIcons[NUM_SCORE_ICONS];	// +0x10
		HDECOLOR		m_hTransparent;			// +0x30
		ScoreColumns	m_Columns;				// +0x34
};

// The size is 0x0c.
class PauseTextScreen : public Screen
{
	public:

						PauseTextScreen();				// 0x200ad420
		virtual			~PauseTextScreen();				// 0x200ad460
		virtual void	SetDisplay();					// 0x200ad4b0
		virtual void	Init();							// 0x200ad4c0
		virtual void	Draw(HSURFACE hDest);			// 0x200ad550
		virtual void	Term();							// 0x200ad5e0
		virtual void	Close();						// 0x200ad610
		virtual bool	OnKey(int *pKey);				// 0x200ad620

		BitmapFont		*m_pFont;				// +0x08
};

// The picture of the next level. The size is 0x14.
class LoadingScreen : public Screen
{
	public:

						LoadingScreen();				// 0x200ad650
		virtual			~LoadingScreen();				// 0x200ad690
		virtual void	SetDisplay();					// 0x200ad6e0
		virtual void	Init();							// 0x200ad850
		virtual void	Draw(HSURFACE hDest);			// 0x200ad920
		virtual void	Term();							// 0x200ad9b0
		virtual void	Close();						// 0x200ada00

		BitmapFont		*m_pFont;				// +0x08
		HSURFACE		m_hPicture;				// +0x0c
		int				m_nFrames;				// +0x10
};

// The size is 8.
class ScreenMgr
{
	public:

						ScreenMgr();					// 0x200ad190
						~ScreenMgr();					// 0x200ad1a0
		void			Open(int nType);				// 0x200ad1b0: SCREEN_
		void			Draw(HSURFACE hDest);			// 0x200ad380
		void			Delete();						// 0x200ad3a0
		void			Close();						// 0x200ad3c0
		void			OnKey(int *pKey);				// 0x200ad3e0
		bool			IsOpen(int nType)	{return m_nType == nType;}

		Screen			*m_pScreen;				// +0x00
		int				m_nType;				// +0x04: SCREEN_
};

inline void DrawFullScreen(DisplayMgr *pDisplay, HSURFACE hDest, HSURFACE hPicture)
{
	DRect rect;

	rect.top = 0;
	rect.left = 0;
	rect.right = pDisplay->m_nWidth;
	rect.bottom = pDisplay->m_nHeight;
	g_pClientDE->ScaleSurfaceToSurface(hDest, hPicture, &rect, 0);
}

#endif  // __SCREENMGR_H__
