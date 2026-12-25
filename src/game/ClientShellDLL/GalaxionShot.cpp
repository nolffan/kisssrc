// GalaxionShot.cpp -- the vortex weapon of the Celestial, and its vortex.
//
// cshell.dll 0x20086c10 to 0x20088c10. The names are ours.

#include <stdio.h>
#include "GalaxionShot.h"
#include "ClientGlobals.h"
#include "ClientShell.h"
#include "ExternalData.h"
#include "Random.h"
#include "Settings.h"
#include "Sound.h"
#include "VectorNorm.h"

typedef char CheckGalaxionShot[sizeof(GalaxionShot) == 0xf4 ? 1 : -1];
typedef char CheckGalaxionVortex[sizeof(GalaxionVortex) == 0x2a4 ? 1 : -1];
typedef char CheckGalaxionBeam[sizeof(GalaxionBeam) == 0x19c ? 1 : -1];
typedef char CheckVortexParticle[sizeof(VortexParticle) == 0x90 ? 1 : -1];

// The Galaxion constructor reads these from the file external_data.txt.
static float	s_fVacuumTime		= 2.0f;		// 0x20110fd8
static float	s_fVacuumRadius		= 400.0f;	// 0x20110fdc
static float	s_fMaxVacuumDist	= 1000.0f;	// 0x20110fe0
static float	s_fStartDelayTime	= 1.0f;		// 0x20110fe4


GalaxionWeapon::GalaxionWeapon(CClientShell *pShell)
{
	m_pType = &g_Galaxion;
	SetShell(pShell);

	g_ExternalData.GetFloat("Galaxion", "VacuumTime", &s_fVacuumTime);
	g_ExternalData.GetFloat("Galaxion", "StartDelayTime", &s_fStartDelayTime);
	g_ExternalData.GetFloat("Galaxion", "VacuumRadius", &s_fVacuumRadius);
	g_ExternalData.GetFloat("Galaxion", "MaxVacuumDist", &s_fMaxVacuumDist);
}


GalaxionWeapon::~GalaxionWeapon()
{
	HideLight();
}


void GalaxionWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	vPos.y -= 10.0f;
	SendAttack(nIndex, vPos, rRot, 0x20);
}


void GalaxionWeapon::WriteAttack(HMESSAGEWRITE hWrite)
{
	DVector vPos;
	g_pClientShell->GetCameraPos(&vPos);
	Rotation rRot;
	g_pClientShell->GetCameraRotation(&rRot);
	DVector vDir;
	rRot.GetForward(&vDir);

	g_pClientDE->WriteToMessageVector(hWrite, &vPos);
	g_pClientDE->WriteToMessageVector(hWrite, &vDir);
}


GalaxionShot::GalaxionShot(ObjectRef &object) : Shot(object)
{
	m_pVortex = 0;
	m_pBeam = 0;
}


GalaxionShot::~GalaxionShot()
{
	if(m_pBeam)
	{
		delete m_pBeam;
		m_pBeam = 0;
	}
	if(m_pVortex)
	{
		delete m_pVortex;
		m_pVortex = 0;
	}
}


void GalaxionShot::Init(va_list args)
{
	ARG_VECTOR(args, m_vStart)
	ARG_VECTOR(args, m_vEnd)
	ARG_VECTOR(args, m_vNormal)
	m_fVortexLength = ARG_FLOAT(args);
	m_fRadius = ARG_FLOAT(args);
}


// A direction at a right angle to vDir. It is horizontal.
static inline DVector GetSide(DVector &vDir)
{
	DVector vSide;
	if(vDir.y == 1.0f || vDir.y == -1.0f)
		VEC_SET(vSide, 1.0f, 0.0f, 0.0f)
	else
		VEC_SET(vSide, vDir.z, 0.0f, -vDir.x)
	return -vSide;
}


bool GalaxionShot::Start(bool bServer)
{
	Rotation rRot;

	DVector vDir = m_vEnd - m_vStart;
	m_fLength = VEC_MAG(vDir);
	Normalize(&vDir);
	DVector vSide = GetSide(vDir);
	DVector vUp;
	CrossVec(&vUp, &vDir, &vSide);
	rRot.Align(&vDir, &vUp);
	m_StartFrame.Set(&m_vStart, &rRot);

	vSide = GetSide(m_vNormal);
	CrossVec(&vUp, &m_vNormal, &vSide);
	rRot.Align(&m_vNormal, &vUp);
	m_EndFrame.Set(&m_vEnd, &rRot);

	m_pBeam = new GalaxionBeam(m_StartFrame, m_fLength, m_fRadius);
	m_pVortex = new GalaxionVortex(m_EndFrame, m_fVortexLength, m_fRadius);
	m_DelayTimer.Start(s_fStartDelayTime);
	return true;
}


