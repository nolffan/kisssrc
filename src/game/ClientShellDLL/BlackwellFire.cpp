// BlackwellFire.cpp -- see BlackwellFire.h
//
// cshell.dll 0x2004b180 to 0x2004d030.

#include "BlackwellFire.h"
#include "FireSwarm.h"
#include "MotionMath.h"
#include "Particle.h"
#include "Random.h"

static BlackwellFireCreator	g_BlackwellFires;
static SfxRegister			g_RegisterBlackwellFires(SFX_BLACKWELLFIRE, &g_BlackwellFires);

static EffectList			s_Effects(50);				// 0x20128dc0

#define FIRE_STEP			0.01f



void BlackwellFireCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	int nMessage = g_pClientDE->ReadFromMessageByte(hMessage);
	int nFire = g_pClientDE->ReadFromMessageByte(hMessage);

	if(nMessage == BLACKWELL_EXPLODE || nMessage == BLACKWELL_EXPLODE2)
		Explode(object);
	else if(nFire >= 0 && nFire < MAX_BLACKWELLFIRES)
	{
		if(m_Fires[nFire].m_hObject)
			m_Fires[nFire].HandleMessage(nMessage, hMessage);
		else
			m_Fires[nFire].m_hObject = object.m_hObject;
	}
}


void BlackwellFireCreator::Update(float fTime)
{
	for(int i=0; i < MAX_BLACKWELLFIRES; i++)
	{
		float fLeft = fTime;
		while(fLeft > FIRE_STEP)
		{
			m_Fires[i].Update(FIRE_STEP);
			fLeft -= FIRE_STEP;
		}
		if(fLeft != 0.0f)
			m_Fires[i].Update(fLeft);
	}
	s_Effects.Update(fTime);
}


void BlackwellFireCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < MAX_BLACKWELLFIRES; i++)
	{
		if(m_Fires[i].m_hObject == object.m_hObject)
		{
			m_Fires[i].m_hObject = 0;
			m_Fires[i].Clear();
		}
	}
}


void BlackwellFireCreator::Clear()
{
	for(int i=0; i < MAX_BLACKWELLFIRES; i++)
	{
		if(m_Fires[i].m_hObject)
		{
			m_Fires[i].m_hObject = 0;
			m_Fires[i].Clear();
		}
	}
	s_Effects.DeleteAll();
}


void BlackwellFireCreator::Explode(ObjectRef &object)
{
	ObjectMotionInfo motion;
	motion.m_Object.m_hObject = object.m_hObject;
	Motion *pMotion = CreateObjectMotion(&motion);
	SwarmVisualInfo swarm;
	Visual *pVisual = CreateFireSwarm(swarm, object, 30, 12.0f, 40, 15.0f);

	SmokeTrail *pTrail = new SmokeTrail(&swarm.m_vPos, 0.05f, 20.0f);
	SmokeSpawn *pSmoke = pTrail->GetSmoke();
	pSmoke->m_vVel.z = pSmoke->m_vVel.y = pSmoke->m_vVel.x = 0.0f;
	pSmoke->m_vAccel.z = pSmoke->m_vAccel.y = pSmoke->m_vAccel.x = 0.0f;
	pSmoke->m_fTime = 0.5f;
	pSmoke->m_Filename.Set("sprites\\particles\\FireBall.spr");
	pSmoke->m_vScale.z = pSmoke->m_vScale.y = pSmoke->m_vScale.x = 0.5f;
	pSmoke->m_vEndScale.z = pSmoke->m_vEndScale.y = pSmoke->m_vEndScale.x = 0.125f;
	Particle *pParticle = CreateParticle(pMotion, pVisual, pTrail);
	if(pParticle)
		s_Effects.Add(pParticle);
}


BlackwellFire::BlackwellFire()
{
	m_hObject = 0;
	m_SmokeStrip.SetMax(NUM_FIRE_PUFFS);
	m_SmokeStrip.SetColorMode(0);
	m_SmokeStrip.m_dwObjectFlags = FLAG_SPRITECHROMAKEY;
	m_BurstStrip.SetMax(NUM_BURST_PUFFS);
	m_BurstStrip.SetColorMode(0);
	m_BurstStrip.m_dwObjectFlags = FLAG_SPRITECHROMAKEY;
	m_FountainStrip.SetMax(NUM_BURST_PUFFS);
	m_FountainStrip.SetColorMode(0);
	m_FountainStrip.m_dwObjectFlags = FLAG_SPRITECHROMAKEY;
}


