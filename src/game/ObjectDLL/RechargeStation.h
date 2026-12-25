// RechargeStation.h -- CRechargeStation, a station that gives health to Stargrave.
//
// object.lto 0x10001150 to 0x10001aa0. The names are ours, but for the names of the properties.

#ifndef __RECHARGESTATION_H__
#define __RECHARGESTATION_H__

#include "BaseStargrave.h"
#include "SafeRef.h"

enum RechargeState
{
	RECHARGE_IDLE,
	RECHARGE_ON,
	RECHARGE_DEAD
};

// The size is 0x188.
class CRechargeStation : public CBaseStargrave
{
	public:

						CRechargeStation();							// 0x10001470

		DECLARE_GAMECLASS(CRechargeStation)

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10001550
		virtual void	InitialUpdate(int nType);					// 0x10001640
		virtual void	Update();									// 0x10001710
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)	{}
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)	{}
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x10001820
		virtual bool	Unknown22();								// 0x10001a60
		virtual bool	Unknown24();								// 0x10001990

		void			Start();						// 0x10001750
		void			Stop();							// 0x100017b0
		void			Destroy();						// 0x10001960
		void			FindStargrave();				// 0x100019a0

		int				m_nState;						// +0x54
		DVector			m_vEmitter1;					// +0x58
		DVector			m_vEmitter2;					// +0x64
		float			m_fMaxHealth;					// +0x70
		float			m_fHealth;						// +0x74
		bool			m_bFindStargrave;				// +0x78
		SafeRef			m_hStargrave;					// +0x7c
		int				m_nBeam1;						// +0x80
		int				m_nBeam2;						// +0x84
		bool			m_bOn;							// +0x88
		char			m_DeathScriptObj[127];			// +0x89
		char			m_HalfDeadScriptObj[127];		// +0x108
};

#endif  // __RECHARGESTATION_H__