void GalaxionShot::UpdateShot(float fTime)
{
	if(m_pBeam && !m_pBeam->Update(fTime))
	{
		if(m_pBeam)
			delete m_pBeam;
		m_pBeam = 0;
	}

	g_TickCounters.Start(g_nGalaxionTicks);
	if(m_pVortex && !m_pVortex->Update(fTime))
	{
		if(m_pVortex)
			delete m_pVortex;
		m_pVortex = 0;
	}
	if(!m_pVortex && !m_pBeam)
		m_bDone = true;
	g_TickCounters.Stop(g_nGalaxionTicks);
}


GalaxionBeam::GalaxionBeam(AimFrame frame, float fLength, float fRadius) : m_Strip(20)
{
	m_Frame = frame;
	m_fLength = fLength;
	m_Timer.Start(s_fStartDelayTime * 1.2f);
	m_fAngle = 0.0f;
	m_Strip.SetSprite(g_Galaxion.m_pSprites[1]);
}


GalaxionBeam::~GalaxionBeam()
{
	m_Strip.DeleteContainer();
}


bool GalaxionBeam::Update(float fTime)
{
	if(m_Timer.IsDone(fTime))
	{
		m_Strip.DeleteContainer();
		return false;
	}

	float fLeft = 1.0f - m_Timer.GetFraction();
	m_Strip.DeleteAll();

	float fAlpha = fLeft * 0.9f;
	m_Strip.m_Corners[0].SetColor(0.7764f, 0.9137f, 0.9568f, fAlpha);
	m_Strip.m_Corners[1].SetColor(0.7764f, 0.9137f, 0.9568f, fAlpha);
	m_Strip.m_Corners[2].SetColor(0.7764f, 0.9137f, 0.9568f, fAlpha);
	m_Strip.m_Corners[3].SetColor(0.7764f, 0.9137f, 0.9568f, fAlpha);

	m_Strip.m_fScaleU = m_fLength * (1.0f / 32.0f);
	m_Strip.m_fU -= fTime * 4.0f;
	if(m_Strip.m_fU < 0.0f)
		m_Strip.m_fU += 1.0f;

	StripRing start;
	start.Set(m_Frame, 10.0f, m_fAngle);
	StripRing end = start;
	end.m_vCenter = m_Frame.m_vPos + m_Frame.m_vForward * m_fLength;
	m_Strip.AddCylinder(&start, &end);

	HLOCALOBJ hContainer = m_Strip.m_hContainer;
	g_pClientDE->SetObjectFlags(hContainer, g_pClientDE->GetObjectFlags(hContainer) | FLAG_SOLIDLIGHT);
	g_pClientDE->SetObjectFlags2(hContainer, g_pClientDE->GetObjectFlags2(hContainer) | 0x10);
	g_pClientDE->SetObjectPos(hContainer, &m_Frame.m_vPos);
	return true;
}


