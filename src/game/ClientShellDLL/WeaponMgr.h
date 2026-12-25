// WeaponMgr.h -- the weapons of the player.
//
// cshell.dll 0x2009d890 to 0x2009f570. The names are ours.

#ifndef __WEAPONMGR_H__
#define __WEAPONMGR_H__

#include "ClientWeapon.h"

#define NUM_WEAPONS			13

// The zoom of the camera (the Hawk Eyes). The size is 0x24.
class CameraZoom
{
	public:

						CameraZoom();								// 0x2009f010
		float			GetDegrees()		{return m_fDegrees;}
		float			GetTime()			{return m_fTime;}
		bool			IsOn();										// 0x2009f030
		void			SetOn(bool bOn);							// 0x2009f040
		void			ZoomIn(float fDegrees, float fTime);		// 0x2009f070
		void			ZoomOut(float fTime);						// 0x2009f1f0
		void			Toggle(float fDegrees, float fTime);		// 0x2009f320
		void			Update(float fTime, float *pFovX, float *pFovY);	// 0x2009f350
		void			Save(HMESSAGEWRITE hWrite);					// 0x2009f4b0
		void			Load(HMESSAGEREAD hRead);					// 0x2009f510

		bool			m_bOn;				// +0x00
		bool			m_bIn;				// +0x01
		float			m_fDegrees;			// +0x04
		float			m_fTime;			// +0x08
		Timer			m_Timer;			// +0x0c
		HSOUNDDE		m_hSound;			// +0x20
};

// The size is 0x80.
class WeaponMgr
{
	public:

						WeaponMgr();								// 0x2009d890
						~WeaponMgr();								// 0x2009d8c0

		void			DeleteAll();								// 0x2009d8d0
		void			Init(CClientShell *pShell);					// 0x2009d900

		// These make only the weapons of one character. The others are a ClientWeapon
		// without a type. No function calls them.
		void			CreateSet1();								// 0x2009dbe0
		void			CreateSet2();								// 0x2009deb0
		void			CreateSet3();								// 0x2009e170
		void			CreateSet4();								// 0x2009e430
		void			CreateSet5();								// 0x2009e6f0

		void			Term();										// 0x2009e9b0
		void			Select(int nWeapon, bool bSend);			// 0x2009e9e0
		void			ForceReady(int nWeapon);					// 0x2009ea30
		void			Show(bool bShow);							// 0x2009ea80
		void			Update(float fTime);						// 0x2009eae0
		void			UpdateRecoil(float fTime);					// 0x2009ec10
		int				GetCharacter();								// 0x2009ed30
		void			ReadSlots();								// 0x2009ed40
		void			OnNewWeapon(int nWeapon);					// 0x2009ee00
		void			SelectPrev();								// 0x2009ee60
		void			SelectNext();								// 0x2009eee0
		ClientWeapon*	FindSlot(int nSlot);						// 0x2009ef60
		void			RemoveWeapons();							// 0x2009efb0
		void			Save(HMESSAGEWRITE hWrite);					// 0x2009eff0
		void			Load(HMESSAGEREAD hRead);					// 0x2009f000

		ClientWeapon*	Get(int nWeapon)	{return m_pWeapons[nWeapon - ITEM_FISTS];}

		ClientWeapon	*m_pCurrent;			// +0x00
		ClientWeapon	*m_pWeapons[NUM_WEAPONS];	// +0x04: from ITEM_FISTS
		CClientShell	*m_pShell;				// +0x38
		CameraZoom		m_Zoom;					// +0x3c
		DVector			m_vRecoil;				// +0x60
		DVector			m_vAimPoint;			// +0x6c
		DDWORD			m_Unknown78;
		bool			m_bShow;				// +0x7c
};

#endif  // __WEAPONMGR_H__
