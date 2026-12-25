// CameraSway.cpp -- the colors that the camera adds to the view.
//
// cshell.dll 0x200b72d0 to 0x200b7ec0. The names are ours.

#include "CameraSway.h"
#include "ColorCurve.h"
#include "Settings.h"

#define FLASHES_ON()	((DBYTE)(int)g_pSettings->m_Group0a2c[6].m_fValue)

static ColorCurve	s_ViewCurve;		// 0x201c5938: the color at the start of a level

// It adds the points to the curve before the game starts.
class ViewCurvePoints
{
	public:

		ViewCurvePoints();				// 0x200b7330
};

static ViewCurvePoints	s_ViewCurvePoints;		// 0x201c5930


ViewCurvePoints::ViewCurvePoints()
{
	s_ViewCurve.AddPoint(0.0f, 0.4f, 0.4f, 0.4f);
	s_ViewCurve.AddPoint(0.2f, 0.5f, 0.5f, 0.5f);
	s_ViewCurve.AddPoint(0.7f, 0.4f, 0.4f, 0.4f);
	s_ViewCurve.AddPoint(1.2f, 0.1f, 0.1f, 0.1f);
	s_ViewCurve.AddPoint(2.0f, 0.0f, 0.0f, 0.0f);
}


CameraSway::CameraSway()
{
	m_fDamageTime = 0.75f;
	m_fDamageStart = 0.0f;
	m_fDamageLeft = 0.0f;
	VEC_INIT(m_vDamage);
	m_fPickupStart = 0.0f;
	m_fPickupLeft = 0.0f;
	VEC_INIT(m_vPickup);
	m_bContainer = false;
	VEC_INIT(m_vContainer);
	m_bStop = false;
	m_fPickupTime = 0.25f;
	m_fCurveTime = 100.0f;
}


void CameraSway::ReadDamage(HMESSAGEREAD hRead)
{
	DBYTE nDamage = g_pClientDE->ReadFromMessageByte(hRead);
	AddDamage(nDamage);
}


void CameraSway::AddDamage(DBYTE nDamage)
{
	m_vDamage.x += (float)nDamage * (1.0f/256.0f);
	if(m_vDamage.x > 1.0f)
		m_vDamage.x = 1.0f;
	m_vDamage.y = 0.0f;
	m_vDamage.z = 0.0f;
	m_fDamageLeft = m_fDamageStart = m_fDamageTime;
	m_fDamageSize = m_vDamage.x;
}


void CameraSway::ReadPickup(HMESSAGEREAD hRead)
{
	DBYTE nSize = g_pClientDE->ReadFromMessageByte(hRead);
	StartPickup(nSize);
}


void CameraSway::StartPickup(DBYTE nSize)
{
	if(FLASHES_ON())
	{
		m_vPickup.x = 0.0f;
		m_vPickup.y = 0.0f;
		m_vPickup.z = (float)nSize * (1.0f/512.0f);
		m_fPickupLeft = m_fPickupTime;
	}
}


void CameraSway::SetContainerColor(DVector *pColor)
{
	m_vContainer = *pColor;
	m_bContainer = true;
}


void CameraSway::AddFlash(DVector vColor, float fTime)
{
	if(FLASHES_ON())
	{
		int i;
		for(i=0; i < NUM_VIEW_FLASHES; i++)
		{
			if(!m_Flashes[i].IsOn())
				break;
		}
		if(i < NUM_VIEW_FLASHES)
			m_Flashes[i].Start(vColor, fTime);
	}
}


void CameraSway::StartCurve()
{
	m_fCurveTime = 0.0f;
}


void CameraSway::StartFlash(float fTime, DVector vColor)
{
	if(FLASHES_ON())
	{
		m_FlashTimer.Start(fTime);
		m_vFlash = vColor;
	}
}


void CameraSway::StartFlashScaled(float fTime, float r, float g, float b)
{
	StartFlash(fTime, DVector(r, g, b));
}


