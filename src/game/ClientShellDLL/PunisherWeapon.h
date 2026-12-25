// PunisherWeapon.h -- the punisher of the Demon: a blade that the player swings.
//
// cshell.dll 0x2008adb0 to 0x2008b770. The names are ours.

#ifndef __PUNISHERWEAPON_H__
#define __PUNISHERWEAPON_H__

#include "ClientWeapon.h"
#include "Ribbon.h"

#define NUM_PUNISHER_RIBBONS	4

// The size is 0x2fec.
class PunisherWeapon : public ClientWeapon, public RibbonSource
{
	public:

						PunisherWeapon(CClientShell *pShell);			// 0x2008adb0
		virtual			~PunisherWeapon();								// 0x2008aee0

		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x2008b0e0
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x2008b120
		virtual bool	Attack();										// slot 6: 0x2008af80
		virtual void	HideLight();									// slot 8: 0x2008af60
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x2008b1c0
		virtual void	SetPos(DVector *pPos, Rotation *pRot);			// slot 12: 0x2008b280
		virtual void	Show(bool bShow);								// slot 13: 0x2008b320
		virtual void	OnAnimEnd();									// slot 18: 0x2008b150

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0 of RibbonSource: 0x2008b6e0

		bool			CreateSwing();									// 0x2008b360
		void			RemoveSwing();									// 0x2008b5e0
		FadeRibbon*		GetEmitting();									// 0x2008b650: the ribbon that grows
		FadeRibbon*		GetFree();										// 0x2008b690

		bool			m_bReturn;			// +0x320: the blade must go back
		int				m_nSwingAnim;		// +0x324
		ObjectHandle	m_Swing;			// +0x328: a model that shows nothing. Its nodes give the edge
		FadeRibbon		m_Ribbons[NUM_PUNISHER_RIBBONS];	// +0x32c
};

#endif  // __PUNISHERWEAPON_H__
