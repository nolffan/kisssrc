// TickCounter.h -- named counters of processor ticks.
//
// object.lto 0x100fd670 to 0x100fd890. The names are ours. "ShowServerTicks"
// prints the counters.

#ifndef __TICKCOUNTER_H__
#define __TICKCOUNTER_H__

#include <string.h>
#include "GameEngine.h"

#define NO_COUNTER	-1

// The size is 0x2c.
class TickCounter
{
	public:

				TickCounter()		{Init(0); m_bUsed = 0;}

		void	Init(char *pName)	// 0x100fd670, 0x200c6a50
		{
			m_pName = pName;
			m_nMaxTicks = 0;
			m_nMaxLast = 0;
			m_nLast = 0;
			m_nTicks = 0;
		}

		void	Reset()				{m_nLast = 0; m_nTicks = 0;}

		void	Start()				{g_pGameDE->StartCounter(&m_Counter);}

		int		Stop()						// 0x100f8bb0, 0x200031a0
		{
			DDWORD nTicks = g_pGameDE->EndCounter(&m_Counter);
			m_nLast = nTicks;
			m_nTicks += nTicks;
			if(m_nLast > m_nMaxLast)
				m_nMaxLast = m_nLast;
			if(m_nTicks > m_nMaxTicks)
				m_nMaxTicks = m_nTicks;
			return m_nLast;
		}

		DDWORD	m_Unknown00;
		DDWORD	m_nLast;			// +0x04
		DDWORD	m_nTicks;			// +0x08: since the last reset
		DDWORD	m_nMaxLast;			// +0x0c
		DDWORD	m_nMaxTicks;		// +0x10
		char	*m_pName;			// +0x14
		DCounter	m_Counter;		// +0x18
		DDWORD	m_bUsed;			// +0x28
};

class TickCounterMgr
{
	public:

					TickCounterMgr();	// 0x101026d0, 0x200dce70
					~TickCounterMgr();	// 0x101026b0, 0x200dce50

		TickCounter* Get(int i)
		{
			if(i >= m_nMax)
				return 0;
			return &m_pCounters[i];
		}

		int GetTicks(int i)			// 0x200c9b70
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;
			return pCounter->m_nTicks;
		}

		// These are only in cshell.dll.
		int GetLast(int i)
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;
			return pCounter->m_nLast;
		}

		int GetMaxLast(int i)
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;
			return pCounter->m_nMaxLast;
		}

		int GetMaxTicks(int i)		// 0x200c9ba0
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;
			return pCounter->m_nMaxTicks;
		}

		int Clear(int i)			// 0x200c9c10
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;
			pCounter->m_nMaxTicks = 0;
			pCounter->m_nMaxLast = 0;
			pCounter->m_nLast = 0;
			pCounter->m_nTicks = 0;
			return 1;
		}

		void ResetAll()				// 0x200c9bd0
		{
			for(int i=0; i < m_nMax; i++)
				Reset(i);
		}

		char* GetName(int i)		// 0x200c9c50
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return 0;
			return pCounter->m_pName;
		}

		void Reset(int i)
		{
			TickCounter *pCounter = Get(i);
			if(pCounter)
				pCounter->Reset();
		}

		int Start(int i)			// 0x200790d0
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return 0;
			pCounter->Start();
			return 1;
		}

		int Stop(int i)				// 0x2002c810
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;
			return pCounter->Stop();
		}

		int Grow()					// 0x100fd690, 0x200c6b60
		{
			int nNew = m_nMax + 4;
			TickCounter *pNew = new TickCounter[nNew];
			if(!pNew)
				return 0;

			memcpy(pNew, m_pCounters, m_nMax * sizeof(TickCounter));
			delete[] m_pCounters;
			m_pCounters = pNew;
			m_nFree = m_nMax;
			m_nMax = nNew;
			return 1;
		}

		// The next one that is free, or -1.
		int FindFree(int nAfter)	// 0x200c6cf0
		{
			int i;

			for(i=nAfter+1; i < m_nMax; i++)
			{
				if(!m_pCounters[i].m_bUsed)
					return i;
			}
			if(nAfter > 0)
			{
				for(i=0; i < nAfter; i++)
				{
					if(!m_pCounters[i].m_bUsed)
						return i;
				}
			}
			return -1;
		}

		int TakeFree()				// 0x100fd730
		{
			int nOld = m_nFree;
			m_nFree = FindFree(m_nFree);
			m_nUsed++;
			m_pCounters[nOld].m_bUsed = 1;
			return nOld;
		}

		int Take()					// 0x100fd7a0
		{
			if(m_nFree != -1 && m_nUsed < m_nMax)
				return TakeFree();
			if(!Grow())
				return -1;
			return TakeFree();
		}

		int Add(char *pName)
		{
			int i = Take();
			if(i == -1)
				return -1;

			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;

			pCounter->Init(pName);
			return i;
		}

		TickCounter	*m_pCounters;	// +0x00
		int			m_nMax;			// +0x04
		int			m_nUsed;		// +0x08
		int			m_nFree;		// +0x0c
};

extern TickCounterMgr	g_TickCounters;		// 0x10172ed0

#endif  // __TICKCOUNTER_H__
