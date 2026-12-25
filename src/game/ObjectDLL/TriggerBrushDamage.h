// TriggerBrushDamage.h -- CTriggerBrushDamage, a volume that hurts the player.
//
// object.lto 0x1002eb70 to 0x1002f530. The names of the functions and of the members are ours.

#ifndef __TRIGGERBRUSHDAMAGE_H__
#define __TRIGGERBRUSHDAMAGE_H__

#include "TriggerBrush.h"
#include "StrCopy.h"
#include "NamedList.h"


// The size is 0x84.
class CTriggerBrushDamage : public CTriggerBrush
{
	public:

						CTriggerBrushDamage();            // 0x1002ee90
		virtual			~CTriggerBrushDamage();     // 0x1002eef0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002ef70
		virtual void	InitialUpdate(int nType);	// 0x1002f020
		virtual void	Update();	// 0x1002f060
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1002f3b0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002f310
		virtual void	Enter(HOBJECT &hObject);	// 0x1002f110
		virtual void	Leave(HOBJECT &hObject);	// 0x1002f180

		void			Damage(float fDamage);		// 0x1002f1c0
		void			Enable();					// 0x1002f290
		void			Disable();					// 0x1002f2e0
		char*			GetName();

		static CTriggerBrushDamage*	Find(char *pName);		// 0x1002edb0

		FixedString<32>	m_Name;				// +0x54
		DBYTE			m_bOverTime;				// +0x74
		float			m_fDamage;					// +0x78: in one second, or one time
		float			m_fLastTime;				// +0x7c
		bool			m_bKillInvulnerable;		// +0x80
		bool			m_bDone;					// +0x81
		bool			m_bInside;					// +0x82
		bool			m_bEnabled;					// +0x83
};

#endif  // __TRIGGERBRUSHDAMAGE_H__
