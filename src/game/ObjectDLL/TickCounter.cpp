// TickCounter.cpp -- named counters of processor ticks.
//
// object.lto 0x10102670 to 0x10102730. The names are ours.

#include "TickCounter.h"

TickCounterMgr	g_TickCounters;			// 0x10172ed0


TickCounterMgr::TickCounterMgr()
{
	m_pCounters = new TickCounter[4];
	m_nMax = 4;
	m_nUsed = 0;
	m_nFree = 0;
}


TickCounterMgr::~TickCounterMgr()
{
	delete[] m_pCounters;
	m_pCounters = 0;
}
