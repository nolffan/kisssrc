// GroundPound.cpp -- CGroundPound, the wave in the ground that CStrongman makes.
//
// object.lto 0x1008ac70 to 0x1008bb60.

#include <math.h>
#include "BossCommon.h"
#include "CharMgr.h"
#include "GroundPound.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "SaveLoad.h"
#include "Strongman.h"

#define WAVE_TIME		8.0f
#define WAVE_SPEED		512.0f
#define WAVE_RANGE		1024.0f
#define WAVE_WIDTH		64.0f
#define WAVE_COS		0.9239f		// 22.5 degrees

BEGIN_CLASS(CGroundPound)
END_CLASS_DEFAULT_FLAGS(CGroundPound, CBaseClass, NULL, NULL, CF_HIDDEN)


IMPLEMENT_CREATE(CGroundPound)			// 0x1008ace0


CGroundPound::CGroundPound(DBYTE nType) : CBaseClass(nType)
{
	m_fDist = 0.0f;
	m_fStartTime = 0.0f;
	m_Unknownb4 = 0.0f;
	VEC_INIT(m_vStart);
	VEC_INIT(m_vDir);
	VEC_INIT(m_vPos);
	m_hOwner = 0;
}


CGroundPound::~CGroundPound()
{
	StopSound();
}


void CGroundPound::PreCreate(ObjectCreate *pCreate, int nType)		// 0x100678b0
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags = FLAG_FORCECLIENTUPDATE;
	}
}


void CGroundPound::InitialUpdate(int nType)		// 0x1008ae40
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		m_bFirstUpdate = true;
		m_fStartTime = g_pServerDE->GetTime();
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGroundPound::Start   [0x1008ae90]
// ----------------------------------------------------------------------- //

