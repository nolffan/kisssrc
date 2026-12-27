// BlackwellFire.h -- the smoke, the sparks and the ribbons around the boss Blackwell.
//
// cshell.dll 0x2004b180 to 0x2004d030. The names are ours. The functions from
// 0x2004cae0 to 0x2004cf20 are a second copy of RisingRibbon that nothing uses.

#ifndef __BLACKWELLFIRE_H__
#define __BLACKWELLFIRE_H__

#include "SfxMgr.h"
#include "PolyStrip.h"
#include "Ribbon.h"
#include "Timer.h"

#define SFX_BLACKWELLFIRE	0x5a

#define MAX_BLACKWELLFIRES	3

#define NUM_FIRE_PUFFS		80
#define NUM_BURST_PUFFS		120
#define NUM_RISING_RIBBONS	40

// What the message tells.
enum BlackwellMessage
{
	BLACKWELL_EXPLODE2		= 2,
	BLACKWELL_EXPLODE		= 3,
	BLACKWELL_START			= 4,
	BLACKWELL_SMOKEON		= 5,
	BLACKWELL_RIBBONS		= 6,
	BLACKWELL_POINT			= 7,
	BLACKWELL_BURST			= 8,
	BLACKWELL_FOUNTAIN		= 9
};

// A square of a PolyStrip that moves and turns around the y axis. The size is 0x4c.
class StripPuff
{
	public:

						StripPuff()			{}						// 0x2004c030
						~StripPuff()		{}						// 0x2004c040

		void			Start(PolyStrip *pStrip, int nIndex, float fTime, DVector vPos, DVector vVel, DVector vAccel, float fAngle, float fSpin);	// 0x2004c050
		bool			Update(float fTime);						// 0x2004c0f0: false when the time is over
		DBOOL			IsActive()			{return m_Timer.IsActive() ? DTRUE : DFALSE;}	// 0x2004c540

		Timer			m_Timer;					// +0x00
		DVector			m_vPos;						// +0x14
		PolyStrip		*m_pStrip;					// +0x20
		int				m_nIndex;					// +0x24
		float			m_fAngle;					// +0x28: degrees
		float			m_fSpin;					// +0x2c
		DVector			m_vVel;						// +0x30
		DVector			m_vAccel;					// +0x3c
		DDWORD			m_Unknown48;				// +0x48
};

// A ribbon that flies up and turns. The size is 0xd28.
class RisingRibbon : public RibbonSource
{
	public:

						RisingRibbon();								// 0x2004c640
						~RisingRibbon()		{}						// 0x2004c6d0

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// 0x2004c900
		

		void			Start(DVector vPos);						// 0x2004c6f0
		bool			Update(float fTime);						// 0x2004c7e0: false when the time is over
		DBOOL			IsActive()			{return m_Timer.IsActive() ? DTRUE : DFALSE;}	// 0x2004c8f0

		Timer			m_Timer;					// +0x004
		DVector			m_vPos;						// +0x018
		TimedRibbon		m_Ribbon;					// +0x024
		float			m_fAngle;					// +0xd10: degrees
		float			m_fSpin;					// +0xd14
		float			m_fSpeed;					// +0xd18
		float			m_fAccel;					// +0xd1c
		float			m_fRadius;					// +0xd20
		DDWORD			m_Unknownd24;				// +0xd24
};

// The same. No function uses it.
class UnusedRibbon : public RibbonSource
{
	public:

						UnusedRibbon();								// 0x2004cae0
						~UnusedRibbon()		{}						// 0x2004cb20

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// 0x2004cd50
		

		void			Start(DVector vPos);						// 0x2004cb40
		bool			Update(float fTime);						// 0x2004cc30: false when the time is over
		DBOOL			IsActive()			{return m_Timer.IsActive() ? DTRUE : DFALSE;}	// 0x2004cd40

		Timer			m_Timer;					// +0x004
		DVector			m_vPos;						// +0x018
		TimedRibbon		m_Ribbon;					// +0x024
		float			m_fAngle;					// +0xd10: degrees
		float			m_fSpin;					// +0xd14
		float			m_fSpeed;					// +0xd18
		float			m_fAccel;					// +0xd1c
		float			m_fRadius;					// +0xd20
		DDWORD			m_Unknownd24;				// +0xd24
};

// The size is 0x271a8.
class BlackwellFire
{
	public:

						BlackwellFire();							// 0x2004b6b0
						~BlackwellFire()	{}						// 0x2004b840

		void			HandleMessage(int nMessage, HMESSAGEREAD hMessage);	// 0x2004b910
		void			Update(float fTime);						// 0x2004b9d0
		void			Clear();									// 0x2004ba50
		void			OnStartDone(float fTime);					// 0x2004ba60
		bool			UpdateSmoke(float fTime);					// 0x2004ba70
		bool			UpdateBurst(float fTime);					// 0x2004bc60
		bool			UpdateFountain(float fTime);				// 0x2004be30
		bool			UpdateRibbons(float fTime);					// 0x2004c550

		HLOCALOBJ		m_hObject;					// +0x00000
		Timer			m_StartTimer;				// +0x00004
		Timer			m_SmokeTimer;				// +0x00018
		PolyStrip		m_SmokeStrip;				// +0x0002c
		StripPuff		m_Smoke[NUM_FIRE_PUFFS];	// +0x0016c
		Timer			m_BurstTimer;				// +0x0192c
		PolyStrip		m_BurstStrip;				// +0x01940
		StripPuff		m_Burst[NUM_BURST_PUFFS];	// +0x01a80
		Timer			m_FountainTimer;			// +0x03e20
		PolyStrip		m_FountainStrip;			// +0x03e34
		StripPuff		m_Fountain[NUM_BURST_PUFFS];	// +0x03f74
		Timer			m_RibbonTimer;				// +0x06314
		Timer			m_NextRibbonTimer;			// +0x06328
		RisingRibbon	m_Ribbons[NUM_RISING_RIBBONS];	// +0x0633c
		Timer			m_Timer2717c;				// +0x2717c
		DVector			m_vPoint;					// +0x27190
		DVector			m_vPos;						// +0x2719c
};

class BlackwellFireCreator : public SfxCreator
{
	public:

						BlackwellFireCreator()		{}				// 0x2004b210
						// ~BlackwellFireCreator: 0x2004b180

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004b240
		virtual void	Update(float fTime);						// 0x2004b2d0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004b360
		virtual void	Clear();									// 0x2004b3a0

		void			Explode(ObjectRef &object);					// 0x2004b3e0

		BlackwellFire	m_Fires[MAX_BLACKWELLFIRES];	// +0x04
};

#endif  // __BLACKWELLFIRE_H__
