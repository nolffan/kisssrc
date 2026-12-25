// GroundPound.h -- CGroundPound, the wave in the ground that CStrongman makes.
//
// object.lto 0x1008ac70 to 0x1008bb60. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __GROUNDPOUND_H__
#define __GROUNDPOUND_H__

#include "BaseClass.h"
#include "Sound.h"

extern float	g_fGroundPoundDamage;		// 0x10139af0: for each second. It is in Strongman.cpp

// The size is 0x1fc.
class CGroundPound : public CBaseClass
{
	public:

						CGroundPound(DBYTE nType=OT_NORMAL);			// 0x1008ad30
						~CGroundPound();								// 0x1008ade0

		static CGroundPound*	Create(ObjectCreateStruct *pStruct);	// 0x1008ace0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100678b0
		virtual void	InitialUpdate(int nType);						// 0x1008ae40
		virtual void	Update();										// 0x1008b0d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1008b970
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1008b840

		// pNormal is the normal of the ground. This function changes its sign.
		void			Start(HOBJECT hOwner, DVector *pPos, DVector *pNormal, DVector *pDir);	// 0x1008ae90
		bool			IsInWave(DVector *pPos, float fRadius);			// 0x1008b5d0
		void			DamageMonster(HOBJECT hObject, float fTime);	// 0x1008b6d0
		void			StopSound();									// 0x1008b830

		HOBJECT			m_hOwner;			// +0x54
		DVector			m_vStart;			// +0x58
		DVector			m_vDir;				// +0x64
		DVector			m_vFlatDir;			// +0x70: m_vDir without its height
		DVector			m_vPos;				// +0x7c: the front of the wave
		DPlane			m_Ground;			// +0x88
		DPlane			m_Under;			// +0x98: the same plane, from the other side
		DBYTE			m_bFirstUpdate;		// +0xa8
		float			m_fLastTime;		// +0xac
		float			m_fStartTime;		// +0xb0
		float			m_Unknownb4;
		float			m_fDist;			// +0xb8: from the start to the front of the wave
		SoundPlayer		m_Sound;			// +0xbc
};

#endif  // __GROUNDPOUND_H__
