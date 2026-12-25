// Timer.h -- a timer that counts down.
//
// object.lto 0x100dd280 to 0x100dd530. The names are ours.

#ifndef __TIMER_H__
#define __TIMER_H__

#include "GameEngine.h"

// The size is 0x14.
class Timer
{
	public:

					Timer();

		void		Start(float fDuration);
		void		Update(float fTime);
		float		GetElapsed();
		float		GetDuration();
		float		GetLeft();					// 0x200d68c0: only in cshell.dll
		float		GetFraction(float fTime);	// 0 at the start, 1 at the end
		float		GetFraction();
		float		GetFractionLeft(float fTime);
		float		GetFractionLeft();
		void		SetFraction(float fFraction);	// 0x200d6960: only in cshell.dll
		bool		IsDone(float fTime);
		void		Reverse();					// 0x200d69f0: only in cshell.dll
		bool		IsActive();
		bool		UpdateActive(float fTime);
		void		SetActive(bool bActive);
		void		SetMaxStep(float fMaxStep);
#ifdef CLIENTSHELL
		// Only cshell.dll has these.
		float		GetLeft();					// 0x200d68c0
		void		SetFraction(float fPart);	// 0x200d6960: more than 0 and not more than 1
		bool		IsDone();					// 0x200d6990
		void		Reverse();					// 0x200d69f0
		float		GetMaxStep();				// 0x200d6a50
#endif
		void		Save(HMESSAGEWRITE hWrite);
		void		Load(HMESSAGEREAD hRead);

		bool		m_bActive;		// +0x00
		float		m_fLeft;		// +0x04
		float		m_fOver;		// +0x08
		float		m_fDuration;	// +0x0c
		float		m_fMaxStep;		// +0x10
};

#endif  // __TIMER_H__
