// Leak.h -- steam that comes out of a place. The text of an error calls the class "CLeak".
//
// cshell.dll 0x20073d30 to 0x20074950. The other names are ours.

#ifndef __LEAK_H__
#define __LEAK_H__

#include "SfxMgr.h"
#include "Interval.h"
#include "Particle.h"
#include "WaterLeak.h"

#define SFX_LEAK			0x4c

// The size is 0x15c.
class Leak : public ObjectEffect
{
	public:

						Leak(ObjectRef &object);					// 0x20073df0
						// The deleting destructor is at 0x20073ee0.
		virtual			~Leak();									// 0x20073f00
		virtual void	Update(float fTime);						// 0x20074300
		virtual bool	IsDone();									// 0x20074440

		bool			Read(HMESSAGEREAD hMessage);				// 0x20073fe0
		void			SetInfo(LeakInfo *pInfo);					// 0x20074240
		void			SetRotation(DRotation *pRot);				// 0x200742a0
		void			SetDir(DVector *pDir);						// 0x200742c0
		void			SetPos(DVector *pPos);						// 0x200742e0
		void			AddPuff(DVector *pDir, float fTime);		// 0x20074450

		DVector			m_vPos;						// +0x008
		Rotation		m_Rot;						// +0x014
		float			m_fSpeed;					// +0x024
		float			m_fSpread;					// +0x028: the largest angle to the direction
		DDWORD			m_Unknown02c[3];
		float			m_fInterval;				// +0x038
		float			m_fPuffTime;				// +0x03c
		float			m_fRise;					// +0x040: the end speed to the top
		FixedString<0x100>	m_Sprite;				// +0x044
		float			m_fScale;					// +0x144
		DBYTE			m_bUnlit;					// +0x148
		bool			m_bError;					// +0x149: it told the error
		OwnerPtrList<Particle>	m_Puffs;			// +0x14c
		Interval		m_Time;						// +0x158
};

// The constructor: 0x20074690
// The destructor: 0x20073d70
// Create: 0x20074770
// Update: 0x20074860
// OnObjectRemove: 0x20074890
// Clear: 0x20074910
typedef SfxObjectCreator<Leak, 200> LeakCreator;	// ~OwnerPtrList<Leak>: 0x20074720

// Makes the object too. No function that we know calls it.
Leak*	CreateLeak(LeakInfo *pInfo, DVector *pDir);				// 0x20074100

#endif  // __LEAK_H__
