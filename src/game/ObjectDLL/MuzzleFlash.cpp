// MuzzleFlash.cpp -- CMuzzleFlash, the flash and the light of a gun of a monster.
//
// object.lto 0x100942d0 to 0x10094830.

#include "MuzzleFlash.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "SaveLoad.h"

BEGIN_CLASS(CMuzzleFlash)
END_CLASS_DEFAULT(CMuzzleFlash, CBaseClass, NULL, NULL)


CMuzzleFlash::CMuzzleFlash(DBYTE nType) : CBaseClass(nType)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMuzzleFlash::PreCreate   [0x10094360]
// ----------------------------------------------------------------------- //

void CMuzzleFlash::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename("Models/Creatures/BusterFlash.abc");
		pCreate->SetSkinName("Skins/Creatures/BusterFlash.dtx");
		*pCreate->m_pFlags = 0x4201;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMuzzleFlash::InitialUpdate   [0x10094420]
// ----------------------------------------------------------------------- //

void CMuzzleFlash::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		m_fStartTime = g_pServerDE->GetTime();
		m_fAngle = 0.0f;
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

		DVector vScale;
		VEC_SET(vScale, 1.5f, 1.5f, 1.5f);
		g_pServerDE->ScaleObject(m_hObject, &vScale);
		g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 0.75f);

		ObjectCreateStruct create;
		INIT_OBJECTCREATESTRUCT(create);
		create.m_ObjectType = OT_LIGHT;
		create.m_Flags = 0x1000059;
		g_pServerDE->GetObjectPos(m_hObject, &create.m_Pos);
		HCLASS hClass = g_pServerDE->GetClass("BaseClass");
		LPBASECLASS pLight = g_pServerDE->CreateObject(hClass, &create);
		if(pLight)
		{
			m_hLight = pLight->m_hObject;
			g_pServerDE->SetLightColor(m_hLight, 1.0f, 0.75f, 0.0f);
			g_pServerDE->SetLightRadius(m_hLight, 96.0f);
			g_pServerDE->SetNextUpdate(m_hLight, 0.0f);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMuzzleFlash::Update   [0x100945d0]
// ----------------------------------------------------------------------- //

void CMuzzleFlash::Update()
{
	float fTime = g_pServerDE->GetTime();
	float fDiff = fTime - m_fStartTime;
	if(fDiff > 0.25f)
	{
		g_pServerDE->RemoveObject(m_hObject);
		if(m_hLight)
			g_pServerDE->RemoveObject(m_hLight);
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
		return;
	}

	float fScale, fAlpha;
	if(fDiff < 0.15f)
	{
		fScale = 4.0f;
		fAlpha = 0.75f;
	}
	else
	{
		fAlpha = (fTime - (m_fStartTime + 0.15f)) * (1.0f/0.15f);
		fScale = 4.0f - fAlpha * 3.5f;
		fAlpha *= 0.75f;
	}

	DVector vPos, vScale;
	DRotation rRot;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->SetObjectPos(m_hLight, &vPos);
	VEC_SET(vScale, fScale, fScale, fScale);
	g_pServerDE->ScaleObject(m_hObject, &vScale);
	g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, fAlpha);
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	m_fAngle = Random(0.0f, MATH_CIRCLE);
	g_pServerDE->RotateAroundAxis(&rRot, &m_vAxis, m_fAngle);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CMuzzleFlash::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fStartTime);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAxis);
	SaveFloat(hWrite, m_fAngle);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hLight);
}


void CMuzzleFlash::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_fStartTime = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAxis);
	m_fAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hLight);
}
