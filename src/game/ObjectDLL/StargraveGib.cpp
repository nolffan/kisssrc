// StargraveGib.cpp -- CStargraveGib, a part of the body of Stargrave after its death.
//
// object.lto 0x10005fd0 to 0x10006a40. The names are ours, but for the name of the class.

#include "StargraveGib.h"
#include "BossCommon.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "Random.h"
#include "Sound.h"

#define GIB_GRAVITY		1200.0f


CStargraveGib* CStargraveGib::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CStargraveGib");
	return (CStargraveGib*)g_pServerDE->CreateObject(hClass, pStruct);
}


BEGIN_CLASS(CStargraveGib)
END_CLASS_DEFAULT_FLAGS(CStargraveGib, CBaseClass, NULL, NULL, CF_HIDDEN)


CStargraveGib::CStargraveGib()
{
	m_fStartTime = 0.0f;
	m_pNode = 0;
	m_hOwner.Clear();
	m_fNextBeam = 0.0f;
	m_nBounces = 0;
}


CStargraveGib::~CStargraveGib()
{
}


CStargraveGib* CStargraveGib::Spawn(char *pModel, char *pSkin, HOBJECT hOwner, DVector *pPos,
	DRotation *pRot, DVector *pVel, char *pNode)
{
	ObjectCreate create;

	create.SetFilename(pModel);
	create.SetSkinName(pSkin);
	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;

	CStargraveGib *pGib = Create(&create);
	if(!pGib)
		return 0;

	DVector vSpin;
	vSpin.x = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.y = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.z = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	pGib->m_vSpin = vSpin;
	pGib->m_hOwner.Set(hOwner);
	g_pServerDE->Physics()->SetVelocity(pGib->m_hObject, pVel);
	pGib->m_pNode = pNode;
	return pGib;
}


void CStargraveGib::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 3)
		return;

	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE | FLAG_SOLID | FLAG_TOUCH_NOTIFY;
}


void CStargraveGib::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
	SetClipFlags(0);
	SetClipToFlags(0x4001);

	ObjectMessage msg(this);
	msg.WriteByte(4);
	msg.WriteByte(0);
	msg.SetSFXMessage();

	m_fStartTime = g_pServerDE->GetTime();
	m_fNextBeam = Random(0.0f, 0.1f) + m_fStartTime;
	if(m_fNextBeam <= 0.001f)
	{
		m_fNextBeam = Random(0.1f, 0.5f) + g_pServerDE->GetTime();
		StartNodeBeam(m_hObject, "root", m_hOwner, m_pNode, SPR_LIGHTNING, 0x4128);

		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		SoundInfo sound;
		if(RandomInt(0, 100) < 50)
			sound.Play3D("sounds/monsters/stargrave/zap1.wav", &vPos, 1, 1, 0);
		else
			sound.Play3D("sounds/monsters/stargrave/zap2.wav", &vPos, 1, 1, 0);
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CStargraveGib::Update()
{
	float fDelta = g_pServerDE->GetFrameTime();
	DVector vVel;
	DRotation rRot;

	g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
	vVel.y -= fDelta * GIB_GRAVITY;
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);

	// Retail turns the X axis for the three parts of the spin.
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	g_pServerDE->EulerRotateX(&rRot, fDelta * m_vSpin.x);
#ifdef KISSSRC_MODERN
	g_pServerDE->EulerRotateY(&rRot, fDelta * m_vSpin.y);
	g_pServerDE->EulerRotateZ(&rRot, fDelta * m_vSpin.z);
#else
	g_pServerDE->EulerRotateX(&rRot, fDelta * m_vSpin.y);
	g_pServerDE->EulerRotateX(&rRot, fDelta * m_vSpin.z);
#endif
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);

	float fTime = g_pServerDE->GetTime();
	if(fTime - m_fStartTime > 2.0f)
	{
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
		return;
	}

	if(fTime >= m_fNextBeam)
	{
		m_fNextBeam = Random(0.1f, 0.5f) + fTime;
		StartNodeBeam(m_hObject, "root", m_hOwner, m_pNode, SPR_LIGHTNING, 0x4128);

		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		SoundInfo sound;
		if(RandomInt(0, 100) < 50)
			sound.Play3D("sounds/monsters/stargrave/zap1.wav", &vPos, 1, 1, 0);
		else
			sound.Play3D("sounds/monsters/stargrave/zap2.wav", &vPos, 1, 1, 0);
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CStargraveGib::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;

	g_pServerDE->GetLastCollision(&info);

	if(info.m_hObject && (info.m_Plane.m_Normal.x != 0.0f || info.m_Plane.m_Normal.y != 0.0f || info.m_Plane.m_Normal.z != 0.0f))
	{
		if(info.m_hObject == m_hOwner.m_hObject)
		{
			g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
			return;
		}

		if(g_pServerDE->GetWorldObject() == info.m_hObject)
		{
			m_vSpin.x = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
			m_vSpin.y = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
			m_vSpin.z = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
			m_nBounces++;

			DVector vVel, vNew;
			g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
			float fSpeed = vVel.Mag();
			vVel *= 1.0f / fSpeed;
			float fDot = VEC_DOT(vVel, info.m_Plane.m_Normal);
			DVector vPart = info.m_Plane.m_Normal * DVector(fDot);
			vNew = vVel - vPart * 2.0f;
			vVel = vNew;

			g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
			fSpeed *= 0.5f;
			vVel *= fSpeed;
			g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);

			if(fSpeed < 50.0f && info.m_Plane.m_Normal.y > 0.0f && m_nBounces >= 2)
			{
				g_pServerDE->SetObjectFlags(m_hObject, g_pServerDE->GetObjectFlags(m_hObject) & ~FLAG_TOUCH_NOTIFY);
				g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
				g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
				g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
			}
		}
	}
}
