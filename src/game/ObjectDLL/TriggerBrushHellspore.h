// TriggerBrushHellspore.h -- CTriggerBrushHellspore, a volume that starts and stops hellspores.
//
// object.lto 0x10030380 to 0x10030a70. The names of the functions and of the members are ours.

#ifndef __TRIGGERBRUSHHELLSPORE_H__
#define __TRIGGERBRUSHHELLSPORE_H__

#include "TriggerBrush.h"
#include "StrCopy.h"

#define NUM_TRIGGER_HELLSPORES	8

// The size is 0xe8.
class CTriggerBrushHellspore : public CTriggerBrush
{
	public:

						CTriggerBrushHellspore();         // 0x10030690
		virtual			~CTriggerBrushHellspore();  // 0x100306e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10030750
		virtual void	InitialUpdate(int nType);	// 0x10030850
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100309d0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10030970
		virtual void	Enter(HOBJECT &hObject);	// 0x10030890
		virtual void	Leave(HOBJECT &hObject);	// 0x10030900

		FixedString<16>	m_Name;				// +0x54
		FixedString<16>	m_Hellspores[NUM_TRIGGER_HELLSPORES];	// +0x64
		bool			m_bErrorShown;				// +0xe4
};

#endif  // __TRIGGERBRUSHHELLSPORE_H__
