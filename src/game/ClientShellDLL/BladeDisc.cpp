// BladeDisc.cpp -- see BladeDisc.h
//
// cshell.dll 0x2003be80 to 0x2003ce60.

#include "BladeDisc.h"
#include "BeamTrail.h"
#include "ClientUtil.h"
#include "IndexFile.h"
#include "MotionMath.h"
#include "NodeSprite.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "Random.h"

static BladeDiscCreator	g_BladeDiscs;											// 0x20128718
static SfxRegister		g_RegisterBladeDiscs(SFX_BLADEDISC, &g_BladeDiscs);		// 0x20128711
static SfxRegister		g_RegisterBladeDiscHits(SFX_BLADEDISCHIT, &g_BladeDiscs);	// 0x20128710

#define TRAIL_HALFWIDTH		12.0f


void BladeDisc::Detach()
{
	m_hObject = 0;
	m_fAlpha = 1.0f;
}


void BladeDiscCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	switch(nId)
	{
	case SFX_BLADEDISC:
	{
		g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);

		BladeDisc *pDisc = new BladeDisc(object.m_hObject);
		if(!pDisc)
			return;
		pDisc->m_pTrail->SetSprite("sprites/beams/bladetrail.spr");
		pDisc->m_pTrail->m_fShrink = 320.0f;
		if(!m_List.AddItem(pDisc))
		{
			delete pDisc;
			return;
		}

		pDisc->m_pSprite = new NodeSprite;
		if(pDisc->m_pSprite)
		{
			pDisc->m_pSprite->Setup(object.m_hObject, SFX_NODESPRITE, g_pNodeIndices->Find("root"),
				g_pSpriteIndices->Find("sprites/flares/redflare.spr"), 0.0f, 0.0f);
			g_pClientDE->SetObjectColor(pDisc->m_pSprite->m_hObject, 1.0f, 1.0f, 1.0f, 0.0f);
			pDisc->m_pSprite->m_fEndTime = 0.0f;
			pDisc->m_pSprite->SetFadeInTime(0.25f);
			pDisc->m_pSprite->SetAlpha(0.85f);
		}
		break;
	}
	case SFX_BLADEDISCHIT:
	{
		DVector vPos;
		g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);

		for(int i=0; i < m_List.m_nItems; i++)
		{
			BladeDisc *pDisc = m_List.m_pItems[i];
			if(pDisc->m_hObject == object.m_hObject)
			{
				pDisc->StopTurn();
				pDisc->DeleteSprites();
				pDisc->m_pTrail->m_fShrink = 320.0f;
				pDisc->OnHit(&vPos);
			}
		}
		break;
	}
	}
}


void BladeDiscCreator::Update(float fTime)
{
	if(g_nFrame == m_nFrame)
		return;
	m_nFrame = g_nFrame;
	SfxListCreator<BladeDisc>::Update(fTime);
}


void BladeDiscCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		BladeDisc *pDisc = m_List.m_pItems[i];
		if(object.m_hObject == pDisc->m_hObject)
		{
			pDisc->Detach();
			pDisc->StopTurn();
			pDisc->DeleteSprites();
			pDisc->m_pTrail->m_fShrink = 1.0f;
		}
	}
}


BladeDisc::BladeDisc(HLOCALOBJ hObject)
{
	m_hObject = hObject;
	m_Unknown20 = 100.0f;
	m_bFirst = true;
	g_pClientDE->GetObjectPos(hObject, &m_vPos);
	VEC_INIT(m_vAngles);
	m_Velocity.Init(&m_vPos);
	m_hFlare = 0;
	m_hUnknown2c = 0;
	m_pSprite = 0;
	m_bTurn = true;

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_SPRITE;
	create.SetFilename("sprites/flares/bladeflare.spr");
	DVector vScale(0.45f, 0.45f, 0.45f);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | FLAG_SPRITECHROMAKEY | FLAG_NOLIGHT;
	create.SetPos(m_vPos);
	create.SetScale(vScale);
	m_hFlare = CreateObject(&create);

	m_pTrail = new BeamTrail(32);
}


BladeDisc::~BladeDisc()
{
	Clear();
}


