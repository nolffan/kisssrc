// Interval.h -- a time that grows, and gives fixed steps.
//
// cshell.dll 0x200dced0 to 0x200dcf30: the source belongs to the client shell.
// The names are ours.

#ifndef __INTERVAL_H__
#define __INTERVAL_H__

class Interval
{
	public:

					Interval();								// 0x200dced0
		void		Set(float fTime);						// 0x200dcee0
		void		Add(float fTime);						// 0x200dcef0
		bool		Take(float fStep, float *pLeft);		// 0x200dcf00: false if the time is less than the step

		float		m_fTime;			// +0x00
};

#endif  // __INTERVAL_H__
