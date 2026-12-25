// LightningLine.cpp -- see LightningLine.h
//
// cshell.dll 0x20074950 to 0x20074f90.

#include <math.h>
#include "LightningLine.h"
#include "Lightning.h"

static LightningLineCreator	g_LightningLines;
static SfxRegister			g_RegisterLightningLines(SFX_LIGHTNINGLINE, &g_LightningLines);


LightningLine::LightningLine(ObjectRef &object) : ObjectEffect(object)
{
	m_bOn = false;
	m_pLightning = 0;
}


LightningLine::~LightningLine()
{
	if(m_pLightning)
	{
		delete m_pLightning;
		m_pLightning = 0;
	}
}


bool LightningLine::Read(HMESSAGEREAD hMessage)
{
	g_pClientDE->ReadFromMessageVector(hMessage, &m_vEnd);
	return true;
}


void LightningLine::Update(float fTime)
{
	DVector vPos;

	bool bOn = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject) != 0;
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	if(m_bOn == true)
	{
		if(!bOn)
		{
			if(m_pLightning)
			{
				delete m_pLightning;
				m_pLightning = 0;
			}
		}
		else
		{
			if(!m_pLightning)
				return;
			m_pLightning->Update(fTime, &vPos, &m_vEnd);
		}
	}
	else if(bOn == true)
	{
		if(m_pLightning)
		{
			delete m_pLightning;
			m_pLightning = 0;
		}
		m_pLightning = new Lightning;
		DVector vDiff;
		VEC_SUB(vDiff, vPos, m_vEnd);
		float fMagSqr = VEC_MAGSQR(vDiff);
		float fLength = (fMagSqr <= 1e-5) ? 0.0f : (float)sqrt(fMagSqr);
		if(fLength < 128.0f)
			fLength = 128.0f;
		m_pLightning->m_fWidth = 2.0f;
		m_pLightning->m_fMinLength = fLength * 0.0625f;
		m_pLightning->ShowFlareAtEnd(false, "", 0);
		m_pLightning->m_fMinOffset = 4.8f / fLength;
		m_pLightning->m_fMaxOffset = 8.0f / fLength;
		m_pLightning->Create(&vPos, &m_vEnd);
	}
	m_bOn = bOn;
}


bool LightningLine::IsDone()
{
	return false;
}
