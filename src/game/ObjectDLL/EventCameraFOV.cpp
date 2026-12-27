// EventCameraFOV.cpp -- the event that changes the field of view of the cinematic camera.
//
// object.lto 0x100b26d0 to 0x100b29d0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicCamera.h"
#include "CinematicEvent.h"
#include "Print.h"
#include "SaveLoad.h"
#include "Rotation.h"
#include "TextUtil.h"


class CCinematicEventCameraFOV : public CCinematicEvent
{
	public:

						CCinematicEventCameraFOV()	{}
						CCinematicEventCameraFOV(float fDegrees, float fTime);
						~CCinematicEventCameraFOV();	// 0x100b2890

		virtual char*	GetName()	{return "CCinematicEventCameraFOV";}	// 0x100b27e0
		virtual void	Start();				// 0x100b28a0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c18c0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b2980

		float		m_fFOV;		// +0x108: in radians
		float		m_fTime2;		// +0x10c: the time of the change
};

DECLARE_EVENT(CCinematicEventCameraFOV)
REGISTER_COMMAND(CCinematicEventCameraFOV, "camera_fov")
REGISTER_EVENT(CCinematicEventCameraFOV)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraFOV::CCinematicEventCameraFOV   [0x100b27f0]
// ----------------------------------------------------------------------- //
CCinematicEventCameraFOV::CCinematicEventCameraFOV(float fDegrees, float fTime)
{
	if(fDegrees < 10.0f)
		fDegrees = 10.0f;
	else if(fDegrees > 170.0f)
		fDegrees = 170.0f;
	m_fFOV = DEG_TO_RAD(fDegrees);

	if(fTime < 0.0f)
		fTime = 0.0f;
	else if(fTime > 60.0f)
		fTime = 60.0f;
	m_fTime2 = fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraFOV::~CCinematicEventCameraFOV   [0x100b2890]
// ----------------------------------------------------------------------- //
CCinematicEventCameraFOV::~CCinematicEventCameraFOV()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraFOV::Start   [0x100b28a0]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraFOV::Start()
{
	SetCinematicFOV(m_fFOV, m_fTime2);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCameraFOV   [0x100b28c0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCameraFOV(char *pContext, int nArgs, char **ppArgs)
{
	float fDegrees, fTime;
	if(!ParseUnsignedFloat(ppArgs[0], &fDegrees))
	{
		PrintAll("%s Invalid angle.", pContext);
		return 0;
	}
	if(!ParseUnsignedFloat(ppArgs[1], &fTime))
	{
		PrintAll("%s Invalid time.", pContext);
		return 0;
	}

	return new CCinematicEventCameraFOV(fDegrees, fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraFOV::Save   [0x100c18c0]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraFOV::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	SaveFloat(hWrite, m_fFOV);
	SaveFloat(hWrite, m_fTime2);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraFOV::Load   [0x100b2980]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraFOV::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_fFOV = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTime2 = g_pServerDE->ReadFromMessageFloat(hRead);
}