void BlackwellFire::HandleMessage(int nMessage, HMESSAGEREAD hMessage)
{
	switch(nMessage)
	{
		case BLACKWELL_START:
			m_StartTimer.Start(3.133f);
			break;
		case BLACKWELL_SMOKEON:
			m_SmokeTimer.Start(999999.0f);
			break;
		case BLACKWELL_RIBBONS:
			m_SmokeTimer.Start(0.5f);
			m_RibbonTimer.Start(1.0f);
			break;
		case BLACKWELL_POINT:
			g_pClientDE->ReadFromMessageVector(hMessage, &m_vPoint);
			break;
		case BLACKWELL_BURST:
			m_BurstTimer.Start(0.3f);
			break;
		case BLACKWELL_FOUNTAIN:
			m_FountainTimer.Start(0.3f);
			break;
	}
}


void BlackwellFire::Update(float fTime)
{
	g_pClientDE->GetObjectPos(m_hObject, &m_vPos);
	UpdateSmoke(fTime);
	UpdateRibbons(fTime);
	UpdateBurst(fTime);
	UpdateFountain(fTime);
	if(!m_hObject)
	{
		m_SmokeTimer.SetActive(false);
		return;
	}
	m_StartTimer.Update(fTime);
	if(m_StartTimer.IsActive())
		OnStartDone(fTime);
}


void BlackwellFire::Clear()
{
}


void BlackwellFire::OnStartDone(float fTime)
{
}


bool BlackwellFire::UpdateSmoke(float fTime)
{
	int i;
	if(m_SmokeTimer.UpdateActive(fTime))
	{
		for(int n=0; n < 1; n++)
		{
			for(i=0; i < NUM_FIRE_PUFFS; i++)
			{
				if(!m_Smoke[i].IsActive())
					break;
			}
			if(i == NUM_FIRE_PUFFS)
				break;

			DVector vPos = m_vPos;
			vPos.x += Random(-30.0f, 30.0f);
			vPos.y += Random(-60.0f, 60.0f);
			vPos.z += Random(-30.0f, 30.0f);
			DVector vVel, vAccel;
			vVel.x = 0.0f;
			vVel.y = Random(1.0f, 5.0f);
			vVel.z = 0.0f;
			vAccel.x = 0.0f;
			vAccel.y = Random(50.0f, 150.0f);
			vAccel.z = 0.0f;
			float fSpin = Random(128.0f, 256.0f);
			m_Smoke[i].Start(&m_SmokeStrip, i, Random(1.5f, 2.5f), vPos, vVel, vAccel, Random(0.0f, 359.0f), fSpin);
		}
	}

	bool bActive = false;
	for(i=0; i < NUM_FIRE_PUFFS; i++)
	{
		if(m_Smoke[i].IsActive())
		{
			if(m_Smoke[i].Update(fTime))
				bActive = true;
		}
	}
	if(!bActive && m_SmokeStrip.m_nItems)
		m_SmokeStrip.DeleteAll();
	return bActive;
}


bool BlackwellFire::UpdateBurst(float fTime)
{
	int i;
	if(m_BurstTimer.UpdateActive(fTime))
	{
		for(int n=0; n < 4; n++)
		{
			for(i=0; i < NUM_BURST_PUFFS; i++)
			{
				if(!m_Burst[i].IsActive())
					break;
			}
			if(i == NUM_BURST_PUFFS)
				break;

			DVector vPos = m_vPos;
			DVector vVel(Random(-200.0f, 200.0f), Random(-200.0f, 200.0f), Random(-200.0f, 200.0f));
			DVector vAccel(0.0f, 0.0f, 0.0f);
			float fSpin = Random(128.0f, 256.0f);
			m_Burst[i].Start(&m_BurstStrip, i, Random(1.5f, 2.5f), vPos, vVel, vAccel, Random(0.0f, 359.0f), fSpin);
		}
	}

	bool bActive = false;
	for(i=0; i < NUM_BURST_PUFFS; i++)
	{
		if(m_Burst[i].IsActive())
		{
			if(m_Burst[i].Update(fTime))
				bActive = true;
		}
	}
	if(!bActive && m_BurstStrip.m_nItems)
		m_BurstStrip.DeleteAll();
	return bActive;
}


