// counter.cpp -- QueryPerformanceCounter counters.
//
// KISS d3d.ren 0x1001ac60 .. 0x1001acb0.
//
// Related source: PH counter.cpp


// Includes...

#include "counter.h"


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseCounter::CBaseCounter   [KISS 0x1001ac60]
// ----------------------------------------------------------------------- //

CBaseCounter::CBaseCounter(DWORD startMode)
{
	if(startMode == CSTART_MILLI)
		StartMilli();
	else if(startMode == CSTART_MICRO)
		StartMicro();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	cnt_StartCounter   [KISS 0x1001ac80]
// ----------------------------------------------------------------------- //

void cnt_StartCounter(CBaseCounter *pCounter)
{
	pCounter->StartMicro();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	cnt_EndCounter   [KISS 0x1001ac90]
// ----------------------------------------------------------------------- //

DWORD cnt_EndCounter(CBaseCounter *pCounter)
{
	return((DWORD)pCounter->CountTicks());
}
