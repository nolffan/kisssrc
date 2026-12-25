// Attractor.cpp -- CAttractor, and COrbiter, which moves around it.
//
// object.lto 0x10066dc0 to 0x10067af0.

#include <math.h>
#include "Attractor.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "SaveLoad.h"

extern DVector	g_vAxisY;					// 0x1016de48 (name ours)

BEGIN_CLASS(CAttractor)
END_CLASS_DEFAULT(CAttractor, CBaseClass, NULL, NULL)

BEGIN_CLASS(COrbiter)
END_CLASS_DEFAULT(COrbiter, CBaseClass, NULL, NULL)

IMPLEMENT_FROMHANDLE(CAttractor)


CAttractor::CAttractor(DBYTE nType) : CBaseClass(nType)
{
	m_nMax = 0;
	m_nOrbiters = 0;
	m_pOrbiters = 0;
	m_fLastTime = g_pServerDE->GetTime();
	m_fForce = 256.0f;
	SetMax(2);
}


CAttractor::~CAttractor()		// 0x10067080
{
	m_nOrbiters = 0;
	if(m_pOrbiters)
	{
		delete[] m_pOrbiters;
		m_pOrbiters = 0;
	}
}


void CAttractor::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags = 0;
	}
}


void CAttractor::InitialUpdate(int nType)
{
	if(nType != 3)
	{
		DVector vScale;
		VEC_SET(vScale, 0.25f, 0.25f, 0.25f);
		g_pServerDE->ScaleObject(m_hObject, &vScale);
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CAttractor::Update   [0x100671d0]
//
//	PURPOSE:	Moves each object with a force to this one.
// ----------------------------------------------------------------------- //

void CAttractor::Update()
{
	float fTime = g_pServerDE->GetTime();
	float fLast = m_fLastTime;
	m_fLastTime = fTime;

	DVector vCenter;
	g_pServerDE->GetObjectPos(m_hObject, &vCenter);

	for(int i=0; i < m_nOrbiters; i++)
	{
		COrbiter *pOrbiter = m_pOrbiters[i];
		DVector vPos, vDir, vAdd;

		VEC_ADD(vPos, pOrbiter->m_vOffset, vCenter);
		VEC_SUB(vDir, vCenter, vPos);
		float fDist = VEC_MAG(vDir);
		float fScale = 1.0f / fDist;
		VEC_MULSCALAR(vDir, vDir, fScale);
		float fForce = m_fForce / (fDist * fDist);
		float fStep = pOrbiter->m_fRate * (fTime - fLast);
		fForce *= fStep;
		VEC_MULSCALAR(vAdd, vDir, fForce);
		VEC_ADD(pOrbiter->m_vVel, pOrbiter->m_vVel, vAdd);
		VEC_MULSCALAR(vAdd, pOrbiter->m_vVel, fStep);
		VEC_ADD(vPos, vAdd, vPos);
		g_pServerDE->MoveObject(pOrbiter->m_hObject, &vPos);
		VEC_SUB(pOrbiter->m_vOffset, vPos, vCenter);
	}

	RemoveOrbiters();
	if(!m_nOrbiters)
		g_pServerDE->RemoveObject(m_hObject);
	else
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CAttractor::Add   [0x10067410]
//
//	PURPOSE:	Adds an object, and gives it the speed of an orbit.
// ----------------------------------------------------------------------- //

void CAttractor::Add(HOBJECT hObject, float fRate)
{
	COrbiter *pOrbiter = COrbiter::FromHandle(hObject);
	if(!hObject || m_nOrbiters >= m_nMax)
		return;

	m_pOrbiters[m_nOrbiters] = pOrbiter;
	m_nOrbiters++;
	pOrbiter->m_fRate = fRate;

	DVector vCenter, vPos, vDir, vVel;
	g_pServerDE->GetObjectPos(m_hObject, &vCenter);
	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_SUB(vDir, vCenter, vPos);
	float fDist = VEC_MAG(vDir);
	float fScale = 1.0f / fDist;
	VEC_MULSCALAR(vDir, vDir, fScale);
	float fSpeed = (float)sqrt(m_fForce / fDist) * Random(0.75f, 1.25f);

	if(vDir.y > 0.99f)
	{
		VEC_SET(vVel, 1.0f, 0.0f, 0.0f);
	}
	else
	{
		DRotation rRot, rNew;
		DVector vUp, vRight;

		vVel.x = vDir.z;
		vVel.y = 0.0f;
		vVel.z = -vDir.x;
		g_pServerDE->AlignRotation(&rRot, &vVel, &g_vAxisY);
		RandomizeRotation(&rRot, &rNew, 90.0f);
		g_pServerDE->GetRotationVectors(&rNew, &vUp, &vRight, &vVel);
	}

	VEC_MULSCALAR(pOrbiter->m_vVel, vVel, fSpeed);
	pOrbiter->m_hAttractor = m_hObject;
	VEC_SUB(pOrbiter->m_vOffset, vPos, vCenter);
}


void CAttractor::RemoveOrbiters()
{
	for(int i=0; i < m_nOrbiters; i++)
	{
		COrbiter *pOrbiter = m_pOrbiters[i];
		if(pOrbiter->m_bDone == true)
		{
			g_pServerDE->RemoveObject(pOrbiter->m_hObject);
			if(i >= 0 && i < m_nOrbiters)
			{
				m_pOrbiters[i] = m_pOrbiters[m_nOrbiters-1];
				m_nOrbiters--;
			}
			i--;
		}
	}
}


void CAttractor::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
	SaveFloat(hWrite, m_fForce);
	SaveFloat(hWrite, m_fLastTime);
}


void CAttractor::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	LoadRef(hRead, &m_hOwner);
	m_fForce = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLastTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


IMPLEMENT_FROMHANDLE(COrbiter)


COrbiter::COrbiter(DBYTE nType) : CBaseClass(nType), m_hAttractor(0)
{
	m_bDone = false;
}


COrbiter::~COrbiter()		// 0x10067840
{
}


void COrbiter::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags = FLAG_FORCECLIENTUPDATE;
	}
}


void COrbiter::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		DVector vScale;
		VEC_SET(vScale, 0.25f, 0.25f, 0.25f);
		g_pServerDE->ScaleObject(m_hObject, &vScale);
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	}
}


void COrbiter::Update()
{
	if(m_bLoaded == true)
	{
		CAttractor *pAttractor = CAttractor::FromHandle(m_hAttractor);
		if(pAttractor)
			pAttractor->Add(m_hObject, m_fRate);
		m_bLoaded = false;
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


void COrbiter::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hAttractor);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vVel);
	SaveFloat(hWrite, m_fRate);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vOffset);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDone);
}


void COrbiter::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	HOBJECT hObject;

	CBaseClass::LoadObject(hRead, dwParam);
	m_bLoaded = true;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hAttractor = hObject;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hOwner.Set(hObject);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vVel);
	m_fRate = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vOffset);
	LoadBool(hRead, &m_bDone);
}