void BladeDisc::Update(float fTime)
{
	if(!m_hObject)
	{
		UpdateTrail(fTime);
		return;
	}

	g_pClientDE->GetObjectPos(m_hObject, &m_vPos);
	if(m_hFlare)
		g_pClientDE->SetObjectPos(m_hFlare, &m_vPos);
	if(m_hUnknown2c)
		g_pClientDE->SetObjectPos(m_hUnknown2c, &m_vPos);

	DVector vVel;
	m_Velocity.Update(&m_vPos, fTime);
	m_Velocity.GetVelocity(&vVel);
	if(m_bFirst == true)
	{
		m_bFirst = false;
		return;
	}

	Rotation rot;
	DVector vDir;
	if(m_bTurn == true)
	{
		m_vAngles.x += fTime * (MATH_CIRCLE * 2.0f);
		if(m_vAngles.x > MATH_CIRCLE)
			m_vAngles.x -= MATH_CIRCLE;
		m_vAngles.z += fTime * MATH_PI;
		if(m_vAngles.z > MATH_CIRCLE)
			m_vAngles.z -= MATH_CIRCLE;

		float fMag = 1.0f / VEC_MAG(vVel);
		VEC_MULSCALAR(vDir, vVel, fMag);
		rot.Align(&vDir, &g_vUp);
		g_pClientDE->EulerRotateX(&rot, m_vAngles.x);
		g_pClientDE->RotateAroundAxis(&rot, &vDir, m_vAngles.z);
		g_pClientDE->SetObjectRotation(m_hObject, &rot);
	}
	else
		g_pClientDE->GetObjectRotation(m_hObject, &rot);

	DVector vUp, vRight, vForward;
	TrailEdge edge;
	g_pClientDE->GetRotationVectors(&rot, &vUp, &vRight, &vForward);
	VEC_MULSCALAR(vUp, g_vUp, TRAIL_HALFWIDTH);
	VEC_ADD(edge.m_vLeft, vUp, m_vPos);
	VEC_SUB(edge.m_vRight, m_vPos, vUp);
	m_pTrail->Update(&m_vPos, &edge, fTime);

	if(m_hFlare && m_bTurn == true)
	{
		rot.Align(&vDir, &g_vUp);
		g_pClientDE->EulerRotateX(&rot, MATH_HALFPI);
		g_pClientDE->EulerRotateZ(&rot, m_vAngles.x);
		g_pClientDE->RotateAroundAxis(&rot, &vDir, m_vAngles.z - MATH_HALFPI);
		g_pClientDE->SetObjectRotation(m_hFlare, &rot);
	}
	if(m_pSprite)
		m_pSprite->Update(fTime);
}


bool BladeDisc::IsDone()
{
	if((!m_pTrail->m_pSegments->m_nItems || m_pTrail->m_fAlpha <= 0.001f) && !m_hObject)
		return true;
	return false;
}


void BladeDisc::Clear()
{
	m_pTrail->Clear();
	if(m_hFlare)
	{
		g_pClientDE->DeleteObject(m_hFlare);
		m_hFlare = 0;
	}
	if(m_hUnknown2c)
	{
		g_pClientDE->DeleteObject(m_hUnknown2c);
		m_hUnknown2c = 0;
	}
	if(m_pSprite)
	{
		delete m_pSprite;
		m_pSprite = 0;
	}
}


void BladeDisc::DeleteSprites()
{
	if(m_hFlare)
	{
		g_pClientDE->DeleteObject(m_hFlare);
		m_hFlare = 0;
	}
	if(m_hUnknown2c)
	{
		g_pClientDE->DeleteObject(m_hUnknown2c);
		m_hUnknown2c = 0;
	}
	if(m_pSprite)
	{
		delete m_pSprite;
		m_pSprite = 0;
	}
}


void BladeDisc::StopTurn()
{
	m_bTurn = false;
}


void BladeDisc::UpdateTrail(float fTime)
{
	DVector vDir;
	Rotation rot;
	m_Velocity.GetVelocity(&vDir);
	float fMag = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fMag);
	rot.Align(&vDir, &g_vUp);

	DVector vUp, vRight, vForward;
	TrailEdge edge;
	g_pClientDE->GetRotationVectors(&rot, &vUp, &vRight, &vForward);
	VEC_MULSCALAR(vUp, vUp, TRAIL_HALFWIDTH);
	VEC_ADD(edge.m_vLeft, vUp, m_vPos);
	VEC_SUB(edge.m_vRight, m_vPos, vUp);

	m_fAlpha -= fTime * 2.0f;
	m_pTrail->m_fAlpha = m_fAlpha;
	m_pTrail->Update(&m_vPos, &edge, fTime);
}


void BladeDisc::OnHit(DVector *pPos)
{
	DVector vDir;
	m_Velocity.GetVelocity(&vDir);
	float fMag = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fMag);
	VEC_MULSCALAR(vDir, vDir, -1.0f);

	int nSparks = RandomInt(8, 16);
	for(int i=0; i < nSparks; i++)
		AddSpark(pPos, &vDir);
}


void BladeDisc::AddSpark(DVector *pPos, DVector *pDir)
{
	SparkSpawn spawn;
	DRotation rot, rotSpark;
	DVector vUp, vRight, vForward;

	spawn.m_fTime = Random(0.5f, 1.5f);
	VEC_COPY(spawn.m_vPos, *pPos);
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	RandomizeRotation(&rot, &rotSpark, MATH_HALFPI);
	g_pClientDE->GetRotationVectors(&rotSpark, &vUp, &vRight, &vForward);
	VEC_COPY(spawn.m_vDir, vForward);
	spawn.m_fSpeed = Random(100.0f, 250.0f);
	VEC_SET(spawn.m_vAccel, 0.0f, -120.0f, 0.0f);
	spawn.m_pSprite = "sprites/beams/bladetrail.spr";
	spawn.m_fLength = 2.0f;
	spawn.m_fHalfWidth = 0.75f;

	Particle *pSpark = spawn.Create(false);
	if(pSpark)
		AddEffect((Effect*)pSpark);
}
