// WindBladeShot.h -- the missile weapon, and what the client shows with its missile.
//
// cshell.dll 0x20097950 to 0x20098ae0. The names are ours.

#ifndef __WINDBLADESHOT_H__
#define __WINDBLADESHOT_H__

#include "ClientWeapon.h"
#include "EffectDecls.h"
#include "PtrList.h"
#include "Ribbon.h"
#include "ShotMgr.h"

#define NUM_HAND_MISSILES	5

// The size is 0x320.
class WindBladeClientWeapon : public ClientWeapon
{
	public:

						WindBladeClientWeapon(CClientShell *pShell);	// 0x20097950
		virtual			~WindBladeClientWeapon();						// 0x20097a10

		virtual void	Unknown9();										// slot 9: 0x20097a20
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x20097a30

		// Shows a missile in the hand for each shot that the ammunition is sufficient for.
		void			ShowMissiles(int nAmmo);						// 0x20097a80: -1 = the ammunition of the player

		int				m_nMissileAmmo;		// +0x31c: of the last call of ShowMissiles
};

// A sprite that goes around the missile, from its front to its rear. The size is 0x34.
class WindPuff
{
	public:

						WindPuff(ObjectRef hMissile, float fAngle);		// 0x20098620
						~WindPuff();									// 0x20098800

		bool			Update(float fTime);							// 0x20098840: false at the end

		ObjectRef		m_hObject;			// +0x00
		ObjectRef		m_hMissile;			// +0x04
		float			m_fAngle;			// +0x08: 0 to 180 degrees
		float			m_fTurn;			// +0x0c: degrees around the direction of the missile
		bool			m_Unknown10;
		DVector			m_Unknown14;
		Rotation		m_Unknown20;
		float			m_Unknown30;
};

// The size is 0xd5c.
class WindBladeShot : public Shot, public RibbonSource
{
	public:

						WindBladeShot();								// 0x20097b40
		virtual			~WindBladeShot();								// 0x20097c00

		virtual void	Init(va_list args);								// slot 3: 0x20097d40
		virtual bool	Start(bool bServer);							// slot 4: 0x20097d50
		virtual void	UpdateShot(float fTime);						// slot 5: 0x20097e40
		virtual bool	CanRemove();									// slot 9: 0x20097e00

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0 of RibbonSource: 0x20098420

		void			Clear();										// 0x20097cd0
		void			UpdatePuffs(float fTime);						// 0x20097e90
		void			AddPuff(float fAngle);							// 0x20097f30
		void			UpdateSprite(float fTime);						// 0x20097ff0
		void			UpdateRibbon(float fTime);						// 0x20098200

		Timer			m_PuffTimer;		// +0x2c
		OwnerPtrList<WindPuff>	m_Puffs;	// +0x40, ~: 0x20098a80
		NodeSprite		*m_pSprite;			// +0x4c
		DVector			m_vPos;				// +0x50: of the missile
		DVector			m_vMove;			// +0x5c: the move of the missile in the last update
		bool			m_bHit;				// +0x68: the missile is gone
		bool			m_bEnding;			// +0x69: only the ribbon stays
		TimedRibbon		m_Ribbon;			// +0x6c
		float			m_fTurn;			// +0xd58: degrees
};

#endif  // __WINDBLADESHOT_H__