GalaxionVortex::GalaxionVortex(AimFrame frame, float fLength, float fRadius)
{
	m_nParticles = 0;
	m_Frame = frame;
	m_fLength = fLength;
	memset(m_pParticles, 0, sizeof(m_pParticles));
	m_Timer.Start(s_fStartDelayTime);
	m_nState = VORTEX_OPENS;
	m_fRadius = fRadius;
	m_fNextParticle = 0.0f;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | FLAG_SPRITECHROMAKEY | FLAG_NOLIGHT;
	sprintf(create.m_Filename, g_Galaxion.m_pSprites[3]);
	m_Ends[0].m_hObject = MakeObject(&create);
	DVector vPos = m_Frame.m_vPos;
	vPos = frame.m_vPos + frame.m_vForward;
	g_pClientDE->SetObjectPos(m_Ends[0], &vPos);
	m_rEnds[0] = frame.m_rRot;
	g_pClientDE->SetObjectRotation(m_Ends[0], &m_rEnds[0]);

	create.Clear();
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | FLAG_SPRITECHROMAKEY | FLAG_NOLIGHT;
	sprintf(create.m_Filename, g_Galaxion.m_pSprites[4]);
	m_Ends[1].m_hObject = MakeObject(&create);
	g_pClientDE->SetObjectPos(m_Ends[1], &vPos);
	m_rEnds[1] = frame.m_rRot;
	g_pClientDE->SetObjectRotation(m_Ends[1], &m_rEnds[1]);

	create.Clear();
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | FLAG_NOLIGHT;
	sprintf(create.m_Filename, g_Galaxion.m_pSprites[5]);
	m_Ends[2].m_hObject = MakeObject(&create);
	g_pClientDE->SetObjectPos(m_Ends[2], &vPos);
	m_rEnds[2] = frame.m_rRot;
	g_pClientDE->SetObjectRotation(m_Ends[2], &m_rEnds[2]);

	SoundInfo sound;
	sound.Play3D(g_Galaxion.m_pSounds[5], &vPos, 1, SOUNDRADIUS_LARGE, 0);
}


GalaxionVortex::~GalaxionVortex()
{
	for(int i=0; i < m_nParticles; i++)
	{
		if(m_pParticles[i])
		{
			delete m_pParticles[i];
			m_pParticles[i] = 0;
		}
	}
	m_nParticles = 0;
	DELETE_OBJECT(m_Ends[0]);
	DELETE_OBJECT(m_Ends[1]);
	DELETE_OBJECT(m_Ends[2]);
}


bool GalaxionVortex::Update(float fTime)
{
	if(m_Timer.IsDone(fTime))
	{
		if(m_nState == VORTEX_CLOSES)
			return false;

		switch(m_nState)
		{
			case VORTEX_OPENS:
			{
				m_nState = VORTEX_OPEN;
				m_Timer.Start(s_fVacuumTime);
				SetObjectScale(m_Ends[0], 4.0f, 4.0f, 4.0f);
				SetObjectScale(m_Ends[1], 4.0f, 4.0f, 4.0f);
				SetObjectScale(m_Ends[2], 4.0f, 4.0f, 4.0f);
				for(int i=0; i < 32; i++)
					UpdateParticles(0.05f);
				break;
			}

			case VORTEX_OPEN:
				m_nState = VORTEX_CLOSES;
				m_Timer.Start(0.5f);
				break;
		}
	}

	float fPart = m_Timer.GetFraction();
	float fLeft = 1.0f - fPart;
	if(m_nState != VORTEX_OPENS)
		UpdateParticles(fTime);

	g_pClientDE->EulerRotateZ(&m_rEnds[0], DEG_TO_RAD(fTime * 100.0f));
	g_pClientDE->SetObjectRotation(m_Ends[0], &m_rEnds[0]);
	float fAngle = DEG_TO_RAD(fTime * -100.0f);
	g_pClientDE->EulerRotateZ(&m_rEnds[1], fAngle);
	g_pClientDE->SetObjectRotation(m_Ends[1], &m_rEnds[1]);
	g_pClientDE->EulerRotateZ(&m_rEnds[2], fAngle);
	g_pClientDE->SetObjectRotation(m_Ends[2], &m_rEnds[2]);

	switch(m_nState)
	{
		case VORTEX_OPENS:
		{
			float fScale = fPart * 4.0f;
			SetObjectScale(m_Ends[0], fScale, fScale, fScale);
			SetObjectScale(m_Ends[1], fScale, fScale, fScale);
			SetObjectScale(m_Ends[2], fScale, fScale, fScale);
			break;
		}

		case VORTEX_CLOSES:
		{
			float fScale = fLeft * 4.0f;
			SetObjectScale(m_Ends[0], fScale, fScale, fScale);
			SetObjectScale(m_Ends[1], fScale, fScale, fScale);
			SetObjectScale(m_Ends[2], fScale, fScale, fScale);
			g_pClientDE->SetObjectColor(m_Ends[0], 1.0f, 1.0f, 1.0f, fLeft);
			g_pClientDE->SetObjectColor(m_Ends[1], 1.0f, 1.0f, 1.0f, fLeft);
			g_pClientDE->SetObjectColor(m_Ends[2], 1.0f, 1.0f, 1.0f, fLeft);
			break;
		}
	}
	return true;
}


