// TriggerTeleportStealth.h -- CTriggerTeleportStealth, a volume that moves the player. The player does not see it.
//
// object.lto 0x10030d70 to 0x10031100. The names of the functions and of the members are ours.

#ifndef __TRIGGERTELEPORTSTEALTH_H__
#define __TRIGGERTELEPORTSTEALTH_H__

#include "TriggerBrush.h"


// The size is 0x64.
class CTriggerTeleportStealth : public CTriggerBrush
{
	public:

						CTriggerTeleportStealth();        // 0x10030f30
		virtual			~CTriggerTeleportStealth(); // 0x10030f70

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10030f80
		virtual void	InitialUpdate(int nType);	// 0x1002ff80: the same code as in CTriggerBrush_Generic
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100310b0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10031060
		virtual void	Enter(HOBJECT &hObject);	// 0x10031020

		DBYTE			m_bOnce;					// +0x54
		bool			m_bTriggered;				// +0x55
		DVector			m_vOffset;					// +0x58
};

#endif  // __TRIGGERTELEPORTSTEALTH_H__
