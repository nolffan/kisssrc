// Galaxion.h -- the vortex weapon of the Celestial.
//
// object.lto 0x10056970 to 0x10058cc0. The names are ours.

#ifndef __GALAXION_H__
#define __GALAXION_H__

#include "BaseClass.h"
#include "PlayerWeapon.h"
#include "SafeRef.h"
#include "Timer.h"

// The size is 0x154.
class GalaxionWeapon : public PlayerWeapon
{
	public:

						GalaxionWeapon(CPlayerObj *pPlayer);	// 0x10056d00

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005cc80

		DBYTE		m_Unknown78[0xc];		// +0x78
		float		m_Unknown84;		// +0x84
		DBYTE		m_Unknown88[0xc8];		// +0x88
		DDWORD		m_Unknown150;		// +0x150
};

#define MAX_GALAXION_TARGETS	100

// An object in the vortex. The size is 0x1c.
struct GalaxionTarget
{
	SafeRef		m_hObject;			// +0x00
	int			m_nType;			// +0x04: the index in the table of the classes
	DVector		m_vSwirl;			// +0x08: the last velocity around the axis
	DDWORD		m_Unknown14;		// +0x14: only the save code uses it
	float		m_fRadius;			// +0x18
};

// The vortex. It pulls the objects between its two ends. The size is 0xbd0.
class galaxionProjectile_t : public CBaseClass
{
	public:

						galaxionProjectile_t();				// 0x10056f10
						~galaxionProjectile_t();	// 0x10056fc0

		DECLARE_GAMECLASS(galaxionProjectile_t)

		virtual void	Update();											// 0x10057c80
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10058a90
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10058970

		void			FindTargets();										// 0x10057840
		void			RemoveTarget(CBaseClass *pObject, int nTarget);		// 0x10057c00

		DVector			m_vPos;				// +0x54: on the surface that the player hits
		DVector			m_vDir;				// +0x60: the normal of the surface
		float			m_fLength;			// +0x6c
		DVector			m_vStart;			// +0x70: the position of the weapon
		DVector			m_vAlong;			// +0x7c: at a right angle to m_vDir
		DVector			m_vAcross;			// +0x88: at a right angle to the two others
		Timer			m_DelayTimer;		// +0x94
		Timer			m_FindTimer;		// +0xa8
		Timer			m_VacuumTimer;		// +0xbc
		PlayerWeapon	*m_pWeapon;			// +0xd0
		ObjectRef		m_hOwner;			// +0xd4
		int				m_nTargets;			// +0xd8
		GalaxionTarget	m_Targets[MAX_GALAXION_TARGETS];	// +0xdc
		float			m_fLastTime;		// +0xbcc
};

#endif  // __GALAXION_H__
