// Leak.h -- CLeak, particles that come out of a hole.
//
// object.lto 0x1003d780 to 0x1003e210. The names of the functions and of the members are ours.

#ifndef __LEAK_H__
#define __LEAK_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x178.
class CLeak : public CBaseClass
{
	public:

						CLeak();								// 0x1003d940
		virtual			~CLeak();								// 0x1003d990

		static CLeak*	Find(char *pName);						// 0x1003d860

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003da10
		virtual void	InitialUpdate(int nType);							// 0x1003dac0
		virtual void	Update();											// 0x1003dfb0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003e0e0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003e090

		void			SendState();							// 0x1003dfd0: the clients get m_bOn
		void			Start();								// 0x1003e000
		void			Stop();									// 0x1003e020
		void			SetDamageBrush();						// 0x1003e040

		char*			GetName();								// 0x10042a70, as other classes

		FixedString<256>	m_Name;				// +0x54
		FixedString<32>	m_DamageBrushName;		// +0x154
		bool			m_bOn;					// +0x174
};

#endif  // __LEAK_H__
