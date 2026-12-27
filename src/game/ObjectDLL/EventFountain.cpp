// EventFountain.cpp -- the events of the fountain of the city square.
//
// object.lto 0x100b3a50 to 0x100b4190. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "CitySquareFountain.h"
#include "Print.h"


class CCinematicEventCitySquareFountainStart : public CCinematicEvent
{
	public:

						CCinematicEventCitySquareFountainStart();
						~CCinematicEventCitySquareFountainStart();	// 0x100b3b90

		virtual char*	GetName()	{return "CCinematicEventCitySquareFountainStart";}	// 0x100b3b40
		virtual void	Start();				// 0x100b3ba0
};

DECLARE_EVENT(CCinematicEventCitySquareFountainStart)
REGISTER_COMMAND(CCinematicEventCitySquareFountainStart, "citysquare_fountain_start")
REGISTER_EVENT(CCinematicEventCitySquareFountainStart)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainStart::CCinematicEventCitySquareFountainStart   [0x100b3b50]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainStart::CCinematicEventCitySquareFountainStart()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainStart::~CCinematicEventCitySquareFountainStart   [0x100b3b90]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainStart::~CCinematicEventCitySquareFountainStart()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainStart::Start   [0x100b3ba0]
// ----------------------------------------------------------------------- //
void CCinematicEventCitySquareFountainStart::Start()
{
	CCitySquareFountain::Start();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCitySquareFountainStart   [0x100b3bb0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCitySquareFountainStart(char *pContext, int nArgs, char **ppArgs)
{
	return new CCinematicEventCitySquareFountainStart;
}


class CCinematicEventCitySquareFountainReset : public CCinematicEvent
{
	public:

						CCinematicEventCitySquareFountainReset();
						~CCinematicEventCitySquareFountainReset();	// 0x100b3d60

		virtual char*	GetName()	{return "CCinematicEventCitySquareFountainReset";}	// 0x100b3d10
		virtual void	Start();				// 0x100b3d70
};

DECLARE_EVENT(CCinematicEventCitySquareFountainReset)
REGISTER_COMMAND(CCinematicEventCitySquareFountainReset, "citysquare_fountain_reset")
REGISTER_EVENT(CCinematicEventCitySquareFountainReset)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainReset::CCinematicEventCitySquareFountainReset   [0x100b3d20]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainReset::CCinematicEventCitySquareFountainReset()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainReset::~CCinematicEventCitySquareFountainReset   [0x100b3d60]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainReset::~CCinematicEventCitySquareFountainReset()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainReset::Start   [0x100b3d70]
// ----------------------------------------------------------------------- //
void CCinematicEventCitySquareFountainReset::Start()
{
	CCitySquareFountain::Stop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCitySquareFountainReset   [0x100b3d80]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCitySquareFountainReset(char *pContext, int nArgs, char **ppArgs)
{
	return new CCinematicEventCitySquareFountainReset;
}


class CCinematicEventCitySquareFountainOff : public CCinematicEvent
{
	public:

						CCinematicEventCitySquareFountainOff();
						~CCinematicEventCitySquareFountainOff();	// 0x100b3f30

		virtual char*	GetName()	{return "CCinematicEventCitySquareFountainOff";}	// 0x100b3ee0
		virtual void	Start();				// 0x100b3f40
};

DECLARE_EVENT(CCinematicEventCitySquareFountainOff)
REGISTER_COMMAND(CCinematicEventCitySquareFountainOff, "citysquare_fountain_off")
REGISTER_EVENT(CCinematicEventCitySquareFountainOff)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainOff::CCinematicEventCitySquareFountainOff   [0x100b3ef0]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainOff::CCinematicEventCitySquareFountainOff()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainOff::~CCinematicEventCitySquareFountainOff   [0x100b3f30]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainOff::~CCinematicEventCitySquareFountainOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainOff::Start   [0x100b3f40]
// ----------------------------------------------------------------------- //
void CCinematicEventCitySquareFountainOff::Start()
{
	CCitySquareFountain::HideWater();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCitySquareFountainOff   [0x100b3f50]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCitySquareFountainOff(char *pContext, int nArgs, char **ppArgs)
{
	return new CCinematicEventCitySquareFountainOff;
}


class CCinematicEventCitySquareFountainOn : public CCinematicEvent
{
	public:

						CCinematicEventCitySquareFountainOn();
						~CCinematicEventCitySquareFountainOn();	// 0x100b4100

		virtual char*	GetName()	{return "CCinematicEventCitySquareFountainOn";}	// 0x100b40b0
		virtual void	Start();				// 0x100b4110
};

DECLARE_EVENT(CCinematicEventCitySquareFountainOn)
REGISTER_COMMAND(CCinematicEventCitySquareFountainOn, "citysquare_fountain_on")
REGISTER_EVENT(CCinematicEventCitySquareFountainOn)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainOn::CCinematicEventCitySquareFountainOn   [0x100b40c0]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainOn::CCinematicEventCitySquareFountainOn()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainOn::~CCinematicEventCitySquareFountainOn   [0x100b4100]
// ----------------------------------------------------------------------- //
CCinematicEventCitySquareFountainOn::~CCinematicEventCitySquareFountainOn()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCitySquareFountainOn::Start   [0x100b4110]
// ----------------------------------------------------------------------- //
void CCinematicEventCitySquareFountainOn::Start()
{
	CCitySquareFountain::ShowWater();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCitySquareFountainOn   [0x100b4120]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCitySquareFountainOn(char *pContext, int nArgs, char **ppArgs)
{
	return new CCinematicEventCitySquareFountainOn;
}
