// SwitchRotating.cpp -- CSwitchRotating, a switch that turns around a line.
//
// object.lto 0x100452b0 to 0x10045880.

#include "SwitchRotating.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "VecMath.h"


BEGIN_CLASS(CSwitchRotating)
	ADD_REALPROP_FLAG(switch_time, 1.0f, 0)
	ADD_REALPROP_FLAG(angle, 30.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(pivot0, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pivot1, 0.0f, 0.0f, 0.0f, 0x4000)
END_CLASS_DEFAULT_FLAGS(CSwitchRotating, CSwitch, NULL, NULL, 0)


CSwitchRotating::CSwitchRotating() : CSwitch(1)
{
	m_pAxis = new AxisRotation;
	m_fSpeed = m_fOnAngle = MATH_PI / 3.0f;
	VEC_INIT(m_vPos);
	m_fAngle = 0.0f;
}


CSwitchRotating::~CSwitchRotating()
{
	if(m_pAxis)
	{
		delete m_pAxis;
		m_pAxis = 0;
	}
}


void CSwitchRotating::PreCreate(ObjectCreate *pCreate, int nType)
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

		prop.GetFloat(&m_fOnAngle, "angle");
		if(m_fOnAngle < -720.0f)
			m_fOnAngle = -720.0f;
		if(m_fOnAngle > 720.0f)
			m_fOnAngle = 720.0f;
		m_fOnAngle = DEG_TO_RAD(m_fOnAngle);
		m_fSpeed = m_fOnAngle / fSwitchTime;

		DVector vPivot0, vPivot1;
		prop.GetVector(&vPivot0, "pivot0");
		prop.GetVector(&vPivot1, "pivot1");
		if(m_pAxis)
			m_pAxis->Setup(&vPivot0, &vPivot1);
	}
}


void CSwitchRotating::InitialUpdate(int nType)
{
	CSwitch::InitialUpdate(nType);
	if(nType != 3)
		g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
}


void CSwitchRotating::Move(float fTime)
{
	if(m_nState == SWITCH_TURNING_ON)
	{
		m_fAngle += fTime * m_fSpeed;
		LimitAngle(&m_fAngle);
		if(m_fAngle == m_fOnAngle)
			SetOn();
	}
	else if(m_nState == SWITCH_TURNING_OFF)
	{
		m_fAngle -= fTime * m_fSpeed;
		LimitAngle(&m_fAngle);
		if(m_fAngle == 0.0f)
			SetOff();
	}

	SetAngle(m_fAngle);
}


void CSwitchRotating::EndOff()
{
	SetAngle(0.0f);
}


void CSwitchRotating::LimitAngle(float *pAngle)
{
	if(m_fOnAngle < 0.0f)
	{
		if(m_fOnAngle > *pAngle)
			SetFloat(*pAngle, m_fOnAngle);
		if(*pAngle > 0.0f)
			*pAngle = 0.0f;
	}
	else
	{
		if(*pAngle < 0.0f)
			*pAngle = 0.0f;
		if(m_fOnAngle < *pAngle)
			SetFloat(*pAngle, m_fOnAngle);
	}
}


void CSwitchRotating::SetAngle(float fAngle)
{
	m_fAngle = fAngle;

	DVector vPos;
	m_pAxis->RotatePoint(&m_vPos, fAngle, &vPos);
	g_pServerDE->SetObjectPos(m_hObject, &vPos);

	Rotation rot;
	m_pAxis->GetRotation(m_fAngle, &rot);
	g_pServerDE->SetObjectRotation(m_hObject, &rot);
}


void CSwitchRotating::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CSwitch::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fOnAngle);
	SaveFloat(hWrite, m_fSpeed);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	SaveFloat(hWrite, m_fAngle);
	m_pAxis->Save(hWrite, dwParam);
}


void CSwitchRotating::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CSwitch::LoadObject(hRead, dwParam);
	m_fOnAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	m_fAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pAxis->Load(hRead, dwParam);
}
