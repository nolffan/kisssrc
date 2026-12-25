// EventCameraPath.cpp -- the event that moves the cinematic camera on a path.
//
// object.lto 0x100b2f50 to 0x100b3a50. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CameraCurve.h"
#include "CinematicCamera.h"
#include "CinematicEvent.h"
#include "CinematicPath.h"
#include "CinematicPoint.h"
#include "CinematicPointCamera.h"
#include "Print.h"
#include "SaveLoad.h"
#include "Rotation.h"

class CCinematicEventCameraPath;
static CCinematicEventCameraPath	*s_pCameraPath;		// 0x1015978c: the event that moves the camera


class CCinematicEventCameraPath : public CCinematicEvent
{
	public:

						CCinematicEventCameraPath()	{}
						CCinematicEventCameraPath(char *pPath);

		virtual char*	GetName()	{return "CCinematicEventCameraPath";}	// 0x100b3080
		virtual void	Start();				// 0x100b31b0
		virtual void	Update(float fTime);	// 0x100b3230
		virtual bool	IsDone();				// 0x100b3390
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b38d0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b3980

						~CCinematicEventCameraPath();	// 0x100b3120

		void			SetPoint(int nPoint);		// 0x100b3830
		// Moves from the point nPoint-1 to the point nPoint.
		void			StartSegment(int nPoint);	// 0x100b3440

		FixedString<16>		m_Path;		// +0x108
		bool		m_bDone;		// +0x118
		CCinematicPath		*m_pPath;		// +0x11c
		int		m_nPoint;		// +0x120: the point at the end of the segment
		CameraCurve		m_Curve;		// +0x124
		float		m_fSegmentTime;		// +0x190
		float		m_fSegmentEnd;		// +0x194
};

