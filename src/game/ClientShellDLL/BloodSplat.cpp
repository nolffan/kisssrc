// BloodSplat.cpp -- see BloodSplat.h
//
// cshell.dll 0x2005e1b0 to 0x2005eb70.

#include <string.h>
#include "BloodSplat.h"
#include "GoreSetting.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "Rotation.h"

static BloodSplatCreator	g_BloodSplats;
static SfxRegister			g_RegisterBloodSplat1(SFX_BLOODSPLAT1, &g_BloodSplats);
static SfxRegister			g_RegisterBloodSplat2(SFX_BLOODSPLAT2, &g_BloodSplats);
static SfxRegister			g_RegisterBloodSplat3(SFX_BLOODSPLAT3, &g_BloodSplats);


// It only reads the message: the effect is not there. The counter does not
// stop without blood.
void BloodSplatCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vVel, vDir;

	g_TickCounters.Start(g_nBloodSplatTicks);
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vVel);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);
	if(!GORE_LEVEL())
		return;
	g_TickCounters.Stop(g_nBloodSplatTicks);
}


void BloodSplat::Init()
{
	m_hObject = 0;
	m_fTimeLeft = 0.0f;
	m_fDuration = Random(0.4f, 1.0f);
	m_fTurnSpeed = Random(0.0f, 2.0f) * MATH_PI - MATH_PI;
	m_fEndScale = Random(1.5f, 3.0f);
}


void BloodSplat::Term()
{
	Clear();
}


BloodSplat::~BloodSplat()
{
	Clear();
}


void BloodSplat::Clear()
{
	if(m_hObject)
	{
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}
}


void BloodSplat::Setup(DVector *pPos, DVector *pVel, DVector *pDir)
{
	VEC_COPY(m_vVel, *pVel);
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename("models/effects/muzzleflash.abc");
	create.SetSkinName("spritetextures/splats/splat3.dtx");
	*create.m_pFlags = FLAG_VISIBLE;
	VEC_COPY(*create.m_pPos, *pPos);
	DRotation rot;
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	ROT_COPY(*create.m_pRotation, rot);
	m_hObject = CreateObject(&create);
	if(!m_hObject)
	{
		m_fTimeLeft = 0.0f;
		return;
	}
	m_fDuration = 1.0f;
	m_fTimeLeft = 1.0f;
	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 0.9f);
}


void BloodSplat::Update(float fTime)
{
	DRotation rot;
	DVector vScale;

	m_fTimeLeft -= fTime;
	if(m_fTimeLeft <= 0.0f)
		return;

	g_pClientDE->GetObjectRotation(m_hObject, &rot);
	g_pClientDE->EulerRotateZ(&rot, fTime * m_fTurnSpeed);
	g_pClientDE->SetObjectRotation(m_hObject, &rot);
	float fFraction = m_fTimeLeft / m_fDuration;
	if(fFraction < 0.25f)
		g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, fFraction * 3.6f);
	float fScale = (1.0f - fFraction) * m_fEndScale + 0.3f;
	VEC_SET(vScale, fScale, fScale, fScale);
	g_pClientDE->SetObjectScale(m_hObject, &vScale);
}


bool BloodSplat::IsDone()
{
	if(m_fTimeLeft <= 0.0f)
		return true;
	return false;
}
