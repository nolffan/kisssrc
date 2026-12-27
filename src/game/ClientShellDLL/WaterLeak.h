// WaterLeak.h -- drops that come out of a place and splash on a floor.
//
// cshell.dll 0x200803d0 to 0x200812d0. The names are ours.

#ifndef __WATERLEAK_H__
#define __WATERLEAK_H__

#include "SfxMgr.h"
#include "Interval.h"
#include "StrCopy.h"

#define SFX_WATERLEAK		0x46

// The data of a leak that the client makes. The size is 0x18.
class LeakInfo
{
	public:

		DVector			m_vPos;						// +0x00
		float			m_fSpeed;					// +0x0c
		float			m_fSpread;					// +0x10: the largest angle to the direction
		float			m_fFloor;					// +0x14
};

// The size is 0xd0.
class WaterLeak : public ObjectEffect
{
	public:

						WaterLeak(ObjectRef &object);				// 0x20080490
						// The deleting destructor is at 0x20080640.
		virtual			~WaterLeak();								// 0x20080660
		virtual void	Update(float fTime);						// 0x20080b00
		virtual bool	IsDone();									// 0x20080d00

		bool			Read(HMESSAGEREAD hMessage);				// 0x200807d0
		void			SetInfo(LeakInfo *pInfo);					// 0x200809e0
		void			Start();									// 0x20080a50
		void			Stop();										// 0x20080a70
		void			SetRotation(DRotation *pRot);				// 0x20080a90
		void			SetDir(DVector *pDir);						// 0x20080ab0
		void			SetPos(DVector *pPos);						// 0x20080ad0
		void			SetFloor(float fFloor);						// 0x20080af0
		void			AddDrop(DVector *pDir, float fTime);		// 0x20080d10
		void			AddSplash(DVector *pPos);					// 0x20080e90
		void			SetDropSprite(char *pName);					// 0x20080fb0
		void			SetSplashSprite(char *pName);				// 0x20080fe0

		DVector			m_vPos;						// +0x08
		Rotation		m_Rot;						// +0x14
		float			m_fSpeed;					// +0x24
		float			m_fSpread;					// +0x28
		float			m_fFloor;					// +0x2c
		float			m_fInterval;				// +0x30
		FixedString<0x40>	m_DropSprite;			// +0x34
		FixedString<0x40>	m_SplashSprite;			// +0x74
		OwnerPtrList<Particle>	m_Drops;			// +0xb4
		OwnerPtrList<Particle>	m_Splashes;			// +0xc0
		Interval		m_Time;						// +0xcc
};

// Makes a leak that the server does not know. NULL if there is no object.
WaterLeak*	CreateWaterLeak(LeakInfo *pInfo, DVector *pDir);		// 0x20080890

class WaterLeakCreator : public SfxCreator
{
	public:

						WaterLeakCreator()	{m_Leaks.Create(100);}	// 0x20081010
						// ~WaterLeakCreator: 0x20080410

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200810f0
		virtual void	Update(float fTime);						// 0x200811e0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20081210
		virtual void	Clear()				{m_Leaks.DeleteAll();}	// 0x20081290

		OwnerPtrList<WaterLeak>	m_Leaks;			// +0x04, ~: 0x200810a0
};

#endif  // __WATERLEAK_H__
