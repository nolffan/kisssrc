// SwitchSlide.cpp -- CSwitchSlide, a switch that moves along a line.
//
// object.lto 0x10045990 to 0x10045e90.

#include "SwitchSlide.h"
#include "PropReader.h"
#include "SaveLoad.h"
#include "VecMath.h"


BEGIN_CLASS(CSwitchSlide)
	ADD_REALPROP_FLAG(switch_time, 1.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(destination, 0.0f, 0.0f, 0.0f, 0x4000)
END_CLASS_DEFAULT_FLAGS(CSwitchSlide, CSwitch, NULL, NULL, 0)


CSwitchSlide::CSwitchSlide() : CSwitch(1)
{
	m_fOnDist = 0.0f;
	m_fSpeed = 1.0f;
	m_fDist = 0.0f;
}


CSwitchSlide::~CSwitchSlide()
{
}


void CSwitchSlide::PreCreate(ObjectCreate *pCreate, int nType)
{
	CSwitch::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		PropReader prop;

		float fSwitchTime;
		prop.GetFloat(&fSwitchTime, "switch_time");
		if(fSwitchTime < 0.001f)
			fSwitchTime = 0.001f;
		else if(fSwitchTime > 100.0f)
			fSwitchTime = 100.0f;

		DVector vPos, vDest;
		prop.GetVector(&vDest, "destination");
		prop.GetVector(&vPos, "Pos");
		m_vDir = vDest - vPos;
		m_fOnDist = NormalizeVector(m_vDir);
		m_fSpeed = m_fOnDist / fSwitchTime;
	}
}


void CSwitchSlide::InitialUpdate(int nType)
{
	CSwitch::InitialUpdate(nType);
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
}


void CSwitchSlide::Move(float fTime)
{
	if(m_nState == SWITCH_TURNING_ON)
	{
		m_fDist += fTime * m_fSpeed;
		if(m_fDist < 0.0f)
			m_fDist = 0.0f;
		if(m_fOnDist < m_fDist)
			SetFloat(m_fDist, m_fOnDist);
		if(m_fDist == m_fOnDist)
			SetOn();
	}
	else if(m_nState == SWITCH_TURNING_OFF)
	{
		m_fDist -= fTime * m_fSpeed;
		if(m_fDist < 0.0f)
			m_fDist = 0.0f;
		if(m_fOnDist < m_fDist)
			SetFloat(m_fDist, m_fOnDist);
		if(m_fDist == 0.0f)
			SetOff();
	}

	SetDist(m_fDist);
}


void CSwitchSlide::EndOff()
{
	SetDist(0.0f);
}


void CSwitchSlide::SetDist(float fDist)
{
	m_fDist = fDist;

	DVector vPos;
	vPos.x = fDist * m_vDir.x + m_vPos.x;
	vPos.y = fDist * m_vDir.y + m_vPos.y;
	vPos.z = fDist * m_vDir.z + m_vPos.z;
	g_pServerDE->SetObjectPos(m_hObject, &vPos);
}


void CSwitchSlide::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CSwitch::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	SaveFloat(hWrite, m_fOnDist);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fDist);
}


void CSwitchSlide::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CSwitch::LoadObject(hRead, dwParam);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	m_fOnDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDist = g_pServerDE->ReadFromMessageFloat(hRead);
}
