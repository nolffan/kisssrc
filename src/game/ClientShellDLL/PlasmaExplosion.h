// PlasmaExplosion.h -- a PlasmaSphere, with burning sprites that fly away.
//
// cshell.dll 0x20076310 to 0x20077150. The names are ours.

#ifndef __PLASMAEXPLOSION_H__
#define __PLASMAEXPLOSION_H__

#include "FlyingSprite.h"
#include "PlasmaSphere.h"
#include "SfxMgr.h"

#define SFX_PLASMAEXPLOSION		0x36

// The size is 0x23e8.
class PlasmaExplosion : public ActiveItem
{
	public:

						PlasmaExplosion()									// 0x200767d0
		{
			m_fTime = 0.0f;
			m_Sphere.Reset();
			m_pTrails = new ActivePool<TrailSprite>(8);
			m_pSprites = new ActivePool<FlyingSprite>(8);
		}
						~PlasmaExplosion();								// 0x20076af0

		virtual void	Init();										// 0x200769d0
		virtual void	Term();										// 0x200769f0

		void			Setup(DVector *pPos);						// 0x20076d00
		void			Update(float fTime);						// 0x20076f90
		bool			IsDone();									// 0x20077120
		void			Clear()
		{
			if(m_pSprites)
				m_pSprites->FreeAll();
			if(m_pTrails)
				m_pTrails->FreeAll();
			m_Sphere.Clear();
		}

		ActivePool<TrailSprite>		*m_pTrails;		// +0x0010: nothing fills it
		ActivePool<FlyingSprite>	*m_pSprites;	// +0x0014
		PlasmaSphere	m_Sphere;					// +0x0018
		DRotation		m_Rot;						// +0x23b8
		DVector			m_vTurnSpeed;				// +0x23c8
		DVector			m_vPos;						// +0x23d4
		DDWORD			m_Unknown23e0;
		float			m_fTime;					// +0x23e4
};

class PlasmaExplosionCreator : public PoolCreatorBase<PlasmaExplosion>
{
	public:

						PlasmaExplosionCreator()	{m_pPool = new ActivePool<PlasmaExplosion>(16);}	// 0x20076380
						~PlasmaExplosionCreator()	{DeletePool();}			// 0x200764a0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200764d0
		virtual void	Update(float fTime);						// 0x200765f0
		// Clear: 0x20076770

		void			AddExplosion(DVector *pPos);				// 0x20076500
};

#endif  // __PLASMAEXPLOSION_H__
