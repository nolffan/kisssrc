// PlasmaBall.h -- a PlasmaSphere that stays on an object. The object turns to the player.
//
// cshell.dll 0x2004f020 to 0x2004f930. The names are ours.

#ifndef __PLASMABALL_H__
#define __PLASMABALL_H__

#include "SfxMgr.h"
#include "PlasmaSphere.h"
#include "Rotation.h"

#define SFX_PLASMABALL		0x3d

// The size is 0x23dc.
class PlasmaBall : public ActiveItem
{
	public:

						PlasmaBall()		{m_hObject = 0;}		// 0x2004f570
						~PlasmaBall()		{Clear();}				// 0x2004f5c0

		virtual void	Init()				{m_hObject = 0;}		// 0x2004f5a0
		virtual void	Term()				{Clear();}				// 0x2004f5b0
		virtual void	Update(float fTime);						// 0x2004f6d0
		virtual bool	IsDone();									// 0x2004f870

		void			Setup(ObjectRef &object, char *pSprite, DVector *pSpeed);	// 0x2004f610
		void			Clear();									// 0x2004f880

		HLOCALOBJ		m_hObject;					// +0x0010
		PlasmaSphere	m_Sphere;					// +0x0014
		DRotation		m_Rot;						// +0x23b4
		DVector			m_vSpeed;					// +0x23c4: around the three axes
		DVector			m_vForward;					// +0x23d0
};

class PlasmaBallCreator : public SfxPoolCreator<PlasmaBall>
{
	public:

						PlasmaBallCreator()	{m_pPool = new ActivePool<PlasmaBall>(16);}	// 0x2004f070
						// ~PlasmaBallCreator: 0x2004f890

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004f200
		// Update: 0x2004f270
		// OnObjectRemove: 0x2004f2a0
		// Clear: 0x2004f380

		void			AddBall(ObjectRef &object, char *pSprite, DVector *pSpeed);	// 0x2004f190
		void			AddBallSpark(DVector *pPos, DVector *pDir);	// 0x2004f3f0
		void			AddBallSparks(DVector *pPos);				// 0x2004f4f0
};

#endif  // __PLASMABALL_H__
