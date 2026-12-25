// ScriptState.h -- the script that a monster runs. Not complete. (The names are ours.)
//
// object.lto 0x10097a60 to 0x1009a300.

#ifndef __SCRIPTSTATE_H__
#define __SCRIPTSTATE_H__

#include "SafeRef.h"

// The size is 0x1c8.
class ScriptState
{
	public:

						ScriptState();					// 0x10097a60

		virtual void	Unknown0();
		virtual int		Start(char *pName, class CBaseMonster *pMonster);
		virtual void	Stop();
		virtual void	Update();
		virtual void	Save(HMESSAGEWRITE hWrite);
		virtual void	Load(HMESSAGEREAD hRead, HOBJECT hObject);

		void			OnLoaded();						// 0x1009a250

		void			SetAttacker(HOBJECT hObject)
		{
			m_hAttacker.Set(hObject);
			m_bDamaged = true;
		}

		DBYTE			m_Unknown004[0x40];
		bool			m_bStopOnDamage;	// +0x44: a hit stops the script
		DBYTE			m_Unknown045[4];
		bool			m_Unknown49;		// +0x49
		bool			m_Unknown4a;		// +0x4a
		bool			m_Unknown4b;
		bool			m_Unknown4c;		// +0x4c
		DBYTE			m_Unknown04d[0x13];
		SafeRef			m_hAttacker;		// +0x60
		bool			m_bDamaged;			// +0x64
		SafeRef			m_Unknown68;		// +0x68
		DBYTE			m_Unknown06c[0x15c];
};

#endif  // __SCRIPTSTATE_H__
