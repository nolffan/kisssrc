// TickCounter.h -- named counters of processor ticks.
//
// object.lto 0x100fd670 to 0x100fd890. The names are ours. "ShowServerTicks"
// prints the counters.

#ifndef __TICKCOUNTER_H__
#define __TICKCOUNTER_H__

#include <string.h>

#define NO_COUNTER	-1

// The size is 0x2c.
class TickCounter
{
	public:

				TickCounter()		{Init(0); m_bUsed = 0;}

		void	Init(char *pName)	// 0x100fd670
		{
			m_pName = pName;
			m_Unknown10 = 0;
			m_Unknown0c = 0;
			m_nTotal = 0;
			m_nTicks = 0;
		}

		void	Reset()				{m_nTotal = 0; m_nTicks = 0;}

		DDWORD	m_Unknown00;
		int		m_nTotal;			// +0x04
		int		m_nTicks;			// +0x08
		DDWORD	m_Unknown0c;
		DDWORD	m_Unknown10;
		char	*m_pName;			// +0x14
		DDWORD	m_Unknown18[4];
		DDWORD	m_bUsed;			// +0x28
};

class TickCounterMgr
{
	public:

		TickCounter* Get(int i)
		{
			if(i >= m_nMax)
				return 0;
			return &m_pCounters[i];
		}

		int GetTicks(int i)
		{
			TickCounter *pCounter = Get(i);
			if(!pCounter)
				return -1;
			return pCounter->m_nTicks;
		}

		char* GetName(int i)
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

		int Grow()					// 0x100fd690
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

		int TakeFree()				// 0x100fd730
		{
			int nOld = m_nFree;
			int i;

			for(i=m_nFree+1; i < m_nMax; i++)
			{
				if(!m_pCounters[i].m_bUsed)
					goto Found;
			}
			if(m_nFree > 0)
			{
				for(i=0; i < m_nFree; i++)
				{
					if(!m_pCounters[i].m_bUsed)
						goto Found;
				}
			}
			i = -1;

		Found:;
			m_nFree = i;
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