bool BlackwellFire::UpdateFountain(float fTime)
{
	int i;
	if(m_FountainTimer.UpdateActive(fTime))
	{
		for(int n=0; n < 4; n++)
		{
			for(i=0; i < NUM_BURST_PUFFS; i++)
			{
				if(!m_Fountain[i].IsActive())
					break;
			}
			if(i == NUM_BURST_PUFFS)
				break;

			DVector vOffset(Random(-16.0f, 16.0f), 92.0f, Random(-16.0f, 16.0f));
			DVector vPos;
			VEC_ADD(vPos, m_vPos, vOffset);
			DVector vVel(Random(-50.0f, 50.0f), Random(100.0f, 300.0f), Random(-50.0f, 50.0f));
			DVector vAccel(0.0f, 0.0f, 0.0f);
			float fSpin = Random(128.0f, 256.0f);
			m_Fountain[i].Start(&m_FountainStrip, i, Random(1.5f, 2.5f), vPos, vVel, vAccel, Random(0.0f, 359.0f), fSpin);
		}
	}

	bool bActive = false;
	for(i=0; i < NUM_BURST_PUFFS; i++)
	{
		if(m_Fountain[i].IsActive())
		{
			if(m_Fountain[i].Update(fTime))
				bActive = true;
		}
	}
	if(!bActive && m_FountainStrip.m_nItems)
		m_FountainStrip.DeleteAll();
	return bActive;
}


void StripPuff::Start(PolyStrip *pStrip, int nIndex, float fTime, DVector vPos, DVector vVel, DVector vAccel, float fAngle, float fSpin)
{
	m_pStrip = pStrip;
	m_nIndex = nIndex;
	m_Timer.Start(fTime);
	m_fAngle = fAngle;
	m_fSpin = fSpin;
	m_vPos = vPos;
	m_vVel = vVel;
	m_vAccel = vAccel;
	if(!m_pStrip->GetPoly(nIndex))
		m_pStrip->AddPoly("sprites/powerup/demon_blast.spr");
	Update(0.0f);
}


#define PUFF_HALFSIZE		4.0f

bool StripPuff::Update(float fTime)
{
	float fFraction = m_Timer.GetFraction(fTime);
	if(fFraction == 1.0f)
		return false;
	float fAlpha = 1.0f - fFraction;

	StripQuad *pQuad = m_pStrip->GetLine(m_nIndex);
	if(!pQuad)
		return false;

	m_vVel += DVector(fTime * m_vAccel.x, fTime * m_vAccel.y, fTime * m_vAccel.z);
	m_vPos += DVector(fTime * m_vVel.x, fTime * m_vVel.y, fTime * m_vVel.z);
	m_fAngle += fTime * m_fSpin;
	if(m_fAngle >= 360.0f)
		m_fAngle -= 360.0f;

	DVector vAxis, vSide;
	VEC_SET(vAxis, 1.0f, 0.0f, 0.0f);
	RotateVectorY(&vAxis, &vSide, DEG_TO_RAD(m_fAngle));
	pQuad->m_Corners[0].m_vPos = m_vPos - vSide*PUFF_HALFSIZE - DVector(0.0f, PUFF_HALFSIZE, 0.0f);
	pQuad->m_Corners[1].m_vPos = m_vPos + vSide*PUFF_HALFSIZE - DVector(0.0f, PUFF_HALFSIZE, 0.0f);
	pQuad->m_Corners[2].m_vPos = m_vPos - vSide*PUFF_HALFSIZE + DVector(0.0f, PUFF_HALFSIZE, 0.0f);
	pQuad->m_Corners[3].m_vPos = m_vPos + vSide*PUFF_HALFSIZE + DVector(0.0f, PUFF_HALFSIZE, 0.0f);

	StripColor color(1.0f, 1.0f, 1.0f, fAlpha);
	pQuad->m_Corners[0].m_Color = color;
	pQuad->m_Corners[1].m_Color = color;
	pQuad->m_Corners[2].m_Color = color;
	pQuad->m_Corners[3].m_Color = color;
	return true;
}


bool BlackwellFire::UpdateRibbons(float fTime)
{
	int i;
	bool bActive = false;
	if(m_RibbonTimer.UpdateActive(fTime))
	{
		if(!m_NextRibbonTimer.UpdateActive(fTime))
		{
			for(i=0; i < NUM_RISING_RIBBONS; i++)
			{
				if(!m_Ribbons[i].m_Ribbon.IsActive())
					break;
			}
			if(i < NUM_RISING_RIBBONS)
				m_Ribbons[i].Start(m_vPos);
			m_NextRibbonTimer.Start(0.1f);
		}
	}

	for(i=0; i < NUM_RISING_RIBBONS; i++)
	{
		if(m_Ribbons[i].IsActive())
		{
			if(m_Ribbons[i].Update(fTime))
				bActive = true;
		}
	}
	return bActive;
}


RisingRibbon::RisingRibbon()
{
	m_Ribbon.m_Strip.SetMax(40);
	m_Ribbon.m_Strip.m_dwObjectFlags = FLAG_SPRITECHROMAKEY;
	m_Ribbon.m_pSource = this;
	m_Ribbon.m_pSprite = "sprites/weapons/magmacannon/magmatrail.spr";
}


