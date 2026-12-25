// LightFlare.h -- the flare of a light: it fades when the camera cannot see it.
//
// cshell.dll 0x20055ae0 to 0x20056680. The names are ours.

#ifndef __LIGHTFLARE_H__
#define __LIGHTFLARE_H__

#include "SfxMgr.h"

#define SFX_LIGHTFLARE		0x16
#define SFX_BLINKFLARE		0x31

// The states of the alpha of a flare.
#define FLARE_ON			0
#define FLARE_FADEIN		1
#define FLARE_FADEOUT		2
#define FLARE_OFF			3

// The size is 0x38.
class LightFlare : public ActiveItem
{
	public:

						LightFlare()		{Init();}				// 0x20055ee0
						~LightFlare();								// 0x20055f00

		virtual void	Init();										// 0x20055f10
		virtual void	Term()				{Clear();}				// 0x20055f40

		void			Setup(HLOCALOBJ hObject, DBYTE nId, float fOnTime, float fOffTime);	// 0x20055f50
		void			Update(float fTime);						// 0x20056010
		void			Clear();									// 0x200565d0

		HLOCALOBJ		m_hObject;					// +0x10
		float			m_fInterval;				// +0x14: between two tests
		float			m_fTimer;					// +0x18
		bool			m_bVisible;					// +0x1c
		int				m_nState;					// +0x20: FLARE_
		float			m_fOnTime;					// +0x24
		float			m_fOffTime;					// +0x28
		float			m_fBlinkTime;				// +0x2c: of the next change
		int				m_bBlinkOff;				// +0x30
		DBYTE			m_nId;						// +0x34
};

class LightFlareCreator : public SfxPoolCreator<LightFlare>
{
	public:

						LightFlareCreator()	{m_pPool = new ActivePool<LightFlare>(16); m_nFrame = -1;}	// 0x20055b40

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20055c40
		virtual void	Update(float fTime);						// 0x20055d10
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20055de0
		// Clear: 0x20055e70

		DDWORD			m_nFrame;					// +0x08
};

#endif  // __LIGHTFLARE_H__
