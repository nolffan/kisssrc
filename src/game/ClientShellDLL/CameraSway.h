// CameraSway.h -- the colors that the camera adds to the view: pain, a new item, water, flashes.
//
// cshell.dll 0x200b7330 to 0x200b7ec0. The names are ours. (The class does not
// move the camera: the name comes from an early error.)

#ifndef __CAMERASWAY_H__
#define __CAMERASWAY_H__

#include "ClientGlobals.h"
#include "Timer.h"

#define NUM_VIEW_FLASHES	5

// A color that goes away. The size is 0x20.
class ViewFlash
{
	public:

		void			Start(DVector vColor, float fTime);	// 0x200b7dc0
		void			GetColor(DVector *pColor);			// 0x200b7df0
		void			Update(float fTime);				// 0x200b7e40
		bool			IsOn();								// 0x200b7e50
		void			Save(HMESSAGEWRITE hWrite);			// 0x200b7e60
		void			Load(HMESSAGEREAD hRead);			// 0x200b7e90

		Timer			m_Timer;			// +0x00
		DVector			m_vColor;			// +0x14
};

// The size is 0x10c.
class CameraSway
{
	public:

						CameraSway();						// 0x200b73d0
		void			ReadDamage(HMESSAGEREAD hRead);		// 0x200b7480
		void			AddDamage(DBYTE nDamage);			// 0x200b74b0: red
		void			ReadPickup(HMESSAGEREAD hRead);		// 0x200b7520
		void			StartPickup(DBYTE nSize);			// 0x200b7550: blue
		void			SetContainerColor(DVector *pColor);	// 0x200b75b0
		void			AddFlash(DVector vColor, float fTime);	// 0x200b75e0
		void			StartCurve();						// 0x200b7650
		void			StartFlash(float fTime, DVector vColor);	// 0x200b7660: from black to the color
		void			StartFlashScaled(float fTime, float r, float g, float b);	// 0x200b76b0: the same
		void			Update(HLOCALOBJ hCamera, float fTime);		// 0x200b7700
		void			Save(HMESSAGEWRITE hWrite);			// 0x200b7b50
		void			Load(HMESSAGEREAD hRead);			// 0x200b7ca0

		ViewFlash		m_Flashes[NUM_VIEW_FLASHES];	// +0x000
		DVector			m_vDamage;			// +0x0a0
		float			m_fDamageTime;		// +0x0ac
		float			m_fDamageLeft;		// +0x0b0
		float			m_fDamageStart;		// +0x0b4
		float			m_fDamageSize;		// +0x0b8
		DVector			m_vPickup;			// +0x0bc
		float			m_fPickupTime;		// +0x0c8
		float			m_fPickupLeft;		// +0x0cc
		float			m_fPickupStart;		// +0x0d0
		bool			m_bContainer;		// +0x0d4
		DVector			m_vContainer;		// +0x0d8
		DVector			m_vFlash;			// +0x0e4
		Timer			m_FlashTimer;		// +0x0f0
		float			m_fCurveTime;		// +0x104: the place in the curve
		bool			m_bStop;			// +0x108: true while the menus are open
};

#endif  // __CAMERASWAY_H__
