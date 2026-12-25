// PortalBrush.cpp -- PortalBrush, a brush that can turn.
//
// object.lto 0x1004af50 to 0x1004b390.

#include "PortalBrush.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PropReader.h"
#include "SaveLoad.h"


BEGIN_CLASS(PortalBrush)
	ADD_BOOLPROP_FLAG(RotateX, 0, 0)
	ADD_REALPROP_FLAG(XRotationSpeed, 1.5707964f, 0)
	ADD_BOOLPROP_FLAG(RotateY, 0, 0)
	ADD_REALPROP_FLAG(YRotationSpeed, 1.5707964f, 0)
	ADD_BOOLPROP_FLAG(RotateZ, 0, 0)
	ADD_REALPROP_FLAG(ZRotationSpeed, 1.5707964f, 0)
END_CLASS_DEFAULT_FLAGS(PortalBrush, CBaseClass, NULL, NULL, 0)


extern DVector	g_vUnitX;				// 0x1016de38
extern DVector	g_vAxisY;				// 0x1016de28
extern DVector	g_vAxisZ;				// 0x1016de18


PortalBrush::PortalBrush(DBYTE nType) : CBaseClass(nType)
{
	m_bRotateX = false;
	m_bRotateY = false;
	m_bRotateZ = false;
	m_fSpeedX = MATH_PI / 2.0f;
	m_fSpeedY = MATH_PI / 2.0f;
	m_fSpeedZ = MATH_PI / 2.0f;
}


void PortalBrush::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1 || nType == 2)
	{
		pCreate->m_pStruct->m_ObjectType = OT_WORLDMODEL;
		*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_SOLID | FLAG_GOTHRUWORLD | FLAG_FORCECLIENTUPDATE;
		pCreate->CopyFilename();

		PropReader prop;
		prop.GetByte((DBYTE*)&m_bRotateX, "RotateX");
		prop.GetFloat(&m_fSpeedX, "XRotationSpeed");
		prop.GetByte((DBYTE*)&m_bRotateY, "RotateY");
		prop.GetFloat(&m_fSpeedY, "YRotationSpeed");
		prop.GetByte((DBYTE*)&m_bRotateZ, "RotateZ");
		prop.GetFloat(&m_fSpeedZ, "ZRotationSpeed");
	}
}


void PortalBrush::InitialUpdate(int nType)
{
	// Retail reads the flags, but it does not keep them.
	DDWORD dwFlags2 = g_pServerDE->GetObjectFlags2(m_hObject);
	dwFlags2 = 4;
	g_pServerDE->SetObjectFlags2(m_hObject, dwFlags2);

	if(m_bRotateX != true && m_bRotateY != true && m_bRotateZ != true)
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	else
	{
		DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
		g_pServerDE->SetObjectFlags(m_hObject, dwFlags | FLAG_FULLPOSITIONRES);
		SetNextUpdate(0.001f);
	}
}


void PortalBrush::Update()
{
	DVector vPos;
	DRotation rot;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectRotation(m_hObject, &rot);

	if(m_bRotateX == true)
		g_pServerDE->RotateAroundAxis(&rot, &g_vUnitX, g_pServerDE->GetFrameTime() * m_fSpeedX);
	if(m_bRotateY == true)
		g_pServerDE->RotateAroundAxis(&rot, &g_vAxisY, g_pServerDE->GetFrameTime() * m_fSpeedY);
	if(m_bRotateZ == true)
		g_pServerDE->RotateAroundAxis(&rot, &g_vAxisZ, g_pServerDE->GetFrameTime() * m_fSpeedZ);

	g_pServerDE->SetObjectRotation(m_hObject, &rot);
	SetNextUpdate(0.001f);
}


void PortalBrush::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRotateX);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRotateY);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRotateZ);
	SaveFloat(hWrite, m_fSpeedX);
	SaveFloat(hWrite, m_fSpeedY);
	SaveFloat(hWrite, m_fSpeedZ);
}


void PortalBrush::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_bRotateX = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bRotateY = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bRotateZ = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fSpeedX = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpeedY = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpeedZ = g_pServerDE->ReadFromMessageFloat(hRead);
}
