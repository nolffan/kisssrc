// CinematicPointCamera.cpp -- CCinematicPointCamera, a point of the path of a camera.
//
// object.lto 0x100c3c70 to 0x100c3f70.

#include "CinematicPointCamera.h"
#include "PropReader.h"
#include "SaveLoad.h"


BEGIN_CLASS(CCinematicPointCamera)
	ADD_REALPROP_FLAG(travel_time, 1.0f, 0)
	ADD_BOOLPROP_FLAG(make_smooth, 1, 0)
	ADD_COLORPROP_FLAG(Color, 255.0f, 255.0f, 0.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CCinematicPointCamera, CCinematicPoint, NULL, NULL, 0)


IMPLEMENT_FROMOBJECT(CCinematicPointCamera)		// 0x100c3ce0


CCinematicPointCamera::CCinematicPointCamera(DBYTE nType) : CCinematicPoint(nType)
{
	m_fTravelTime = 1.0f;
	m_bSmooth = true;
}


CCinematicPointCamera::~CCinematicPointCamera()
{
}


void CCinematicPointCamera::PreCreate(ObjectCreate *pCreate, int nType)
{
	CCinematicPoint::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader prop;
		prop.GetFloat(&m_fTravelTime, "travel_time");
		prop.GetByte((DBYTE*)&m_bSmooth, "make_smooth");
	}

	if(m_fTravelTime < 0.0f)
		m_fTravelTime = 0.0f;
	if(m_fTravelTime > 100.0f)
		m_fTravelTime = 100.0f;
}


bool CCinematicPointCamera::IsSmooth()
{
	return m_bSmooth;
}


float CCinematicPointCamera::GetTravelTime()
{
	return m_fTravelTime;
}


bool IsPathSmooth(CCinematicPath *pPath, int i)
{
	if(pPath && i >= 0 && i < pPath->GetNumPoints())
	{
		CCinematicPoint *pPoint = pPath->GetPoint(i);
		if(pPoint)
		{
			CCinematicPointCamera *pCamera = CCinematicPointCamera::FromObject(pPoint);
			if(pCamera)
				return pCamera->IsSmooth();
		}
	}
	return true;
}


float GetPathTravelTime(CCinematicPath *pPath, int i)
{
	if(pPath && i >= 0 && i < pPath->GetNumPoints())
	{
		CCinematicPoint *pPoint = pPath->GetPoint(i);
		if(pPoint)
		{
			CCinematicPointCamera *pCamera = CCinematicPointCamera::FromObject(pPoint);
			if(pCamera)
				return pCamera->GetTravelTime();
		}
	}
	return 1.0f;
}


void CCinematicPointCamera::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	SaveFloat(hWrite, m_fTravelTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSmooth);
	CCinematicPoint::SaveObject(hWrite, dwParam);
}


void CCinematicPointCamera::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_fTravelTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bSmooth = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	CCinematicPoint::LoadObject(hRead, dwParam);
}
