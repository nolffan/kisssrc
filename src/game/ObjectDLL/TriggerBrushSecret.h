// TriggerBrushSecret.h -- CTriggerBrush_Secret, the volume of a secret area.
//
// object.lto 0x10030a70 to 0x10030d70. The names of the functions and of the members are ours.

#ifndef __TRIGGERBRUSHSECRET_H__
#define __TRIGGERBRUSHSECRET_H__

#include "TriggerBrush.h"


// The size is 0x58.
class CTriggerBrush_Secret : public CTriggerBrush
{
	public:

						CTriggerBrush_Secret();           // 0x10030b60
		virtual			~CTriggerBrush_Secret();    // 0x10030ba0

		virtual DDWORD	ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead);	// 0x10030cc0
		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10030bb0
		virtual void	InitialUpdate(int nType);	// 0x10030be0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10030d40
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10030d10
		virtual void	Enter(HOBJECT &hObject);	// 0x10030c20

		bool			m_bFound;					// +0x54
};

#endif  // __TRIGGERBRUSHSECRET_H__
