// EventCameraPos.cpp -- the events that move the cinematic camera to a point, and give the camera back.
//
// object.lto 0x100b29d0 to 0x100b2f50. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicCamera.h"
#include "CinematicEvent.h"
#include "CinematicPoint.h"
#include "Print.h"
#include "TextUtil.h"


class CCinematicEventCameraPos : public CCinematicEvent
{
	public:

						CCinematicEventCameraPos()	{}
						CCinematicEventCameraPos(char *pPath, int nPoint);
						~CCinematicEventCameraPos();	// 0x100b2b60

		virtual char*	GetName()	{return "CCinematicEventCameraPos";}	// 0x100b2af0
		virtual void	Start();				// 0x100b2b70
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b2cd0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b2d10

		FixedString<16>		m_Path;		// +0x108
		int		m_nPoint;		// +0x118
};

DECLARE_EVENT(CCinematicEventCameraPos)
REGISTER_COMMAND_TYPE(CCinematicEventCameraPos, "camera_pos", SCRIPTCMD_CAMERA)
REGISTER_EVENT(CCinematicEventCameraPos)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPos::CCinematicEventCameraPos   [0x100b2b00]
// ----------------------------------------------------------------------- //
CCinematicEventCameraPos::CCinematicEventCameraPos(char *pPath, int nPoint)
{
	m_Path.Set(pPath);
	m_nPoint = nPoint;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPos::~CCinematicEventCameraPos   [0x100b2b60]
// ----------------------------------------------------------------------- //
CCinematicEventCameraPos::~CCinematicEventCameraPos()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPos::Start   [0x100b2b70]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPos::Start()
{
	StopCameraPath();

	CCinematicPoint *pPoint = FindCinematicPoint(m_Path, m_nPoint);
	if(!pPoint)
	{
		PrintAll("%s Could not find point \"%s:%d\"", m_Context.m_Text, m_Path.m_Text, m_nPoint);
		return;
	}

	DVector vPos = *pPoint->GetPos();
	DRotation rRot = *pPoint->GetRotation();
	SetCinematicCamera(&vPos, &rRot);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCameraPos   [0x100b2c10]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCameraPos(char *pContext, int nArgs, char **ppArgs)
{
	int nPoint;

	if(nArgs != 2)
	{
		ConsolePrintf("%s Wrong number of arguments.", pContext);
		return 0;
	}
	if(!ParseInt(ppArgs[1], &nPoint))
	{
		ConsolePrintf("%s Invalid sequence number \"%s\"", pContext, ppArgs[1]);
		return 0;
	}

	return new CCinematicEventCameraPos(ppArgs[0], nPoint);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPos::Save   [0x100b2cd0]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPos::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Path);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPos::Load   [0x100b2d10]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPos::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Path.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
}


class CCinematicEventCameraReset : public CCinematicEvent
{
	public:

						CCinematicEventCameraReset();
						~CCinematicEventCameraReset();	// 0x100b2ec0

		virtual char*	GetName()	{return "CCinematicEventCameraReset";}	// 0x100b2e70
		virtual void	Start();				// 0x100b2ed0
};

DECLARE_EVENT(CCinematicEventCameraReset)
REGISTER_COMMAND(CCinematicEventCameraReset, "camera_reset")
REGISTER_EVENT(CCinematicEventCameraReset)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraReset::CCinematicEventCameraReset   [0x100b2e80]
// ----------------------------------------------------------------------- //
CCinematicEventCameraReset::CCinematicEventCameraReset()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraReset::~CCinematicEventCameraReset   [0x100b2ec0]
// ----------------------------------------------------------------------- //
CCinematicEventCameraReset::~CCinematicEventCameraReset()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraReset::Start   [0x100b2ed0]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraReset::Start()
{
	StopCameraPath();
	ReleaseCinematicCamera();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCameraReset   [0x100b2ee0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCameraReset(char *pContext, int nArgs, char **ppArgs)
{
	return new CCinematicEventCameraReset;
}
