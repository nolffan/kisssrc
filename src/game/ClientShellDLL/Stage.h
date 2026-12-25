// Stage.h -- the stages of the realms and their levels, for the screen between two levels.
//
// cshell.dll 0x2003a0f0 to 0x2003a7b0. The names are ours.

#ifndef __STAGE_H__
#define __STAGE_H__

#include "DisplayMgr.h"
#include "LevelStats.h"
#include "SaveFile.h"

class IntermissionMenu;
class MenuMgr;

#define NUM_REALMS		5
#define NUM_STAGES		4			// the largest number of stages in a realm

// The last realm. The player can open it only after the other realms.
#define REALM_NIGHTMARE	4

// The size is 0x274.
class StageLevel
{
	public:

						StageLevel()
		{
			m_bPlayed = false;
			m_bNeeded = true;
			m_bStart = false;
			m_World[0] = 0;
			m_pNext = 0;
		}

		char			m_World[MAX_WORLDNAME];	// +0x000
		bool			m_bPlayed;				// +0x07f
		bool			m_bStart;				// +0x080: the first level of the stage
		bool			m_bNeeded;				// +0x081: the stage is not complete without it
		bool			m_bCounts;				// +0x082: the statistics have it
		LevelStats		m_Stats;				// +0x084
		StageLevel		*m_pNext;				// +0x270
};

class StageLevelList
{
	public:

						StageLevelList()	{m_pFirst = 0; m_nItems = 0;}
						~StageLevelList()	{Clear();}

		void			Clear()							// 0x2003a510
		{
			StageLevel *pLevel = m_pFirst;
			while(pLevel)
			{
				StageLevel *pNext = pLevel->m_pNext;
				delete pLevel;
				pLevel = pNext;
			}
			m_nItems = 0;
			m_pFirst = 0;
		}

		StageLevel*		Add()							// 0x2003a5b0
		{
			StageLevel *pLevel = new StageLevel;
			pLevel->m_pNext = m_pFirst;
			m_pFirst = pLevel;
			m_nItems++;
			return pLevel;
		}

		StageLevel*		Find(char *pWorld)
		{
			for(StageLevel *pLevel = m_pFirst; pLevel; pLevel = pLevel->m_pNext)
			{
				if(stricmp(pLevel->m_World, pWorld) == 0)
					return pLevel;
			}
			return 0;
		}

		StageLevel*		GetStart()
		{
			for(StageLevel *pLevel = m_pFirst; pLevel; pLevel = pLevel->m_pNext)
			{
				if(pLevel->m_bStart == true)
					return pLevel;
			}
			return 0;
		}

		StageLevel		*m_pFirst;				// +0x00
		int				m_nItems;				// +0x04
};

// The size is 0x214.
class Stage
{
	public:

						Stage()
		{
			m_nRealm = 0;
			m_nStage = 0;
			m_bDone = false;
			m_pMenu = 0;
			m_pMenuMgr = 0;
			m_pDisplay = 0;
			m_pNext = 0;
		}

		void			Init(IntermissionMenu *pMenu, MenuMgr *pMenuMgr, DisplayMgr *pDisplay);	// 0x2003a0f0
		void			Draw(HSURFACE hDest, char *pTitle);	// 0x2003a120: the statistics; no function calls it

						~Stage()			{m_Levels.Clear();}	// 0x2003a740

		// Each buffer needs the new picture.
		void			Redraw()
		{
			if(m_pDisplay)
				m_nRedraws = m_pDisplay->m_nBuffers;
		}

		// All the levels that the stage needs are complete.
		void			UpdateDone()
		{
			bool bDone = true;
			for(StageLevel *pLevel = m_Levels.m_pFirst; pLevel; pLevel = pLevel->m_pNext)
			{
				if(pLevel->m_bNeeded == true && !pLevel->m_bPlayed)
					bDone = false;
			}
			m_bDone = bDone;
		}

