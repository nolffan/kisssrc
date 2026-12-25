// Window.h -- CWindow, a brush that can break into shards.
//
// object.lto 0x10047ad0 to 0x10048a80. The names of the functions and of the members are ours.

#ifndef __WINDOW_H__
#define __WINDOW_H__

#include "BaseClass.h"
#include "ScriptCommands.h"
#include "StrCopy.h"

// The size is 0x27c.
class CWindow : public CBaseClass
{
	public:

						CWindow();								// 0x10047cf0
		virtual			~CWindow();								// 0x10047de0

		DECLARE_GAMECLASS(CWindow)								// 0x10047b40

		static CWindow*	Find(char *pName);						// 0x10047c10

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10047ea0
		virtual void	InitialUpdate(int nType);							// 0x100481b0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10048870
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10048750
		virtual void	Unknown18(DDWORD p1);					// 0x100486d0: a player uses it
		virtual void	Unknown20(DamageInfo *pDamage);			// 0x10048350
		virtual bool	Unknown22();							// 0x10048700
		virtual bool	Unknown23();							// 0x10048720

		virtual void	Break();								// 0x100483b0
		virtual void	Restore();								// 0x10048580
		virtual void	Hide();									// 0x10048620
		virtual void	Show();									// 0x10048670

		char*			GetName();								// 0x10042a70, as other classes

		FixedString<256>	m_Name;				// +0x54
		bool			m_bHidden;				// +0x154
		float			m_fFloorHeight;			// +0x158
		float			m_fShardSize;			// +0x15c
		DVector			m_vShatterCenter;		// +0x160
		bool			m_bBreakWhenDamaged;	// +0x16c
		bool			m_bIgnorePlayerDamage;	// +0x16d
		bool			m_bOpaque;				// +0x16e
		ScriptCommands	*m_pBreakScript;		// +0x170
		ScriptCommands	*m_pUseScript;			// +0x174
		bool			m_bUseScriptOnce;		// +0x178
		FixedString<256>	m_BreakSound;		// +0x179
		bool			m_bBroken;				// +0x279
		bool			m_bUsed;				// +0x27a
};

#endif  // __WINDOW_H__