void RisingRibbon::Start(DVector vPos)
{
	m_vPos = vPos;
	m_vPos.x += Random(-30.0f, 30.0f);
	m_vPos.y -= 60.0f;
	m_vPos.z += Random(-30.0f, 30.0f);
	m_fAngle = Random(0.0f, 359.0f);
	m_fSpin = Random(256.0f, 512.0f);
	m_fSpeed = Random(1.0f, 5.0f);
	m_fAccel = Random(600.0f, 1200.0f);
	m_fRadius = Random(-30.0f, 30.0f);
	m_Timer.Start(Random(0.5f, 1.0f));
	m_Ribbon.Create();
	m_Ribbon.Start();
}


bool RisingRibbon::Update(float fTime)
{
	float fFraction = m_Timer.GetFraction(fTime);
	if(fFraction == 1.0f)
	{
		m_Ribbon.Stop();
		m_Ribbon.Remove();
		return false;
	}

	float fAlpha = 1.0f - fFraction;
	m_fSpeed += fTime * m_fAccel;
	m_vPos.y += m_fSpeed * fTime;
	m_fAngle += fTime * m_fSpin;
	if(m_fAngle >= 360.0f)
		m_fAngle -= 360.0f;
	m_Ribbon.m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.Update(fTime);
	return true;
}


#define RIBBON_HALFWIDTH	8.0f

void RisingRibbon::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	DVector vAxisX, vAxisZ, vRight, vForward, vSide;

	VEC_SET(vAxisX, 1.0f, 0.0f, 0.0f);
	VEC_SET(vAxisZ, 0.0f, 0.0f, 1.0f);
	RotateVectorY(&vAxisX, &vRight, DEG_TO_RAD(m_fAngle));
	RotateVectorY(&vAxisZ, &vForward, DEG_TO_RAD(m_fAngle));
	VEC_MULSCALAR(vSide, vRight, RIBBON_HALFWIDTH);
	*pPos1 = m_vPos + vForward*m_fRadius + vSide;
	*pPos2 = m_vPos + vForward*m_fRadius - vSide;
}


// ----------------------------------------------------------------------- //
//	UnusedRibbon   [0x2004cae0 to 0x2004cf20]
//
//	The same as RisingRibbon, but the ribbon has the default number of parts.
//	No function uses it.
// ----------------------------------------------------------------------- //

UnusedRibbon::UnusedRibbon()
{
	m_Ribbon.m_Strip.m_dwObjectFlags = FLAG_SPRITECHROMAKEY;
	m_Ribbon.m_pSource = this;
	m_Ribbon.m_pSprite = "sprites/weapons/magmacannon/magmatrail.spr";
}


void UnusedRibbon::Start(DVector vPos)
{
	m_vPos = vPos;
	m_vPos.x += Random(-30.0f, 30.0f);
	m_vPos.y -= 60.0f;
	m_vPos.z += Random(-30.0f, 30.0f);
	m_fAngle = Random(0.0f, 359.0f);
	m_fSpin = Random(256.0f, 512.0f);
	m_fSpeed = Random(1.0f, 5.0f);
	m_fAccel = Random(600.0f, 1200.0f);
	m_fRadius = Random(-30.0f, 30.0f);
	m_Timer.Start(Random(0.5f, 1.0f));
	m_Ribbon.Create();
	m_Ribbon.Start();
}


bool UnusedRibbon::Update(float fTime)
{
	float fFraction = m_Timer.GetFraction(fTime);
	if(fFraction == 1.0f)
	{
		m_Ribbon.Stop();
		m_Ribbon.Remove();
		return false;
	}

	float fAlpha = 1.0f - fFraction;
	m_fSpeed += fTime * m_fAccel;
	m_vPos.y += m_fSpeed * fTime;
	m_fAngle += fTime * m_fSpin;
	if(m_fAngle >= 360.0f)
		m_fAngle -= 360.0f;
	m_Ribbon.m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.Update(fTime);
	return true;
}


void UnusedRibbon::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	DVector vAxisX, vAxisZ, vRight, vForward, vSide;

	VEC_SET(vAxisX, 1.0f, 0.0f, 0.0f);
	VEC_SET(vAxisZ, 0.0f, 0.0f, 1.0f);
	RotateVectorY(&vAxisX, &vRight, DEG_TO_RAD(m_fAngle));
	RotateVectorY(&vAxisZ, &vForward, DEG_TO_RAD(m_fAngle));
	VEC_MULSCALAR(vSide, vRight, RIBBON_HALFWIDTH);
	*pPos1 = m_vPos + vForward*m_fRadius + vSide;
	*pPos2 = m_vPos + vForward*m_fRadius - vSide;
}
