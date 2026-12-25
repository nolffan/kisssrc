// Switch.h -- CSwitch, the base of the switches.
//
// object.lto 0x100444b0 to 0x100450f0. The names of the functions and of the members are ours.

#ifndef __SWITCH_H__
#define __SWITCH_H__

#include "BaseClass.h"
#include "ScriptCommands.h"
#include "StrCopy.h"

// The size is 0x1c8.
class CSwitch : public CBaseClass
{
	public:

						CSwitch(int nUnused=1);					// 0x10044670
		virtual			~CSwitch();								// 0x10044760

		static CSwitch*	Find(char *pName);						// 0x10044590

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10044830
		virtual void	InitialUpdate(int nType);							// 0x10044a70
		virtual void	Update();											// 0x10044b50
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10044f10
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10044e30
		virtual void	Unknown18(DDWORD p1);					// 0x10044cd0: a player uses it
		virtual void	Unknown19(DDWORD p1);					// 0x10044e10
		virtual void	Unknown20(DamageInfo *pDamage);			// 0x10044c80
		virtual DBYTE	Unknown25();							// 0x10044810: can a player use it?

		virtual void	Move(float fTime)	{}
		virtual void	StartOn()			{}
		virtual void	StartOff()			{}
		virtual void	EndOff()			{}

		void			SetUseFlag(bool bUse);					// 0x10044c00
		void			TurnOn();								// 0x10044d20
		void			TurnOff();								// 0x10044d90
		void			SetOff();								// 0x10044da0
		void			SetOn();								// 0x10044db0
		void			SetState(int nState);					// 0x10044dc0
		char*			GetName();								// 0x10042a70, as other classes

		FixedString<32>	m_Name;					// +0x54
		int				m_nState;				// +0x74: SWITCH_
		ScriptCommands	*m_pScript;				// +0x78
		DBYTE			m_bPlayerUse;			// +0x7c
		FixedString<32>	m_LockName;				// +0x7d: a variable of the level
		float			m_fLockLower;			// +0xa0
		float			m_fLockUpper;			// +0xa4
		DVector			m_vBoxCorner1;			// +0xa8
		DVector			m_vBoxCorner2;			// +0xb4
		CBaseClass		*m_pBox;				// +0xc0: a player can use this in place of the switch
		bool			m_bTriggerWhenDamaged;	// +0xc4
		FixedString<256>	m_SoundName;		// +0xc5
		bool			m_bBoxCreated;			// +0x1c5
		bool			m_bUseFlag;				// +0x1c6
};

enum SwitchState
{
	SWITCH_OFF,
	SWITCH_TURNING_ON,
	SWITCH_ON,
	SWITCH_TURNING_OFF
};

// Creates an object that sends its use and its damage to pOwner. NULL if the box has no volume.
CBaseClass*		CreateUseBox(DVector *pCorner1, DVector *pCorner2, HOBJECT hOwner, DDWORD dwFlags);	// 0x100d5fd0

#endif  // __SWITCH_H__
