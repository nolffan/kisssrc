// FerrisWheel.cpp -- CFerrisWheel, a wheel that turns.
//
// object.lto 0x10043c40 to 0x10044120.

#include "FerrisWheel.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "StrCopy.h"


BEGIN_CLASS(CFerrisWheel)
	ADD_REALPROP_FLAG(degrees_per_sec, 30.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(pivot0, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pivot1, 0.0f, 0.0f, 0.0f, 0x4000)
END_CLASS_DEFAULT_FLAGS(CFerrisWheel, CBaseClass, NULL, NULL, 0)


#define MAX_WHEEL_FRAME_TIME	0.2f


CFerrisWheel::CFerrisWheel() : CBaseClass(OT_WORLDMODEL)
{
	m_pAxis = new AxisRotation;
	m_fSpeed = MATH_PI / 6.0f;
	m_fAngle = 0.0f;
}


CFerrisWheel::~CFerrisWheel()
{
	if(m_pAxis)
	{
		delete m_pAxis;
		m_pAxis = 0;
	}
}


void CFerrisWheel::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader prop;
		prop.GetFloat(&m_fSpeed, "degrees_per_sec");
		if(m_fSpeed < 0.001f)
			m_fSpeed = 0.001f;
		if(m_fSpeed > 100.0f)
			m_fSpeed = 100.0f;
		m_fSpeed = DEG_TO_RAD(m_fSpeed);

		DVector vPivot0, vPivot1;
		prop.GetVector(&vPivot0, "pivot0");
		prop.GetVector(&vPivot1, "pivot1");
		if(m_pAxis)
		{
			m_pAxis->Setup(&vPivot0, &vPivot1);
			*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_FULLPOSITIONRES | FLAG_BOXPHYSICS | FLAG_GOTHRUWORLD;
			*pCreate->m_pFlags &= ~FLAG_SOLID;
			CopyPathName(pCreate->m_pFilename, pCreate->m_pName);
			pCreate->SetSkinName("");
		}
	}
}


void CFerrisWheel::InitialUpdate(int nType)
{
	SetNextUpdate(0.001f);
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
}


// Gives an angle from 0 to a full circle.
inline float WrapAngle(float fAngle)
{
	fAngle -= (float)(floor(fAngle * (1.0f / MATH_CIRCLE)) * MATH_CIRCLE);
	return fAngle;
}


void CFerrisWheel::Update()
{
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_WHEEL_FRAME_TIME)
		fTime = MAX_WHEEL_FRAME_TIME;

	m_fAngle += fTime * m_fSpeed;
	m_fAngle = WrapAngle(m_fAngle);
	SetAngle(m_fAngle);
	SetNextUpdate(0.001f);
}


void CFerrisWheel::SetAngle(float fAngle)
{
	m_fAngle = fAngle;

	DVector vPos;
	m_pAxis->RotatePoint(&m_vPos, fAngle, &vPos);
	g_pServerDE->SetObjectPos(m_hObject, &vPos);

	Rotation rot;
	m_pAxis->GetRotation(m_fAngle, &rot);
	g_pServerDE->SetObjectRotation(m_hObject, &rot);
}


void CFerrisWheel::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fSpeed);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	SaveFloat(hWrite, m_fAngle);
	m_pAxis->Save(hWrite, dwParam);
}


void CFerrisWheel::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	m_fAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pAxis->Load(hRead, dwParam);
}
