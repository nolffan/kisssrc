// LevelStats.h -- what the player did in a level.
//
// object.lto 0x100d1770 to 0x100d28c0. The names of the members come from the
// error messages of the retail binary. The other names are ours.

#ifndef __LEVELSTATS_H__
#define __LEVELSTATS_H__

typedef void	*HANDLE;
#include "GameEngine.h"

#define MAX_WORLDNAME		0x7f

// What changed since the last message: LevelStats::m_nChanged.
enum
{
	STATS_MAXKILLS		= 0x01,
	STATS_PLAYERKILLS	= 0x02,
	STATS_MAXSECRETS	= 0x04,
	STATS_FOUNDSECRETS	= 0x08,
	STATS_MAXITEMS		= 0x10,
	STATS_FOUNDITEMS	= 0x20,
	STATS_ACCURACY		= 0x40,
	STATS_ALL			= 0x7f
};

// The size is 0x1ec.
class LevelStats
{
	public:

						LevelStats()		{LevelStats::Init();}

		virtual void	Init();								// 0x100d17a0, 0x200b04a0
		virtual void	ClearStats();						// 0x100d1810, 0x200b0510
		virtual void	Copy(LevelStats *pOther);			// 0x100d1870, 0x200b0570
		virtual int		GetSize();							// 0x100d2330, 0x200b12a0
#ifndef CLIENTSHELL
		virtual void	Write(HMESSAGEWRITE hWrite);		// 0x100d2340
		virtual void	Read(HMESSAGEREAD hRead);			// 0x100d24e0
#else
		void			ReadChanges(HMESSAGEREAD hRead);	// 0x200b12b0: only cshell.dll has it
#endif

		void			WriteStart(HMESSAGEWRITE hWrite);		// 0x200b0730: only cshell.dll has it
		void			ReadStart(HMESSAGEREAD hRead, bool bUnused);	// 0x100d1a30, 0x200b0770
		void			WriteAll(HMESSAGEWRITE hWrite);		// 0x100d1a80, 0x200b07c0
		bool			ReadFile(HANDLE hFile);				// 0x100d1c00, 0x200b0b70
		bool			WriteFile(HANDLE hFile);			// 0x100d1fb0, 0x200b0f20
		void			SendChanges();						// 0x100d26b0
		void			ReadAll(HMESSAGEREAD hRead);		// 0x200b0940: only cshell.dll has it

		int				GetRealm()				{return m_nRealm;}
		int				GetCharacter()			{return m_nCharacter;}
		void			SetCharacter(int n)		{m_nCharacter = n;}
		float			GetDistance()			{return m_fDistance;}
		float			GetStartTime()			{return m_fStartTime;}
		void			SetStartTime(float f)	{m_fStartTime = f;}
		void			SetEndTime(float f)		{m_fEndTime = f;}
		float			GetEndTime()			{return m_fEndTime;}

		int				m_nCharacter;			// +0x04
		int				m_nRealm;				// +0x08
		char			m_LastWorld[MAX_WORLDNAME];		// +0x0c
		char			m_NextWorld[MAX_WORLDNAME];		// +0x8b
		char			m_StartPoint[MAX_WORLDNAME];	// +0x10a
		DDWORD			m_nArmor;				// +0x18c
		int				m_nDifficulty;			// +0x190: 0 is the lowest, 4 is the highest
		DDWORD			m_nStartScore;			// +0x194
		DDWORD			m_nEndScore;			// +0x198
		DDWORD			m_nMaxKills;			// +0x19c
		DDWORD			m_nPlayerKills;			// +0x1a0
		DDWORD			m_nMaxSecrets;			// +0x1a4
		DDWORD			m_nFoundSecrets;		// +0x1a8
		DDWORD			m_nMaxItems;			// +0x1ac
		DDWORD			m_nFoundItems;			// +0x1b0
		int				m_nShotsFired;			// +0x1b4
		int				m_nShotsHit;			// +0x1b8
		DDWORD			m_nDeaths;				// +0x1bc
		float			m_fDistance;			// +0x1c0
		float			m_fStartTime;			// +0x1c4
		float			m_fEndTime;				// +0x1c8

		// The values of the last message to the clients.
		DBYTE			m_nChanged;				// +0x1cc: STATS_
		int				m_nSentAccuracy;		// +0x1d0: percent
		DDWORD			m_nSentMaxKills;		// +0x1d4
		DDWORD			m_nSentPlayerKills;		// +0x1d8
		DDWORD			m_nSentMaxItems;		// +0x1dc
		DDWORD			m_nSentFoundItems;		// +0x1e0
		DDWORD			m_nSentMaxSecrets;		// +0x1e4
		DDWORD			m_nSentFoundSecrets;	// +0x1e8
};

extern LevelStats	g_LevelStats;		// 0x1015b4e8, 0x201c4b20

#endif  // __LEVELSTATS_H__
