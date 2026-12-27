// Gib.h -- CGib, a part of a body or a model that flies, bounces and fades.
//
// object.lto 0x100db370 to 0x100dbd60. The names of the members are ours.

#ifndef __GIB_H__
#define __GIB_H__

#include "BaseAI.h"

// The size is 0x78.
class CGib : public CBaseClass
{
	public:

		static CGib*	Create(ObjectCreateStruct *pStruct);			// 0x100db460

						CGib(DBYTE nType=OT_MODEL);						// 0x100db4b0
		virtual			~CGib();	// 0x100db520

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100db630
		void			InitialUpdate(int nType);						// 0x100db660
		void			Update();										// 0x100db6c0
		void			TouchNotify(ObjectRef hObject, float fForce);	// 0x100db7d0

		float			m_fAlpha;				// +0x54
		HOBJECT			m_hOwner;				// +0x58
		float			m_fFadeTime;			// +0x5c: the start of the fade
		bool			m_bStartFade;			// +0x60
		bool			m_bMoving;				// +0x61
		bool			m_bBounced;				// +0x62: since the last update
		float			m_fEndTime;				// +0x64
		DVector			m_vSplat;				// +0x68: the last mark of blood
		int				m_nBlood;				// +0x74
};

#define NUM_SPLATS			5
#define NUM_GREENSPLATS		4

// The marks of blood on the surfaces.
extern char	*g_RedSplats[NUM_SPLATS];				// 0x10141944
extern char	*g_GreenSplats[NUM_GREENSPLATS];		// 0x10141958

CGib*	CreateGib(ObjectCreateStruct *pStruct, HOBJECT hOwner, DVector *pPos, DRotation *pRot, DVector *pVel, int nBlood);	// 0x100db530

// A sprite on a surface of the world. dwFlags is not used.
void	AddSurfaceSprite(HPOLY hPoly, DVector *pNormal, DDWORD dwFlags, DVector *pPos, char *pSprite);	// 0x10102350

#endif  // __GIB_H__
