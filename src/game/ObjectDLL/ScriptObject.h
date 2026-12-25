// ScriptObject.h -- CScriptObject, an object that has a script.
//
// object.lto 0x10041910 to 0x10042250. The names of the functions and of the members are ours.

#ifndef __SCRIPTOBJECT_H__
#define __SCRIPTOBJECT_H__

#include "ScriptCommands.h"
#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x174.
class CScriptObject : public CBaseClass
{
	public:

						CScriptObject();						// 0x10041ad0
		virtual			~CScriptObject();						// 0x10041b90

		static CScriptObject*	Find(char *pName);				// 0x100419f0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10041c30
		virtual void	InitialUpdate(int nType);							// 0x10041e50
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100420c0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10042010

		void			Start();								// 0x10041f60
		void			Stop();									// 0x10041fd0
		void			Enable();								// 0x10041fe0
		void			Disable();								// 0x10041ff0
		void			Reset();								// 0x10042000: it can play again
		char*			GetName();								// 0x10042a70, as other classes

		FixedString<256>	m_Name;				// +0x54
		ScriptCommands	*m_pScript;				// +0x154
		bool			m_bPlayOnce;			// +0x158
		bool			m_bPlayed;				// +0x159
		bool			m_bDisabled;			// +0x15a
		FixedString<16>	m_LockName;				// +0x15b: a level variable
		float			m_fLockLower;			// +0x16c
		float			m_fLockUpper;			// +0x170
};

// Starts the script of the object with the name.
void	RunScriptObject(char *pName);		// 0x10041f20

#endif  // __SCRIPTOBJECT_H__