void GalaxionVortex::UpdateParticles(float fTime)
{
	if(m_nState == VORTEX_OPENS)
		return;

	if(m_Timer.IsActive())
	{
		m_fNextParticle -= fTime;
		while(m_fNextParticle < 0.0f)
		{
			// The setting c_DetailParticles.
			int nMax = (int)(g_pSettings->m_Group0a2c[5].m_fValue * 128.0f);
			if(nMax > MAX_VORTEX_PARTICLES)
				nMax = MAX_VORTEX_PARTICLES;
			if(m_nParticles < nMax)
			{
				m_pParticles[m_nParticles] = new VortexParticle(m_Frame, m_fLength, (float)(m_fLength * (1.0f / 256.0f)) * 0.5f);
				m_nParticles++;
			}
			m_fNextParticle += 0.03f;
		}
	}

	for(int i=0; i < m_nParticles; i++)
	{
		if(m_pParticles[i] && !m_pParticles[i]->Update(fTime, m_Timer.GetFraction(), m_nState))
		{
			if(m_pParticles[i])
				delete m_pParticles[i];
			m_pParticles[i] = 0;
			m_nParticles--;
			for(int k=i; k < m_nParticles; k++)
				m_pParticles[k] = m_pParticles[k+1];
			i--;
		}
	}
}


VortexParticle::VortexParticle(AimFrame frame, float fRadius, float fTime)
{
	m_Frame = frame;
	m_fRadius = fRadius;
	m_Timer.Start(fTime);

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY | FLAG_NOLIGHT;
	sprintf(create.m_Filename, g_Galaxion.m_pSprites[2]);
	m_Object.m_hObject = MakeObject(&create);

	m_fAngle = Random(0.0f, 360.0f);
	m_fSpeed = Random(180.0f, 360.0f);
	m_fDist = s_fVacuumRadius;
	float fOffset = (float)(fRadius * (1.0f / 256.0f)) * 10.0f;
	m_vOffset = m_Frame.m_vForward * Random(-fOffset, fOffset);
	m_Unknown84[0] = Random(50.0f, 200.0f);
	m_Unknown84[1] = Random(50.0f, 200.0f);
	m_Unknown84[2] = Random(50.0f, 200.0f);
}


VortexParticle::~VortexParticle()
{
	DELETE_OBJECT(m_Object);
}


bool VortexParticle::Update(float fTime, float fPart, int nState)
{
	float fPartLeft = 1.0f - fPart;
	if(m_Timer.IsDone(fTime))
		return false;

	float fAge = m_Timer.GetFraction();
	float fLeft = 1.0f - fAge;
	float fForward = SinDegrees(fLeft * 90.0f);
	float fSide = SinDegrees(90);

	float fSin = SinDegrees(m_fAngle);
	float fAngle = m_fAngle + 90.0f;
	if(fAngle >= 360.0f)
		fAngle -= 360.0f;
	float fCos = SinDegrees(fAngle);

	float fDist = s_fVacuumRadius;
	if(nState == VORTEX_CLOSES)
		fDist = s_fVacuumRadius * fPartLeft;

	DVector vForward = m_Frame.m_vForward * fForward * m_fRadius * fLeft;
	DVector vRight = m_Frame.m_vRight * fSide * fDist * fSin;
	DVector vUp = m_Frame.m_vUp * fSide * fDist * fCos;
	DVector vPos = m_Frame.m_vPos + vForward + m_vOffset + vRight + vUp;
	g_pClientDE->SetObjectPos(m_Object, &vPos);

	float fAlpha;
	if(nState == VORTEX_CLOSES)
		fAlpha = fPartLeft * 0.2f;
	else
		fAlpha = fPartLeft * 0.4f + 0.2f;
	g_pClientDE->SetObjectColor(m_Object, 1.0f, 1.0f, 1.0f, fAlpha);
	SetScale(2.5f - (fAge + fAge));

	m_fAngle += fTime * m_fSpeed;
	if(m_fAngle >= 360.0f)
		m_fAngle -= 360.0f;
	if(m_fAngle <= 0.0f)
		m_fAngle += 360.0f;
	return true;
}


void VortexParticle::SetScale(float fScale)
{
	DVector vScale;
	VEC_SET(vScale, fScale, fScale, fScale);
	g_pClientDE->SetObjectScale(m_Object, &vScale);
}
