// TriggerBrushGeneric.h -- CTriggerBrush_Generic, a volume that sends a trigger message to a group.
//
// object.lto 0x1002fae0 to 0x10030380. The names of the functions and of the members are ours.

#ifndef __TRIGGERBRUSHGENERIC_H__
#define __TRIGGERBRUSHGENERIC_H__

#include "TriggerBrush.h"
#include "ObjectGroup.h"


// The size is 0xec.
class CTriggerBrush_Generic : public CTriggerBrush
{
	public:

						CTriggerBrush_Generic();          // 0x1002fd90
		virtual			~CTriggerBrush_Generic();   // 0x1002fe00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002fe10
		virtual void	InitialUpdate(int nType);	// 0x1002ff80
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10030260
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10030190
		virtual void	Enter(HOBJECT &hObject);	// 0x1002ffb0
		virtual void	Leave(HOBJECT &hObject);	// 0x10030020

		char			m_EnterGroup[GROUPNAME_LEN];	// +0x54
		char			m_ExitGroup[GROUPNAME_LEN];		// +0x94
		DBYTE			m_bOnEnter;					// +0xd4
		DBYTE			m_bOnExit;					// +0xd5
		ObjectGroup		*m_pEnterGroup;				// +0xd8
		ObjectGroup		*m_pExitGroup;				// +0xdc
		DBYTE			m_bOnce;					// +0xe0
		float			m_fRetriggerTime;			// +0xe4: the game does not use it
		bool			m_bInvalid;					// +0xe8
		bool			m_bEntered;					// +0xe9
		bool			m_bExited;					// +0xea
};

#endif  // __TRIGGERBRUSHGENERIC_H__
