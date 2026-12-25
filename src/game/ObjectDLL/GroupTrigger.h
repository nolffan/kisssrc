// GroupTrigger.h -- CGroupTrigger, which runs commands when a group of objects is gone.
//
// object.lto 0x1002d7e0 to 0x1002df60. The names of the functions and of the members are ours.

#ifndef __GROUPTRIGGER_H__
#define __GROUPTRIGGER_H__

#include "BaseClass.h"
#include "ScriptCommands.h"

// The size is 0x64.
class CGroupTrigger : public CBaseClass
{
	public:

						CGroupTrigger(DBYTE nType=OT_NORMAL);	// 0x1002daf0
		virtual			~CGroupTrigger();						// 0x1002db90

		DECLARE_GAMECLASS(CGroupTrigger)						// 0x1002da70

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002dc00
		virtual void	InitialUpdate(int nType);				// 0x1002dd40
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1002ded0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002de70

		void			Trigger();								// 0x1002de50

		long			m_nTriggerCount;						// +0x54
		int				m_Unknown58;							// +0x58
		bool			m_bTriggered;							// +0x5c
		ScriptCommands	*m_pCommands;							// +0x60
};

#endif  // __GROUPTRIGGER_H__
