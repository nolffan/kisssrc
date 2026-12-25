// SphereBlast.h -- a PlasmaSphere that becomes larger and goes away.
//
// cshell.dll 0x20066a00 to 0x200672c0. The names are ours.

#ifndef __SPHEREBLAST_H__
#define __SPHEREBLAST_H__

#include "PlasmaSphere.h"
#include "SfxMgr.h"

#define SFX_SPHEREBLAST		0x3e

// The size is 0x23e0.
class SphereBlast : public ActiveItem
{
	public:

						SphereBlast()								// 0x20066de0
		{
			m_fTime = 0.0f;
			m_Sphere.Reset();
		}
						~SphereBlast()								// 0x20066e80
		{
			m_Sphere.Clear();
		}

		virtual void	Init()										// 0x20066e50
		{
			m_fTime = 0.0f;
			m_Sphere.Reset();
		}
		virtual void	Term()										// 0x20066e70
		{
			m_Sphere.Clear();
		}

		void			Setup(DVector *pPos, int nSprite, float fScale, DBYTE bFlash);	// 0x20066ee0
		void			Update(float fTime);						// 0x20067020
		bool			IsDone();									// 0x20067140

		PlasmaSphere	m_Sphere;					// +0x0010
		DRotation		m_Rot;						// +0x23b0
		DVector			m_vTurnSpeed;				// +0x23c0
		DVector			m_vPos;						// +0x23cc
		DDWORD			m_Unknown23d8;
		float			m_fTime;					// +0x23dc
};

class SphereBlastCreator : public PoolCreatorBase<SphereBlast>
{
	public:

						SphereBlastCreator()	{m_pPool = new ActivePool<SphereBlast>(16);}	// 0x20066a50
						~SphereBlastCreator()	{DeletePool();}		// 0x20066b70

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20066ba0
		virtual void	Update(float fTime);						// 0x20066c90
		// Clear: 0x20066d80

		void			AddBlast(DVector *pPos, int nSprite, float fScale, DBYTE bFlash);	// 0x20066c20
};

#endif  // __SPHEREBLAST_H__
