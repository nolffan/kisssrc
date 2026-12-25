// TrapSwinging.cpp -- CTrapSwinging, a trap that swings.
//
// object.lto 0x1004d930 to 0x1004df90.

#include <math.h>
#include "TrapSwinging.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "VectorNorm.h"


BEGIN_CLASS(CTrapSwinging)
	ADD_VECTORPROP_VAL_FLAG(pivot_point, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(swing_bottom, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(swing_end, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(period, 2.0f, 0)
END_CLASS_DEFAULT_FLAGS(CTrapSwinging, CTrap, NULL, NULL, 0)


extern DVector	g_vDown;				// 0x1016de08


CTrapSwinging::CTrapSwinging(DBYTE nType) : CTrap(nType)
{
}


CTrapSwinging::~CTrapSwinging()
{
}


void CTrapSwinging::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1 || nType == 2)
	{
		pCreate->m_pStruct->m_ObjectType = OT_WORLDMODEL;
		pCreate->CopyFilename();
		pCreate->SetSkinName("");
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_FULLPOSITIONRES | FLAG_BOXPHYSICS | FLAG_TOUCH_NOTIFY | FLAG_GOTHRUWORLD;

		PropReader prop;
		prop.GetVector(&m_vPivot, "pivot_point");
		prop.GetVector(&m_vBottom, "swing_bottom");
		prop.GetVector(&m_vEnd, "swing_end");
		prop.GetFloat(&m_fPeriod, "period");
	}
}


void CTrapSwinging::InitialUpdate(int nType)
{
	if(m_fPeriod < 1.0f)
		m_fPeriod = 1.0f;
	if(m_fPeriod > 100.0f)
		m_fPeriod = 100.0f;

	// The bottom is below the pivot.
	m_vBottom.x = m_vPivot.x;
	m_vBottom.z = m_vPivot.z;
	if(m_vPivot.y - 1.0f < m_vBottom.y)
	{
		PrintAll("CTrapSwinging: object %s has invalid pivot_point/swing_bottom.", GetNameOf(m_hObject));
		return;
	}

	DVector vDir;
	VEC_SUB(vDir, m_vEnd, m_vPivot);
	Normalize(&vDir);
	CrossVec(&m_vAxis, &vDir, &g_vDown);
	Normalize(&m_vAxis);

	m_fLength = m_vPivot.y - m_vBottom.y;
	m_vSide.x = -m_vAxis.z;
	m_vSide.y = 0.0f;
	m_vSide.z = m_vAxis.x;
	m_fMaxAngle = (float)acos(((Vector3*)&g_vDown)->DotPtr(&vDir));
	m_bOn = true;
	SetNextUpdate(0.001f);
}


void CTrapSwinging::Update()
{
	if(!m_bOn)
		return;

	static float s_fStartTime = g_pServerDE->GetTime();		// 0x101547a0

	float fAngle = (float)sin((g_pServerDE->GetTime() - s_fStartTime) / m_fPeriod * MATH_CIRCLE) * m_fMaxAngle;
	Rotation rot(&m_vAxis, fAngle);
	g_pServerDE->SetObjectRotation(m_hObject, &rot);

	float fCos = (float)cos(fAngle);
	float fSin = -(float)sin(fAngle);
	DVector vDir, vPos;
	vDir.x = g_vDown.x * fCos + m_vSide.x * fSin;
	vDir.y = g_vDown.y * fCos + m_vSide.y * fSin;
	vDir.z = g_vDown.z * fCos + m_vSide.z * fSin;
	VEC_ADDSCALED(vPos, m_vPivot, vDir, m_fLength);
	g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);
	SetNextUpdate(0.001f);
}


void CTrapSwinging::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTrap::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPivot);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vBottom);
	SaveFloat(hWrite, m_fPeriod);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAxis);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSide);
	SaveFloat(hWrite, m_fMaxAngle);
	SaveFloat(hWrite, m_fLength);
}


void CTrapSwinging::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTrap::LoadObject(hRead, dwParam);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPivot);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vBottom);
	m_fPeriod = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAxis);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSide);
	m_fMaxAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLength = g_pServerDE->ReadFromMessageFloat(hRead);
}
