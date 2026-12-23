// counter.h -- QueryPerformanceCounter counters (counter.cpp,
// 0x10010410 .. 0x100104b0).

#ifndef __COUNTER_H__
#define __COUNTER_H__

	#include <windows.h>


	#define CSTART_NONE		0
	#define CSTART_MICRO	1
	#define CSTART_MILLI	2


	// A counter is one QueryPerformanceCounter value (8 bytes).
	class CBaseCounter
	{
	public:

						CBaseCounter(DWORD startMode=CSTART_NONE);	// 0x10010440

		void			StartMicro()	{QueryPerformanceCounter(&m_Data);}
		void			StartMilli()	{QueryPerformanceCounter(&m_Data);}
		LONGLONG		CountTicks()
		{
			LARGE_INTEGER curTime;

			QueryPerformanceCounter(&curTime);
			return(curTime.QuadPart - m_Data.QuadPart);
		}

		LARGE_INTEGER	m_Data;
	};


	void	cnt_StartCounter(CBaseCounter *pCounter);		// 0x10010410
	DWORD	cnt_EndCounter(CBaseCounter *pCounter);			// 0x10010430


	// Adds the ticks of its life to a total.
	class CountAdder
	{
	public:

						CountAdder(DWORD *pNum)
						{
							m_pNum = pNum;
							cnt_StartCounter(&m_Counter);
						}

						~CountAdder()
						{
							*m_pNum += cnt_EndCounter(&m_Counter);
						}

		CBaseCounter	m_Counter;
		DWORD			*m_pNum;
	};

#endif  // __COUNTER_H__