DECLARE_EVENT(CCinematicEventCameraPath)
REGISTER_COMMAND_TYPE(CCinematicEventCameraPath, "camera_path", SCRIPTCMD_CAMERA)
REGISTER_EVENT(CCinematicEventCameraPath)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::CCinematicEventCameraPath   [0x100b3090]
// ----------------------------------------------------------------------- //
CCinematicEventCameraPath::CCinematicEventCameraPath(char *pPath)
{
	m_Path.Set(pPath);
	m_pPath = 0;
	m_bDone = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::Start   [0x100b31b0]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPath::Start()
{
	StopCameraPath();
	s_pCameraPath = this;
	m_bDone = true;

	m_pPath = CCinematicPath::Find(m_Path);
	if(!m_pPath)
	{
		PrintAll("%s Could not find path with name \"%s\"", m_Context.m_Text, m_Path.m_Text);
		return;
	}

	SetPoint(0);
	if(m_pPath->GetNumPoints() < 2)
	{
		m_bDone = true;
		return;
	}
	StartSegment(1);
	m_bDone = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::Update   [0x100b3230]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPath::Update(float fTime)
{
	if(!m_pPath || m_bDone == true)
		return;

	while(fTime + m_fSegmentTime >= m_fSegmentEnd)
	{
		SetPoint(m_nPoint);
		int nPoint = m_nPoint;
		if(nPoint >= m_pPath->GetNumPoints()-1)
		{
			m_bDone = true;
			return;
		}
		fTime = fTime + m_fSegmentTime - m_fSegmentEnd;
		StartSegment(nPoint+1);
	}

	fTime += m_fSegmentTime;
	m_fSegmentTime = fTime;

	DVector vPos;
	m_Curve.GetPos(fTime, &vPos);
	float fYaw = m_Curve.GetYaw(m_fSegmentTime);
	float fPitch = m_Curve.GetPitch(m_fSegmentTime);

	float fYaw2, fPitch2;
	Rotation rRot;

	rRot.SetEuler(fYaw, fPitch, 0.0f);
	rRot.GetYawPitch(&fPitch2, &fYaw2);
	SetCinematicCamera(&vPos, &rRot);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::IsDone   [0x100b3390]
// ----------------------------------------------------------------------- //
bool CCinematicEventCameraPath::IsDone()
{
	if(m_bDone == true && s_pCameraPath == this)
		s_pCameraPath = 0;
	return m_bDone;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::StartSegment   [0x100b3440]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPath::StartSegment(int nPoint)
{
	m_bDone = true;
	if(!m_pPath || nPoint < 1 || nPoint > m_pPath->GetNumPoints())
		return;

	m_bDone = false;
	m_fSegmentTime = 0.0f;

	CameraPlace from, to, next;
	CCinematicPoint *pFrom = m_pPath->GetPoint(nPoint-1);
	CCinematicPoint *pTo = m_pPath->GetPoint(nPoint);
	bool bSmoothFrom = IsPathSmooth(m_pPath, nPoint-1);
	bool bSmoothTo = IsPathSmooth(m_pPath, nPoint);

	if(nPoint != 1 && bSmoothFrom)
	{
		// The curve continues.
		m_fSegmentEnd = GetPathTravelTime(m_pPath, nPoint);
		if(bSmoothTo && nPoint != m_pPath->GetNumPoints()-1)
		{
			CCinematicPoint *pNext = m_pPath->GetPoint(nPoint+1);
			next.m_vPos = *pNext->GetPos();
			next.m_rRot = *pNext->GetRotation();
			float fNextTime = GetPathTravelTime(m_pPath, nPoint+1);
			m_Curve.Next(fNextTime, &next);
			m_nPoint = nPoint;
		}
		else
		{
			m_Curve.NextLast();
			m_fSegmentEnd = GetPathTravelTime(m_pPath, nPoint);
			m_nPoint = nPoint;
		}
	}
	else
	{
		m_fSegmentEnd = GetPathTravelTime(m_pPath, nPoint);
		if(bSmoothTo && nPoint != m_pPath->GetNumPoints()-1)
		{
			from.m_vPos = *pFrom->GetPos();
			from.m_rRot = *pFrom->GetRotation();
			to.m_vPos = *pTo->GetPos();
			to.m_rRot = *pTo->GetRotation();
			CCinematicPoint *pNext = m_pPath->GetPoint(nPoint+1);
			next.m_vPos = *pNext->GetPos();
			next.m_rRot = *pNext->GetRotation();
			float fNextTime = GetPathTravelTime(m_pPath, nPoint+1);
			m_Curve.Start(&from, m_fSegmentEnd, &to, fNextTime, &next);
			m_nPoint = nPoint;
		}
		else
		{
			from.m_vPos = *pFrom->GetPos();
			from.m_rRot = *pFrom->GetRotation();
			to.m_vPos = *pTo->GetPos();
			to.m_rRot = *pTo->GetRotation();
			m_Curve.StartLine(&from, m_fSegmentEnd, &to);
			m_nPoint = nPoint;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::SetPoint   [0x100b3830]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPath::SetPoint(int nPoint)
{
	if(!m_pPath || nPoint < 0 || nPoint >= m_pPath->GetNumPoints())
		return;

	CCinematicPoint *pPoint = m_pPath->GetPoint(nPoint);
	if(pPoint)
	{
		DVector vPos;
		DRotation rRot;
		ROT_INIT(rRot);
		g_pServerDE->GetObjectPos(pPoint->m_hObject, &vPos);
		g_pServerDE->GetObjectRotation(pPoint->m_hObject, &rRot);
		SetCinematicCamera(&vPos, &rRot);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::~CCinematicEventCameraPath   [0x100b3120]
// ----------------------------------------------------------------------- //
CCinematicEventCameraPath::~CCinematicEventCameraPath()
{
	if(s_pCameraPath == this)
		s_pCameraPath = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	StopCameraPath   [0x100b3190]
// ----------------------------------------------------------------------- //
void StopCameraPath()
{
	if(s_pCameraPath)
	{
		s_pCameraPath->m_bDone = true;
		s_pCameraPath = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCameraPath   [0x100b33c0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCameraPath(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s wrong number of arguments.", pContext);
		return 0;
	}

	return new CCinematicEventCameraPath(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::Save   [0x100b38d0]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPath::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Path);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDone);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
	SaveFloat(hWrite, m_fSegmentTime);
	SaveFloat(hWrite, m_fSegmentEnd);
	m_Curve.Save(hWrite);
	bool bMoves = false;
	if(s_pCameraPath == this)
		bMoves = true;
	g_pServerDE->WriteToMessageByte(hWrite, bMoves);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCameraPath::Load   [0x100b3980]
// ----------------------------------------------------------------------- //
void CCinematicEventCameraPath::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Path.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bDone = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fSegmentTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSegmentEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Curve.Load(hRead);
	if(g_pServerDE->ReadFromMessageByte(hRead) == true)
		s_pCameraPath = this;
}