void CameraSway::Update(HLOCALOBJ hCamera, float fTime)
{
	if(m_bStop == true)
	{
		g_pClientDE->SetCameraLightAdd(hCamera, &g_vZero);
		return;
	}

	if(m_fDamageLeft > 0.0f)
	{
		m_vDamage.x -= m_vDamage.x / m_fDamageLeft * fTime;
		m_fDamageLeft -= fTime;
		if(m_vDamage.x <= 0.0f || m_fDamageLeft <= 0.0f)
		{
			m_vDamage.x = 0.0f;
			m_fDamageLeft = 0.0f;
		}
	}

	if(m_fPickupLeft > 0.0f)
	{
		m_vPickup.z -= m_vPickup.z / m_fPickupLeft * fTime;
		m_fPickupLeft -= fTime;
		if(m_vPickup.z <= 0.0f || m_fPickupLeft <= 0.0f)
		{
			m_vPickup.z = 0.0f;
			m_fPickupLeft = 0.0f;
		}
	}

	if(!m_bContainer)
		VEC_INIT(m_vContainer);

	DVector vFlash(0.0f, 0.0f, 0.0f);
	if(m_FlashTimer.IsActive() && !m_FlashTimer.IsDone(fTime))
		vFlash = m_vFlash * (1.0f - m_FlashTimer.GetFraction());

	DVector vCurve;
	s_ViewCurve.Get(m_fCurveTime, &vCurve);

	DVector vColor;
	VEC_ADD(vColor, m_vDamage, m_vContainer);
	VEC_ADD(vColor, vColor, m_vPickup);
	VEC_ADD(vColor, vColor, vCurve);
	VEC_ADD(vColor, vColor, vFlash);

	DVector vFlashes(0.0f, 0.0f, 0.0f);
	for(int i=0; i < NUM_VIEW_FLASHES; i++)
	{
		if(m_Flashes[i].IsOn())
		{
			DVector vOne;
			m_Flashes[i].GetColor(&vOne);
			vFlashes += vOne;
			m_Flashes[i].Update(fTime);
		}
	}

	// The flashes together are not more than half of the light.
	float fScale = 1.0f;
	if(vFlashes.x > 0.5f)
		fScale = 0.5f / vFlashes.x;
	if(vFlashes.y > 0.5f)
	{
		float f = 0.5f / vFlashes.y;
		if(f < fScale)
			fScale = f;
	}
	if(vFlashes.z > 0.5f)
	{
		float f = 0.5f / vFlashes.z;
		if(f < fScale)
			fScale = f;
	}
	VEC_MULSCALAR(vFlashes, vFlashes, fScale);
	vColor += vFlashes;

	if(vColor.x < 0.0f)
		vColor.x = 0.0f;
	else if(vColor.x > 1.0f)
		vColor.x = 1.0f;
	if(vColor.y < 0.0f)
		vColor.y = 0.0f;
	else if(vColor.y > 1.0f)
		vColor.y = 1.0f;
	if(vColor.z < 0.0f)
		vColor.z = 0.0f;
	else if(vColor.z > 1.0f)
		vColor.z = 1.0f;

	g_pClientDE->SetCameraLightAdd(hCamera, &vColor);
	m_fCurveTime += fTime;
}


void CameraSway::Save(HMESSAGEWRITE hWrite)
{
	for(int i=0; i < NUM_VIEW_FLASHES; i++)
		m_Flashes[i].Save(hWrite);

	g_pClientDE->WriteToMessageVector(hWrite, &m_vDamage);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fDamageTime);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fDamageLeft);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fDamageStart);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fDamageSize);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vPickup);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fPickupTime);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fPickupLeft);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fPickupStart);
	g_pClientDE->WriteToMessageByte(hWrite, m_bContainer);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vContainer);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vFlash);
	m_FlashTimer.Save(hWrite);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fCurveTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CameraSway::Load   [0x200b7ca0]
//
//	NOTE:		RETAIL BUG: it writes m_FlashTimer to the message that it reads
//				from. The timer and m_fCurveTime are then wrong.
// ----------------------------------------------------------------------- //

void CameraSway::Load(HMESSAGEREAD hRead)
{
	for(int i=0; i < NUM_VIEW_FLASHES; i++)
		m_Flashes[i].Load(hRead);

	g_pClientDE->ReadFromMessageVector(hRead, &m_vDamage);
	m_fDamageTime = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fDamageLeft = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fDamageStart = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fDamageSize = g_pClientDE->ReadFromMessageFloat(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vPickup);
	m_fPickupTime = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fPickupLeft = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fPickupStart = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&m_bContainer = g_pClientDE->ReadFromMessageByte(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vContainer);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vFlash);
	m_FlashTimer.Save((HMESSAGEWRITE)hRead);
	m_fCurveTime = g_pClientDE->ReadFromMessageFloat(hRead);
}


// ----------------------------------------------------------------------- //
//	ViewFlash   [0x200b7dc0 to 0x200b7ec0]
// ----------------------------------------------------------------------- //

void ViewFlash::Start(DVector vColor, float fTime)
{
	m_vColor = vColor;
	m_Timer.Start(fTime);
}


void ViewFlash::GetColor(DVector *pColor)
{
	*pColor = m_vColor * m_Timer.GetFractionLeft();
}


void ViewFlash::Update(float fTime)
{
	m_Timer.Update(fTime);
}


bool ViewFlash::IsOn()
{
	return m_Timer.IsActive();
}


void ViewFlash::Save(HMESSAGEWRITE hWrite)
{
	m_Timer.Save(hWrite);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vColor);
}


void ViewFlash::Load(HMESSAGEREAD hRead)
{
	m_Timer.Load(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vColor);
}
