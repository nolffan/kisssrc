// TwisterShot.h -- the lightning weapon of the Celestial, and its shot.
//
// cshell.dll 0x20094050 to 0x20094e60. The names are ours.

#ifndef __TWISTERSHOT_H__
#define __TWISTERSHOT_H__

#include "ClientWeapon.h"
#include "EffectDecls.h"
#include "ShotMgr.h"

// The size is 0x538.
class TwisterClientWeapon : public ClientWeapon
{
	public:

						TwisterClientWeapon(CClientShell *pShell);		// 0x20094050
		virtual			~TwisterClientWeapon();							// 0x20094180

		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x20094220
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20094250
		virtual bool	Attack();										// slot 6: 0x20094290
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x200942c0
		virtual void	HideLight();									// slot 8: 0x200941f0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x20094320
		virtual void	StopAttack(bool b);								// slot 14: 0x20094460

		void			CreateSpheres();								// 0x200944e0
		void			RemoveSpheres();								// 0x20094560
		void			StartSound();									// 0x20094580
		void			ClearSpheres();									// 0x200945b0
		void			UpdateSpheres(float fTime);						// 0x200945d0

		Timer			m_FlashTimer;		// +0x31c: until the next flash of the screen
		bool			m_bFiring;			// +0x330
		DDWORD			m_Unknown334;
		DVector			m_vRight;			// +0x338: the nodes of the model
		DVector			m_vLeft;			// +0x344
		Rotation		m_rRight;			// +0x350
		Rotation		m_rLeft;			// +0x360
		StripSphere		m_RightSphere;		// +0x370
		StripSphere		m_LeftSphere;		// +0x454
};

// Lightning from a hand of the player to one target. The size is 0x23c.
class TwisterShot : public Shot
{
	public:

						TwisterShot();									// 0x200948c0
		virtual			~TwisterShot();									// 0x200949a0

		virtual void	Init(va_list args);								// slot 3: 0x20094a10
		virtual bool	Start(bool bServer);							// slot 4: 0x20094a70
		virtual void	UpdateShot(float fTime);						// slot 5: 0x20094a80
		virtual void	OnObjectRemove(ObjectRef &object);				// slot 8: 0x20094e10

		void			GetOwnNodes(DVector *pLeft, DVector *pRight);	// 0x20094c30
		void			GetViewNodes(DVector *pLeft, DVector *pRight);	// 0x20094cf0: of another player

		char			m_nIndex;			// +0x28: the number of the player
		ObjectHandle	m_hTarget;			// +0x2c
		Lightning		m_Lightning;		// +0x30
		HSOUNDDE		m_hSound;			// +0x214
		Timer			m_MinTimer;			// +0x218: the shot stays for this time also if the target goes
		DVector			m_vLast;			// +0x22c: where the target was when it went
		bool			m_bTargetGone;		// +0x238
};

#endif  // __TWISTERSHOT_H__
