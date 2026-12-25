// SpawnSphere.h -- the light and the lightning when a spawner makes a monster.
//
// cshell.dll 0x200672c0 to 0x20067d50. The names are ours.

#ifndef __SPAWNSPHERE_H__
#define __SPAWNSPHERE_H__

#include "PlasmaSphere.h"
#include "SfxMgr.h"

#define SFX_BASESPAWNER		0x39	// with a light
#define SFX_SPAWNER			0x3a

// The size is 0x23e0.
class SpawnSphere : public ActiveItem
{
	public:

						SpawnSphere()								// 0x200676a0
		{
			m_fTime = 0.0f;
			m_Sphere.Reset();
			m_hLight = 0;
		}
						~SpawnSphere();								// 0x20067780

		virtual void	Init()										// 0x20067710
		{
			m_fTime = 0.0f;
			m_Sphere.Reset();
			m_hLight = 0;
		}
		virtual void	Term();										// 0x20067740

		void			Setup(DVector *pPos, DBYTE nId);			// 0x20067800
		void			Update(float fTime);						// 0x20067a80
		bool			IsDone();									// 0x20067bd0

		PlasmaSphere	m_Sphere;					// +0x0010
		DRotation		m_Rot;						// +0x23b0
		DVector			m_vTurnSpeed;				// +0x23c0
		DVector			m_vPos;						// +0x23cc
		HLOCALOBJ		m_hLight;					// +0x23d8
		float			m_fTime;					// +0x23dc
};

class SpawnSphereCreator : public PoolCreatorBase<SpawnSphere>
{
	public:

						SpawnSphereCreator()	{m_pPool = new ActivePool<SpawnSphere>(16);}	// 0x20067360
						~SpawnSphereCreator()	{DeletePool();}		// 0x20067480

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200674b0
		virtual void	Update(float fTime);						// 0x20067550
		// Clear: 0x20067640

		void			AddSphere(DVector *pPos, DBYTE nId);		// 0x200674f0
};

#endif  // __SPAWNSPHERE_H__
