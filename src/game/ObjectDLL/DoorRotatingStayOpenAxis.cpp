// DoorRotatingStayOpenAxis.cpp -- CDoorRotatingStayOpenAxis, a door that turns around a line and stays open.
//
// object.lto 0x1002b2a0 to 0x1002b6e0.

#include "DoorRotatingStayOpenAxis.h"
#include "PropReader.h"
#include "Rotation.h"


BEGIN_CLASS(CDoorRotatingStayOpenAxis)
	ADD_VECTORPROP_VAL_FLAG(pivot0, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pivot1, 0.0f, 0.0f, 0.0f, 0x4000)
END_CLASS_DEFAULT_FLAGS(CDoorRotatingStayOpenAxis, CDoorRotatingStayOpen, NULL, NULL, 0)


CDoorRotatingStayOpenAxis::CDoorRotatingStayOpenAxis()
{
	m_pAxis = new AxisRotation;
}


CDoorRotatingStayOpenAxis::~CDoorRotatingStayOpenAxis()
{
	if(m_pAxis)
	{
		delete m_pAxis;
		m_pAxis = 0;
	}
}


void CDoorRotatingStayOpenAxis::PreCreate(ObjectCreate *pCreate, int nType)
{
	CDoorRotatingStayOpen::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader prop;
		DVector vPivot0, vPivot1;

		prop.GetVector(&vPivot0, "pivot0");
		prop.GetVector(&vPivot1, "pivot1");
		if(m_pAxis)
			m_pAxis->Setup(&vPivot0, &vPivot1);
	}
}


void CDoorRotatingStayOpenAxis::InitialUpdate(int nType)
{
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	CDoorRotatingStayOpen::InitialUpdate(nType);
}


void CDoorRotatingStayOpenAxis::SetAngle(float fAngle)
{
	if(m_pAxis)
	{
		DVector vPos;
		m_pAxis->RotatePoint(&m_vPos, fAngle, &vPos);
		g_pServerDE->SetObjectPos(m_hObject, &vPos);

		Rotation rot;
		m_pAxis->GetRotation(fAngle, &rot);
		g_pServerDE->SetObjectRotation(m_hObject, &rot);
	}
}


void CDoorRotatingStayOpenAxis::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CDoorRotatingStayOpen::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	m_pAxis->Save(hWrite, dwParam);
}


void CDoorRotatingStayOpenAxis::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CDoorRotatingStayOpen::LoadObject(hRead, dwParam);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	m_pAxis->Load(hRead, dwParam);
}
