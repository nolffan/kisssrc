// TriggerCommand.h -- CTriggerCommand, a volume that runs commands.
//
// object.lto 0x1002e6a0 to 0x1002eb70. The names of the functions and of the members are ours.

#ifndef __TRIGGERCOMMAND_H__
#define __TRIGGERCOMMAND_H__

#include "TriggerBrush.h"
#include "ScriptCommands.h"


// The size is 0x5c.
class CTriggerCommand : public CTriggerBrush
{
	public:

						CTriggerCommand();                // 0x1002e800
		virtual			~CTriggerCommand();         // 0x1002e8a0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002e910
		virtual void	InitialUpdate(int nType);	// 0x1002ea10
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1002eb20
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002ead0
		virtual void	Enter(HOBJECT &hObject);	// 0x1002eaa0

		ScriptCommands	*m_pCommands;				// +0x54
		DBYTE			m_bOnce;					// +0x58
		bool			m_bTriggered;				// +0x59
};

#endif  // __TRIGGERCOMMAND_H__
