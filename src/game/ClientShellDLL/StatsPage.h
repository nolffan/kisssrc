// StatsPage.h -- the page with the statistics of the last stage, before the next level.
//
// cshell.dll 0x2002fc60 to 0x20030580. The names are ours.

#ifndef __STATSPAGE_H__
#define __STATSPAGE_H__

#include "ClientGlobals.h"
#include "LevelStats.h"
#include "MenuFont.h"

class IntermissionMenu;
class MenuControl;
class Stage;

#define NUM_STATSPAGE_ITEMS		1

enum StatsPageState
{
	STATSPAGE_START		= 0,
	STATSPAGE_END		= 9			// the player pressed a key
};

// The size is 0x564.
class StatsPage
{
	public:

						StatsPage();					// 0x2002fc60
						~StatsPage();					// 0x2002fc90

		void			Load(IntermissionMenu *pMenu);	// 0x2002fce0
		void			Term();							// 0x2002fe40
		void			Update();						// 0x2002fe90
		bool			IsMouseOverItem();				// 0x2002ff30
		void			Draw(HSURFACE hDest);			// 0x2002ff80
		bool			OnKey(int nKey, bool bFirst);	// 0x200301a0: true if the page is closed
		void			DrawStats(HSURFACE hDest, DDWORD x, DDWORD y, LevelStats *pStats);	// 0x20030260
		void			Close();						// 0x20030570

		void			GoToEnd()
		{
			if(m_nState != STATSPAGE_END)
			{
				m_nState = STATSPAGE_END;
				m_fTime = 0.0f;
			}
		}

		bool			m_bOpen;				// +0x00
		IntermissionMenu	*m_pMenu;			// +0x04
		int				m_nState;				// +0x08: STATSPAGE_
		int				m_Unknown0c;
		float			m_fTime;				// +0x10: in the state STATSPAGE_END
		int				m_Unknown14;
		HSURFACE		m_hPicture;				// +0x18: of the last level
		MenuControl		*m_pItems[NUM_STATSPAGE_ITEMS];	// +0x1c
		int				m_nButton;				// +0x20
		MenuFont		m_Font;					// +0x24
		Stage			*m_pStage;				// +0x560
};

#endif  // __STATSPAGE_H__