		StageLevelList	m_Levels;				// +0x000
		LevelStats		m_Stats;				// +0x008: of all its levels
		int				m_nRealm;				// +0x1f4
		int				m_nStage;				// +0x1f8
		bool			m_bDone;				// +0x1fc
		int				m_nRedraws;				// +0x200
		IntermissionMenu	*m_pMenu;			// +0x204
		MenuMgr			*m_pMenuMgr;			// +0x208
		DisplayMgr		*m_pDisplay;			// +0x20c
		Stage			*m_pNext;				// +0x210
};

class StageList
{
	public:

						StageList()			{m_pFirst = 0; m_nItems = 0;}	// 0x2003a550
						~StageList()		{Clear();}	// 0x2003a560

		void			Clear()							// 0x2003a6f0
		{
			Stage *pStage = m_pFirst;
			while(pStage)
			{
				Stage *pNext = pStage->m_pNext;
				delete pStage;
				pStage = pNext;
			}
			m_nItems = 0;
			m_pFirst = 0;
		}

		Stage*			Add()							// 0x2003a640
		{
			Stage *pStage = new Stage;
			pStage->m_pNext = m_pFirst;
			m_pFirst = pStage;
			m_nItems++;
			return pStage;
		}

		Stage*			Find(int nStage)
		{
			for(Stage *pStage = m_pFirst; pStage; pStage = pStage->m_pNext)
			{
				if(pStage->m_nStage == nStage)
					return pStage;
			}
			return 0;
		}

		bool			IsDone()
		{
			for(Stage *pStage = m_pFirst; pStage; pStage = pStage->m_pNext)
			{
				if(!pStage->m_bDone)
					return false;
			}
			return true;
		}

		bool			HasDoneStage()
		{
			for(Stage *pStage = m_pFirst; pStage; pStage = pStage->m_pNext)
			{
				if(pStage->m_bDone == true)
					return true;
			}
			return false;
		}

		Stage			*m_pFirst;				// +0x00
		int				m_nItems;				// +0x04
};

// The size is 0x21c.
class RealmTable
{
	public:

						RealmTable()
		{
			m_bAllDone = false;
			m_nLastRealm = 0;
			LevelStats *pTotal = &m_Total;
			pTotal->Init();
		}

						~RealmTable()					// 0x20036da0
		{
			Clear();
		}

		void			Clear()
		{
			for(int i=0; i < NUM_REALMS; i++)
				m_Realms[i].Clear();
		}

		Stage*			FindLevel(char *pWorld)
		{
			if(!pWorld)
				return 0;
			for(int i=0; i < NUM_REALMS; i++)
			{
				for(Stage *pStage = m_Realms[i].m_pFirst; pStage; pStage = pStage->m_pNext)
				{
					if(pStage->m_Levels.Find(pWorld))
						return pStage;
				}
			}
			return 0;
		}

		Stage*			FindLevel(CSaveWorldItem *pWorld)
		{
			for(int i=0; i < NUM_REALMS; i++)
			{
				for(Stage *pStage = m_Realms[i].m_pFirst; pStage; pStage = pStage->m_pNext)
				{
					if(pStage->m_Levels.Find(pWorld->m_World))
						return pStage;
				}
			}
			return 0;
		}

		int				GetRealm(Stage *pFind)
		{
			for(int i=0; i < NUM_REALMS; i++)
			{
				for(Stage *pStage = m_Realms[i].m_pFirst; pStage; pStage = pStage->m_pNext)
				{
					if(pStage == pFind)
						return i;
				}
			}
			return NUM_REALMS;
		}

		// The first realm that is not complete.
		int				GetOpenRealm()
		{
			for(int i=0; i < NUM_REALMS; i++)
			{
				if(!m_Realms[i].IsDone())
					return i;
			}
			return REALM_NIGHTMARE;
		}

		StageList		m_Realms[NUM_REALMS];	// +0x00
		int				m_nLastRealm;			// +0x28: from the file worldorder
		bool			m_bAllDone;				// +0x2c: all the realms before the nightmare
		LevelStats		m_Total;				// +0x30
};

#endif  // __STAGE_H__
