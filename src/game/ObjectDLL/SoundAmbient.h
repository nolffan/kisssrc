// SoundAmbient.h -- CSoundAmbient, a sound of the level.
//
// object.lto 0x10042520 to 0x10042e90. The names of the functions and of the members are ours.

#ifndef __SOUNDAMBIENT_H__
#define __SOUNDAMBIENT_H__

#include "BaseClass.h"
#include "Sound.h"
#include "StrCopy.h"

// The size is 0x2d0.
class CSoundAmbient : public CBaseClass
{
	public:

						CSoundAmbient();						// 0x100426e0
		virtual			~CSoundAmbient();						// 0x100427a0

		static CSoundAmbient*	Find(char *pName);				// 0x10042600

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10042830
		virtual void	InitialUpdate(int nType);							// 0x10042a00
		virtual void	Update();											// 0x10042b90
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10042ce0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10042c10

		char*			GetName();								// 0x10042a70
		void			Stop();									// 0x10042a80
		void			Start();								// 0x10042ac0
		void			PlaySound();							// 0x10042b00
		void			SetRandomUpdate();						// 0x10042bd0

		FixedString<32>	m_Name;					// +0x54
		FixedString<256>	m_SoundName;		// +0x74
		bool			m_bAmbient;				// +0x174
		float			m_fInnerRadius;			// +0x178
		float			m_fOuterRadius;			// +0x17c
		bool			m_bLoop;				// +0x180
		float			m_fRandomLower;			// +0x184
		float			m_fRandomUpper;			// +0x188
		bool			m_bOn;					// +0x18c
		SoundPlayer		m_Sound;				// +0x190
};

#endif  // __SOUNDAMBIENT_H__
