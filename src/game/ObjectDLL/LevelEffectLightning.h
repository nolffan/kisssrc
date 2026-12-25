// LevelEffectLightning.h -- CLevelEffectLightning, a lightning between two points.
//
// object.lto 0x1003ed60 to 0x1003f3c0. The names of the functions and of the members are ours.

#ifndef __LEVELEFFECTLIGHTNING_H__
#define __LEVELEFFECTLIGHTNING_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x90.
class CLevelEffectLightning : public CBaseClass
{
	public:

						CLevelEffectLightning();				// 0x1003ef20
		virtual			~CLevelEffectLightning();				// 0x1003ef70

		static CLevelEffectLightning*	Find(char *pName);		// 0x1003ee40

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003ef90
		virtual void	InitialUpdate(int nType);							// 0x1003f090
		virtual void	Update();											// 0x1003f150
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003f2f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003f240

		void			Start();								// 0x1003f1c0
		void			Stop();									// 0x1003f210
		char*			GetName();								// 0x10042a70, as other classes

		FixedString<16>	m_Name;					// +0x54
		DVector			m_vPos;					// +0x64
		DVector			m_vDest;				// +0x70
		float			m_fOnTimeMax;			// +0x7c
		float			m_fOnTimeMin;			// +0x80
		bool			m_bOn;					// +0x84
		float			m_fTimeLeft;			// +0x88
		bool			m_bAlwaysOn;			// +0x8c: it has no name, thus nothing can start it
};

#endif  // __LEVELEFFECTLIGHTNING_H__
