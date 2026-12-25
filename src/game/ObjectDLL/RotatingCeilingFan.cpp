// RotatingCeilingFan.cpp -- CRotatingCeilingFan, a fan on a ceiling.
//
// object.lto 0x1004b630 to 0x1004bba0.

#include "RotatingCeilingFan.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "VecMath.h"


BEGIN_CLASS(CRotatingCeilingFan)
	ADD_REALPROP_FLAG(rotation_rate, 90.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(second_rotate_point, 0.0f, 0.0f, 0.0f, 0x4000)
END_CLASS_DEFAULT_FLAGS(CRotatingCeilingFan, CRotatingObject, NULL, NULL, 0)


#define MAX_FAN_FRAME_TIME	0.2f


CRotatingCeilingFan::CRotatingCeilingFan() : CRotatingObject(OT_WORLDMODEL)
{
	m_fSpeed = MATH_PI;
	m_fAngle = 0.0f;
	m_pAxis = new AxisRotation;
}


CRotatingCeilingFan::~CRotatingCeilingFan()
{
	if(m_pAxis)
	{
		delete m_pAxis;
		m_pAxis = 0;
	}
}


inline float PointDistance(DVector &v1, DVector &v2)
{
	DVector vDiff;
	VEC_SUB(vDiff, v1, v2);
	return VectorLength(vDiff);
}


void CRotatingCeilingFan::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_BOXPHYSICS | FLAG_GOTHRUWORLD;
		*pCreate->m_pFlags &= ~FLAG_SOLID;

		PropReader prop;
		prop.GetVector(&m_vPoint1, "Pos");
		prop.GetFloat(&m_fSpeed, "rotation_rate");

		// Without a second point, the fan turns around the vertical line.
		if(!prop.GetVector(&m_vPoint2, "second_rotate_point") || PointDistance(m_vPoint2, g_vZero) == 0.0f)
		{
			m_vPoint2 = m_vPoint1;
			m_vPoint2.y -= 1.0f;
		}
		m_pAxis->Setup(&m_vPoint1, &m_vPoint2);

		pCreate->CopyFilename();
		pCreate->SetSkinName("");

		if(m_fSpeed < -3600.0f)
			m_fSpeed = -3600.0f;
		if(m_fSpeed > 3600.0f)
			m_fSpeed = 3600.0f;
		m_fSpeed = DEG_TO_RAD(m_fSpeed);
	}
}


void CRotatingCeilingFan::InitialUpdate(int nType)
{
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	SetNextUpdate(0.001f);
	g_pPhysicsLT->SetClipToFlags(m_hObject, 0);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0);
}


void CRotatingCeilingFan::Update()
{
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_FAN_FRAME_TIME)
		fTime = MAX_FAN_FRAME_TIME;

	m_fAngle += fTime * m_fSpeed;
	m_fAngle = GetWrappedAngle(m_fAngle);

	DVector vPos;
	m_pAxis->RotatePoint(&m_vPos, m_fAngle, &vPos);
	g_pServerDE->SetObjectPos(m_hObject, &vPos);

	Rotation rot;
	m_pAxis->GetRotation(m_fAngle, &rot);
	g_pServerDE->SetObjectRotation(m_hObject, &rot);
	SetNextUpdate(0.001f);
}


void CRotatingCeilingFan::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CRotatingObject::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fAngle);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPoint1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPoint2);
	m_pAxis->Save(hWrite, dwParam);
}


void CRotatingCeilingFan::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CRotatingObject::LoadObject(hRead, dwParam);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPoint1);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPoint2);
	m_pAxis->Load(hRead, dwParam);
}
