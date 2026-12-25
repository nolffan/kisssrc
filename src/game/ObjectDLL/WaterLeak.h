// WaterLeak.h -- CWaterLeak, water that comes out of a hole.
//
// object.lto 0x1004e190 to 0x1004ea10. The names of the functions and of the members are ours.

#ifndef __WATERLEAK_H__
#define __WATERLEAK_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x17c.
class CWaterLeak : public CBaseClass
{
	public:

						CWaterLeak();							// 0x1004e350
		virtual			~CWaterLeak();							// 0x1004e3b0

		static CWaterLeak*	Find(char *pName);					// 0x1004e270

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004e430
		virtual void	InitialUpdate(int nType);							// 0x1004e640
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004e8c0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004e810

		void			SendState();							// 0x1004e7c0: the clients get m_bOn
		void			Start();								// 0x1004e7f0
		void			Stop();									// 0x1004e800
		char*			GetName();								// 0x10042a70, as other classes

		FixedString<256>	m_Name;				// +0x54
		DVector			m_vPos;					// +0x154
		DVector			m_vDir;					// +0x160
		float			m_fVelocity;			// +0x16c
		float			m_fMaxAngle;			// +0x170: radians
		float			m_fFloor;				// +0x174: the height of the floor
		bool			m_bOn;					// +0x178
};

#endif  // __WATERLEAK_H__
