// TiberiusWhip.h -- the whip of the boss Tiberius.
//
// cshell.dll 0x2004e000 to 0x2004e550. The names are ours.

#ifndef __TIBERIUSWHIP_H__
#define __TIBERIUSWHIP_H__

#include "SfxMgr.h"
#include "PolyStrip.h"

#define SFX_TIBERIUSWHIP	0x59

#define NUM_WHIP_NODES		12

class TiberiusWhipCreator : public SfxCreator
{
	public:

						TiberiusWhipCreator()						// 0x2004e080
		{
			m_hBoss = 0;
			m_hTarget = 0;
			m_hPlayer = 0;
		}

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004e0b0
		virtual void	Update(float fTime);						// 0x2004e110
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004e170
		virtual void	Clear();									// 0x2004e1d0

		void			UpdateWhip(float fTime);					// 0x2004e1e0
		void			CreateWhip();								// 0x2004e3c0

		PolyStrip		m_Strip;					// +0x004
		HLOCALOBJ		m_hBoss;					// +0x144
		DDWORD			m_Unknown148[3];			// +0x148
		HLOCALOBJ		m_hTarget;					// +0x154: the whip goes to this object in one line
		HLOCALOBJ		m_hPlayer;					// +0x158: the player moves with this object
};

#endif  // __TIBERIUSWHIP_H__
