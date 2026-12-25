// ThornBladeWeapon.h -- the sword of the Starbearer.
//
// cshell.dll 0x200936f0 to 0x20093d20. The names are ours.

#ifndef __THORNBLADEWEAPON_H__
#define __THORNBLADEWEAPON_H__

#include "ClientWeapon.h"
#include "Ribbon.h"

#define NUM_THORNBLADE_RIBBONS	4

// The size is 0x2fe4.
class ThornBladeWeapon : public ClientWeapon, public RibbonSource
{
	public:

						ThornBladeWeapon(CClientShell *pShell);			// 0x200936f0
		virtual			~ThornBladeWeapon();							// 0x200937a0

		virtual bool	Create();										// slot 1: 0x20093840
		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x20093930
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20093970
		virtual bool	Attack();										// slot 6: 0x20093850
		virtual void	HideLight();									// slot 8: 0x20093820
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x200939c0
		virtual void	Show(bool bShow);								// slot 13: 0x20093a10
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x20093ab0
		virtual void	OnAnimEnd();									// slot 18: 0x20093990
		virtual void	SendAttack(int nIndex, DVector vPos, Rotation rRot, DDWORD dwFlags);	// slot 19: 0x20093a50

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0 of RibbonSource: 0x20093c90

		bool			CreateRibbons();								// 0x20093ae0
		void			RemoveRibbons();								// 0x20093bd0
		FadeRibbon*		GetEmitting();									// 0x20093bf0: the ribbon that grows
		FadeRibbon*		GetFree();										// 0x20093c40

		FadeRibbon		m_Ribbons[NUM_THORNBLADE_RIBBONS];	// +0x320
		bool			m_bPushRight;		// +0x2fe0: the key "pushright" of the animation
};

#endif  // __THORNBLADEWEAPON_H__
