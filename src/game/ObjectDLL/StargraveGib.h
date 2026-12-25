// StargraveGib.h -- CStargraveGib, a part of the body of Stargrave after its death.
//
// object.lto 0x10005fd0 to 0x10006a40. The names are ours, but for the name of the class.

#ifndef __STARGRAVEGIB_H__
#define __STARGRAVEGIB_H__

#include "BaseClass.h"
#include "SafeRef.h"

// The size is 0x74.
class CStargraveGib : public CBaseClass
{
	public:

						CStargraveGib();
		virtual			~CStargraveGib();

		static CStargraveGib*	Create(ObjectCreateStruct *pStruct);	// 0x10005fd0
		static CStargraveGib*	Spawn(char *pModel, char *pSkin, HOBJECT hOwner, DVector *pPos,
									DRotation *pRot, DVector *pVel, char *pNode);	// 0x10006220

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual void	Update();
		virtual void	TouchNotify(ObjectRef hObject, float fForce);

		DVector			m_vSpin;				// +0x54: radians in one second
		SafeRef			m_hOwner;				// +0x60
		char			*m_pNode;				// +0x64: the node of the owner that the beam goes to
		float			m_fNextBeam;			// +0x68
		float			m_fStartTime;			// +0x6c
		int				m_nBounces;				// +0x70
};

#endif  // __STARGRAVEGIB_H__