void CGroundPound::Start(HOBJECT hOwner, DVector *pPos, DVector *pNormal, DVector *pDir)
{
	m_hOwner = hOwner;
	VEC_COPY(m_vStart, *pPos);
	VEC_COPY(m_vDir, *pDir);
	VEC_SET(m_vFlatDir, m_vDir.x, 0.0f, m_vDir.z);
	float fMag = 1.0f / (float)sqrt(m_vDir.x * m_vDir.x + m_vDir.z * m_vDir.z);
	m_vFlatDir.x = m_vDir.x * fMag;
	m_vFlatDir.z = m_vDir.z * fMag;

	DVector vPlane;
	VEC_ADDSCALED(vPlane, *pPos, *pNormal, 16.0f);
	g_pServerDE->SetObjectPos(m_hObject, pPos);

	ObjectMessage msg(this);
	msg.WriteByte(0x2f);
	msg.WriteCompPos(*pPos);
	msg.WriteVector(m_vDir);
	msg.WriteVector(*pNormal);
	msg.WriteFloat(WAVE_SPEED);
	msg.WriteFloat(MATH_PI / 4.0f);
	msg.WriteFloat(WAVE_TIME);
	msg.WriteFloat(WAVE_RANGE);
	msg.WriteFloat(WAVE_WIDTH);
	msg.SetSFXMessage();

	VEC_COPY(m_Ground.m_Normal, *pNormal);
	m_Ground.m_Dist = VEC_DOT(vPlane, *pNormal);
	pNormal->x = -pNormal->x;
	pNormal->y = -pNormal->y;
	pNormal->z = -pNormal->z;
	VEC_COPY(m_Under.m_Normal, *pNormal);
	m_Under.m_Dist = VEC_DOT(*pPos, *pNormal);

	AddPoundEffect(pPos, 2.0f);
	m_Sound.PlayLoop("sounds/monsters/strongman/strongpound.wav", m_hObject, 0, SOUNDRADIUS_MEDIUM);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGroundPound::Update   [0x1008b0d0]
//	PURPOSE:	Damages the first player and the monsters that touch the wave.
// ----------------------------------------------------------------------- //

void CGroundPound::Update()
{
	float fTime = g_pServerDE->GetTime();
	float fAge = fTime - m_fStartTime;
	float fFrame;
	if(m_bFirstUpdate == true)
	{
		fFrame = 0.01f;
		m_bFirstUpdate = false;
	}
	else
		fFrame = fTime - m_fLastTime;
	m_fLastTime = fTime;

	if(fAge >= WAVE_TIME)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	m_fDist = fAge * WAVE_SPEED;
	VEC_ADDSCALED(m_vPos, m_vStart, m_vDir, m_fDist);
	if(m_fDist > WAVE_RANGE)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	DVector vPos, vMin, vMax, vBoxMin, vBoxMax;
	HOBJECT hObject = g_pCharMgr->GetFirst(0);
	g_pServerDE->GetObjectPos(hObject, &vPos);
	g_pServerDE->GetObjectDims(hObject, &vMin, &vMax);
	if(IsInWave(&vPos, (vMax.x > vMax.z ? vMax.x : vMax.z) * 1.5f) == true)
	{
		VEC_ADD(vBoxMin, vPos, vMin);
		VEC_ADD(vBoxMax, vPos, vMax);
		int nGround = BoxPlaneSides(&vBoxMin, &vBoxMax, &m_Ground);
		int nUnder = BoxPlaneSides(&vBoxMin, &vBoxMax, &m_Under);
		if(((nGround & 1) && (nUnder & 1)) || ((nGround & 1) && (nGround & 2)) || ((nUnder & 1) && (nUnder & 2)))
		{
			DamageInfo damage;
			damage.Reset();
			damage.m_fDamage = g_fGroundPoundDamage * fFrame;
			VEC_COPY(damage.m_vDir, m_vDir);
			damage.m_hAttacker = m_hOwner;
			damage.m_hInflictor = m_hObject;
			damage.m_nType = 0x2000;
			damage.m_Unknown28 = 4;
			g_pServerDE->GetObjectPos(hObject, &vMin);
			VEC_COPY(damage.m_vPos, vMin);

			CPlayerObj *pPlayer = 0;
			CBaseClass *pObject = 0;
			CStrongman *pOwner = CStrongman::Get(m_hOwner);
			if(pOwner)
				pOwner->DamageObject2(hObject, &damage, &pPlayer, &pObject);
			else
			{
				pObject = CBaseClass::Get(hObject);
				if(pObject)
					pObject->Unknown20(&damage);
			}
		}
	}

	hObject = g_pCharMgr->GetFirst(2);
	while(hObject)
	{
		if(hObject != m_hOwner)
		{
			g_pServerDE->GetObjectPos(hObject, &vPos);
			g_pServerDE->GetObjectDims(hObject, &vMin, &vMax);
			if(IsInWave(&vPos, (vMax.x > vMax.z ? vMax.x : vMax.z) * 1.5f) == true)
			{
				VEC_ADD(vBoxMin, vPos, vMin);
				VEC_ADD(vBoxMax, vPos, vMax);
				int nGround = BoxPlaneSides(&vBoxMin, &vBoxMax, &m_Ground);
				int nUnder = BoxPlaneSides(&vBoxMin, &vBoxMax, &m_Under);
				if(((nGround & 1) && (nUnder & 1)) || ((nGround & 1) && (nGround & 2)) || ((nUnder & 1) && (nUnder & 2)))
					DamageMonster(hObject, fFrame);
			}
		}
		hObject = g_pCharMgr->GetNext(2);
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGroundPound::IsInWave   [0x1008b5d0]
// ----------------------------------------------------------------------- //

bool CGroundPound::IsInWave(DVector *pPos, float fRadius)
{
	float fOuter = fRadius + m_fDist;
	fOuter *= fOuter;
	float fInner = m_fDist - WAVE_WIDTH - fRadius;
	if(fInner < 0.0f)
		fInner = 0.0f;
	else
		fInner *= fInner;

	DVector vDir;
	VEC_SUB(vDir, *pPos, m_vStart);
	float fDist = VEC_MAGSQR(vDir);
	if(fDist <= fOuter && fDist >= fInner)
	{
		vDir.y = 0.0f;
		float fMag = 1.0f / (float)sqrt(vDir.x * vDir.x + vDir.z * vDir.z);
		vDir.x *= fMag;
		vDir.z *= fMag;
		if(VEC_DOT(vDir, m_vFlatDir) > WAVE_COS)
			return true;
	}
	return false;
}


void CGroundPound::DamageMonster(HOBJECT hObject, float fTime)		// 0x1008b6d0
{
	DVector vPos;
	DamageInfo damage;
	damage.Clear();
	damage.m_fDamage = g_fGroundPoundDamage * fTime;
	VEC_COPY(damage.m_vDir, m_vDir);
	damage.m_hAttacker = m_hOwner;
	damage.m_hInflictor = m_hObject;
	damage.m_nType = 0x2000;
	damage.m_Unknown28 = 4;
	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_COPY(damage.m_vPos, vPos);

	CStrongman *pOwner = CStrongman::Get(m_hOwner);
	if(pOwner)
		pOwner->DamageObject(hObject, &damage);
	else
	{
		CBaseClass *pObject = CBaseClass::Get(hObject);
		if(pObject)
			pObject->Unknown20(&damage);
	}
}


void CGroundPound::StopSound()		// 0x1008b830
{
	m_Sound.Stop();
}


void CGroundPound::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x1008b840
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	SaveFloat(hWrite, m_Ground.m_Dist);
	g_pServerDE->WriteToMessageVector(hWrite, &m_Ground.m_Normal);
	SaveFloat(hWrite, m_Under.m_Dist);
	g_pServerDE->WriteToMessageVector(hWrite, &m_Under.m_Normal);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFirstUpdate);
	SaveFloat(hWrite, m_fLastTime);
	SaveFloat(hWrite, m_fStartTime);
	SaveFloat(hWrite, m_Unknownb4);
	SaveFloat(hWrite, m_fDist);
	m_Sound.Save(hWrite);
}


void CGroundPound::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x1008b970
{
	CBaseClass::LoadObject(hRead, dwParam);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hOwner);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	m_Ground.m_Dist = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_Ground.m_Normal);
	m_Under.m_Dist = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_Under.m_Normal);
	m_bFirstUpdate = g_pServerDE->ReadFromMessageByte(hRead);
	m_fLastTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fStartTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknownb4 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Sound.Load(hRead);
}
