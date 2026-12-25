// IntermissionMenu.h -- the screen between two levels.
//
// cshell.dll 0x20036a90 to 0x2003a0f0. The names are ours. The screen had a map with the
// stages. Retail makes the buttons of the map, but it does not draw them.

#ifndef __INTERMISSIONMENU_H__
#define __INTERMISSIONMENU_H__

#include "ChangeCharacterMenu.h"
#include "Menu.h"
#include "Stage.h"

class MenuControl;
class MouseCamera;
class PlayerView;
class RenderList;
class SceneLights;
class StatsPage;

enum IntermissionItem
{
	INTERMISSION_STAGE,					// four buttons
	INTERMISSION_START = NUM_STAGES,
	INTERMISSION_LEFT,
	INTERMISSION_RIGHT,
	INTERMISSION_DIFFICULTY,
	NUM_INTERMISSION_ITEMS
};

// The size is 0xc38.
class IntermissionMenu : public Menu
{
	public:

						IntermissionMenu();				// 0x20036c90
		virtual			~IntermissionMenu();			// 0x20036e90

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20036fa0
		virtual void	Load();							// 0x20037250
		virtual void	Term();							// 0x20037ac0
		virtual void	Draw(HSURFACE hDest);			// 0x20037f90
		virtual void	Update();						// 0x20038140
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20038350
		virtual void	Start();						// 0x200385b0
		virtual bool	IsMouseOverItem();				// 0x20038260

		void			LoadPictures();					// 0x20036ff0
		void			FreePictures();					// 0x200371e0
		char*			GetStageName(Stage *pStage);	// 0x20037cf0: from g_pQuestNames
		void			DrawStageName(HSURFACE hDest, DDWORD x, DDWORD y, int nRealm, int nStage, bool bHighlight);	// 0x20037dc0
		void			ClearArea(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x200380a0
		int				GetItemAtMouse();				// 0x200382d0: or -1
		void			StartLoading();					// 0x20038410
		void			StartGame();					// 0x20038480
		bool			OnListKey(int nKey, bool bFirst);	// 0x200385d0
		void			ClearCurrent(int nStage);		// 0x20038620
		bool			CreateBody(int nCharacter);		// 0x20038650
		bool			CreateView(int nCharacter, DDWORD dwFlags);	// 0x20038860
		void			FreeView();						// 0x20038aa0
		void			DrawView(bool bHide);			// 0x20038b20: with bHide, the question mark
		void			ReadStages();					// 0x20038d40
		void			ReadWorldOrder();				// 0x20038f50
		void			ReadSaveFile();					// 0x200391c0
		void			PlaceStage(int nItem, int nRealm, int nStage, DDWORD x, DDWORD y);	// 0x20039870
		void			PlaceStages(int nRealm);		// 0x200399f0
		void			UpdateArmor();					// 0x20039a90
		void			UpdateArmor(Stage *pStage);		// 0x20039ab0
		void			NextRealm();					// 0x20039b30
		void			PrevRealm();					// 0x20039ba0
		void			SelectRealm(int nRealm);		// 0x20039c10
		void			CreateScene(int nCharacter, float fDist, DDWORD dwFlags, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x20039e70
		DDWORD			GetArmor(int nRealm, int nStage);	// 0x2003a070: at the start of the stage

		Stage*			GetLastStage()		{return m_Table.m_Realms[m_nLastRealm].Find(m_nLastStage);}

		void			FreeLights()
		{
			if(m_pLights)
			{
				delete m_pLights;
				m_pLights = 0;
			}
		}

		// Puts back the values from before Load.
		void			RestoreFog()
		{
			char sCommand[0x40];

			if(m_bFogOff == true)
			{
				_snprintf(sCommand, sizeof(sCommand)-1, "FogEnable %.2f", m_fFog);
				g_pCommonLT->RunConsoleString(sCommand);
				_snprintf(sCommand, sizeof(sCommand)-1, "FarZ %.2f", m_fFarZ);
				g_pCommonLT->RunConsoleString(sCommand);
				m_bFogOff = false;
			}
		}

		MenuControl		*m_pItems[NUM_INTERMISSION_ITEMS];	// +0x064
		int				m_nButton;				// +0x084
		PlayerView		*m_pView;				// +0x088
		SceneLights		*m_pLights;				// +0x08c
		RenderList		*m_pObjects;			// +0x090
		MouseCamera		*m_pCamera;				// +0x094
		RealmTable		m_Table;				// +0x098
		int				m_nRealm;				// +0x2b4: that the map shows
		int				m_nStage;				// +0x2b8
		Stage			*m_pStage;				// +0x2bc
		int				m_nNextRealm;			// +0x2c0: for the next game
		int				m_nNextStage;			// +0x2c4
		int				m_nOpenRealm;			// +0x2c8: the first one that is not complete
		int				m_nOpenStage;			// +0x2cc
		int				m_nLastRealm;			// +0x2d0: that the player played
		int				m_nLastStage;			// +0x2d4
		int				m_nRedraws;				// +0x2d8
		HLOCALOBJ		m_hQuestion;			// +0x2dc: the model of a question mark
		HSURFACE		m_hCharacters[NUM_REALMS];	// +0x2e0
		HSURFACE		m_hRealms[NUM_REALMS];	// +0x2f4
		HSURFACE		m_hRealmGlows[NUM_REALMS];	// +0x308
		int				m_Unknown31c;
		int				m_nStages;				// +0x320: the stages of the realm
		HSURFACE		m_hLoading;				// +0x324: the picture of the next level
		bool			m_bStartGame;			// +0x328: the next Draw starts the game
		StatsPage		*m_pStatsPage;			// +0x32c
		int				m_nCharacter;			// +0x330: for the next game
		ChangeCharacterMenu	m_CharacterMenu;	// +0x334
		float			m_fFog;					// +0xc2c: the value of FogEnable before the menu
		float			m_fFarZ;				// +0xc30
		bool			m_bFogOff;				// +0xc34
};

#endif  // __INTERMISSIONMENU_H__
