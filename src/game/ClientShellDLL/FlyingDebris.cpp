// FlyingDebris.cpp -- see FlyingDebris.h
//
// cshell.dll 0x2004fd50 to 0x20050a50.

#include <stdio.h>
#include "FlyingDebris.h"
#include "DebrisTable.h"
#include "GibTrail.h"
#include "ObjectCreate.h"
#include "Random.h"

static FlyingDebrisCreator	g_FlyingDebris;
static SfxRegister			g_RegisterFlyingDebris(SFX_DEBRIS, &g_FlyingDebris);


FlyingDebrisCreator::~FlyingDebrisCreator()
{
	DeletePool();
}


void FlyingDebrisCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;
	char skin[0x100];

	int nType = g_pClientDE->ReadFromMessageByte(hMessage);
	DBYTE nFlags = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);
	short nSpeed = g_pClientDE->ReadFromMessageWord(hMessage);
	float fScale = g_pClientDE->ReadFromMessageFloat(hMessage);
	if(nFlags & DEBRIS_TEXTURE)
		_snprintf(skin, sizeof(skin)-1, "%s", g_pTextureIndices->GetName(g_pClientDE->ReadFromMessageByte(hMessage)));
	else
		_snprintf(skin, sizeof(skin)-1, "%s", g_pClientDE->ReadFromMessageString(hMessage));
	DBYTE nModel = 0;
	if(nFlags & DEBRIS_MODEL)
		nModel = g_pClientDE->ReadFromMessageByte(hMessage);

	FlyingDebris *pDebris = m_pPool->Alloc();
	if(pDebris)
		pDebris->Setup(nType, skin, &vPos, &vDir, nSpeed, fScale, nFlags, nModel);
}


void FlyingDebrisCreator::Update(float fTime)
{
	FlyingDebris *pNext;
	for(FlyingDebris *pDebris = m_pPool->m_pActive; pDebris; pDebris = pNext)
	{
		pNext = (FlyingDebris*)pDebris->m_pNextActive;
		pDebris->UpdateDebris(fTime);
		if(pDebris->IsDone() == true)
		{
			pDebris->Clear();
			m_pPool->Free(pDebris);
		}
	}
}


void FlyingDebris::Setup(int nType, char *pSkin, DVector *pPos, DVector *pDir, short nSpeed, float fScale, DBYTE nFlags, int nModel)
{
	char *pModel, *pModelSkin;

	m_nFlags = nFlags;
	m_fFadeTime = Random(3.0f, 5.0f);
	m_fEndTime = m_fFadeTime + 2.0f;
	if(nFlags & DEBRIS_MODEL)
		g_DebrisTable.Get(nType, nModel, &pModel, &pModelSkin);
	else
		g_DebrisTable.GetRandom(nType, &nModel, &pModel, &pModelSkin);
	if(!pModelSkin)
		pModelSkin = pSkin;

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename(pModel);
	create.SetSkinName(pModelSkin);
	*create.m_pFlags = 0x32009;
	*create.m_pPos = *pPos;
	Rotation rot;
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	*create.m_pRotation = *(DRotation*)&rot;
	DVector vScale(fScale, fScale, fScale);
	*create.m_pScale = vScale;
	m_Object.m_hObject = CreateObject(&create);
	if(!m_Object.m_hObject)
	{
		m_bDone = true;
		return;
	}

	g_pPhysicsLT->SetForceIgnoreLimit(m_Object.m_hObject, 0.0f);
	g_pPhysicsLT->SetClipFlags(m_Object.m_hObject, 0);
	g_pPhysicsLT->SetClipToFlags(m_Object.m_hObject, 0x4001);
	float fSpeed = (float)nSpeed;
	VEC_MULSCALAR(*pDir, *pDir, fSpeed);
	g_pPhysicsLT->SetVelocity(m_Object.m_hObject, pDir);
	if(nFlags & DEBRIS_MODEL)
	{
		DVector vMax, vMin;
		g_pCommonLT->GetModelAnimUserDims(m_Object.m_hObject, &vMax, &vMin, 0);
		g_pPhysicsLT->SetObjectDims(m_Object.m_hObject, &vMax, &vMin, 0);
	}
	if(nFlags & DEBRIS_BOUNCELOW)
		m_fBounce = 0.5f;
	else if(nFlags & DEBRIS_BOUNCE)
		m_fBounce = 0.75f;
	else
		m_fBounce = 0.0f;
	if(nFlags & DEBRIS_TRAIL)
	{
		m_pTrail = new GibTrail(m_Object.m_hObject);
		if(m_pTrail)
			m_pTrail->m_nType = GIBTRAIL_SMOKE;
	}

	DVector vTurn;
	vTurn.x = Random(0.0f, MATH_CIRCLE) - MATH_PI;
	vTurn.y = Random(0.0f, MATH_CIRCLE) - MATH_PI;
	vTurn.z = Random(0.0f, MATH_CIRCLE) - MATH_PI;
	m_vTurnSpeed = vTurn;
}


void FlyingDebris::UpdateDebris(float fTime)
{
	if(m_bDone == true || !m_Object.m_hObject)
		return;

	m_fTime += fTime;
	Update(fTime);
	if(m_pTrail && !m_bStopped)
		m_pTrail->Update(fTime);
	if(m_fTime > m_fFadeTime)
		g_pClientDE->SetObjectColor(m_Object.m_hObject, 1.0f, 1.0f, 1.0f, 1.0f - (m_fTime - m_fFadeTime) * 0.5f);
}


bool FlyingDebris::IsDone()
{
	if(m_fTime >= m_fEndTime)
		return true;
	return false;
}


void FlyingDebris::Clear()
{
	DeleteObjectRef(m_Object);
	if(m_pTrail)
	{
		delete m_pTrail;
		m_pTrail = 0;
	}
}


void FlyingDebris::OnTouch(CollisionInfo *pInfo, float fForce)
{
	HOBJECT hWorld;

	BouncingObject::OnTouch(pInfo, fForce);
	g_pPhysicsLT->GetWorldObject(&hWorld);
	if(hWorld == pInfo->m_hObject)
	{
		DVector vTurn;
		vTurn.x = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		vTurn.y = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		vTurn.z = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		m_vTurnSpeed = vTurn;
	}
}
