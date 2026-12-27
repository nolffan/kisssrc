// GrinderBlast.cpp -- see GrinderBlast.h
//
// cshell.dll 0x2003ea00 to 0x2003f6d0.

#include "GrinderBlast.h"
#include "CameraStates.h"
#include "IndexFile.h"
#include "Rotation.h"
#include "Trace.h"

#define BLAST_HEIGHT		256.0f
#define BLAST_GROWTIME		0.433f

GrinderBlastCreator			g_GrinderBlasts;
static SfxRegister			g_RegisterGrinderBlasts(SFX_GRINDERBLAST, &g_GrinderBlasts);


GrinderBlastCreator::~GrinderBlastCreator()
{
	DeletePool();
}


void GrinderBlastCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos;
	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	CreateBlast(object.m_hObject, &vPos, nSprite);
}


void GrinderBlastCreator::CreateBlast(HLOCALOBJ hObject, DVector *pPos, DBYTE nSprite)
{
	GrinderBlast *pBlast = m_pPool->Alloc();
	if(pBlast)
		pBlast->Setup(pPos, nSprite);
}


GrinderBlast::~GrinderBlast()
{
	Clear();
}


void GrinderBlast::Setup(DVector *pPos, DBYTE nSprite)
{
	Init();
	m_Pillar.Create();
	VEC_COPY(m_vPos, *pPos);
	m_Pillar.SetAlpha(0.0f, 1.0f);

	TraceInfo hit;
	hit.TraceDir(*pPos, g_vUp, BLAST_HEIGHT, 4, 0, 0, 1);
	VEC_COPY(m_vEnd, hit.m_vPoint);
	m_fHeight = hit.m_vPoint.y - pPos->y;

	m_Pillar.SetHeight(0.0f);
	m_Pillar.SetRadii(1.0f, 1.0f);
	Rotation rot;
	m_Pillar.SetPosRotation(pPos, &rot);
	m_Pillar.SetTextureWidth(8.0f);
	m_Pillar.SetSprite(g_pSpriteIndices->GetName(nSprite));
	DVector vView;
	GetCameraStatePos(&vView);
	m_Pillar.Draw(&vView);

	m_Lightning.m_fWidth = 8.0f;
	m_Lightning.m_fMinLength = 16.0f;
	m_Lightning.m_fDelay = 0.1f;
	m_Lightning.m_Unknowna0 = 32;
	m_Lightning.ShowFlareAtEnd(false, 0, 0);
	m_Lightning.ShowFlareAtStart(false, 0, 0);
	m_Lightning.Create(&m_vPos, &m_vEnd);
}


void GrinderBlast::Grow(float fTime)
{
	float fFraction = m_fTime - m_fStateTime;
	if(fFraction >= BLAST_GROWTIME)
	{
		m_nState = BLASTSTATE_WAIT;
		m_Lightning.Remove();
		return;
	}

	fFraction *= 1.0f / BLAST_GROWTIME;
	m_Pillar.SetHeight(fFraction * m_fHeight);
	fFraction *= 10.0f;
	m_Pillar.SetRadii(fFraction, fFraction);
	m_Lightning.Update(fTime, &m_vPos, &m_vEnd);
}


void GrinderBlast::Wait(float fTime)
{
	if(m_fTime - m_fStateTime >= 0.365f)
	{
		m_nState = BLASTSTATE_FADE;
		m_fStateTime = m_fTime;
		Fade(fTime);
	}
}


void GrinderBlast::Fade(float fTime)
{
	float fFraction = m_fTime - m_fStateTime;
	if(fFraction >= 0.535f)
	{
		m_nState = BLASTSTATE_DONE;
		return;
	}

	fFraction *= 1.0f / BLAST_GROWTIME;
	float fAlpha = 1.0f - fFraction;
	if(fAlpha < 0.0f)
		fAlpha = 0.0f;
	m_Pillar.SetRadii(fFraction * 118.0f + 10.0f, 10.0f);
	m_Pillar.SetAlpha(0.0f, fAlpha);
	float fRise = fFraction * m_fHeight * 0.5f;
	float fHeight = m_fHeight - fRise;
	DVector vPos;
	VEC_COPY(vPos, m_vPos);
	vPos.y += fRise;
	m_Pillar.SetPos(&vPos);
	m_Pillar.SetHeight(fHeight);
}


void GrinderBlast::Update(float fTime)
{
	m_fTime += fTime;
	switch(m_nState)
	{
		case BLASTSTATE_GROW:
			Grow(fTime);
			break;
		case BLASTSTATE_WAIT:
			Wait(fTime);
			break;
		case BLASTSTATE_FADE:
			Fade(fTime);
			break;
		case BLASTSTATE_DONE:
			return;
	}

	DVector vView;
	GetCameraStatePos(&vView);
	m_Pillar.Draw(&vView);
}


bool GrinderBlast::IsDone()
{
	return m_fTime > 1.333f || m_nState == BLASTSTATE_DONE;
}


void GrinderBlast::Clear()
{
	m_Pillar.Remove();
}
