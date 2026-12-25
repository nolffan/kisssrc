// HeadBob.cpp -- the movement of the camera when the player walks.
//
// cshell.dll 0x200d3780 to 0x200d3990. The names are ours.

#include "HeadBob.h"
#include "ClientShell.h"
#include "TrigTable.h"


HeadBob::HeadBob()
{
}


void HeadBob::Init(float fSizeY, float fRateY, float fSizeX, float fRateX, float fMinSize, float fMaxSize,
	float fMinRate, float fMaxRate, float fMinSpeed, float fMaxSpeed)
{
	m_fAngleY = 0.0f;
	m_fAngleX = 0.0f;
	m_vOffset.x = m_vOffset.y = m_vOffset.z = 0.0f;
	m_fSizeY = fSizeY;
	m_fRateY = fRateY;
	m_fSizeX = fSizeX;
	m_fRateX = fRateX;
	m_fMinSize = fMinSize;
	m_fMaxSize = fMaxSize;
	m_fMinRate = fMinRate;
	m_fMaxRate = fMaxRate;
	m_fMinSpeed = fMinSpeed;
	m_fMaxSpeed = fMaxSpeed;
}


void HeadBob::Update(float fTime, DRotation *pRot, float fSpeed)
{
	if(g_pClientShell->m_nState == CLIENTSTATE_PAUSED)
		return;

	if(fSpeed < m_fMinSpeed)
		fSpeed = m_fMinSpeed;
	if(fSpeed > m_fMaxSpeed)
		fSpeed = m_fMaxSpeed;
	float fPart = (fSpeed - m_fMinSpeed) / (m_fMaxSpeed - m_fMinSpeed);

	m_vOffset.x = m_vOffset.y = m_vOffset.z = 0.0f;

	float fRate = (m_fMaxRate - m_fMinRate) * fPart + m_fMinRate;
	float fMove = fRate * m_fRateY;
	if(g_EyeDrop.m_nState == EyeDrop::DOWN)
		fMove *= 1.5f;
	m_fAngleY += fMove * fTime;
	if(m_fAngleY > g_TrigTable.m_nSize)
		m_fAngleY -= g_TrigTable.m_nSize;

	float fSize = (m_fMaxSize - m_fMinSize) * fPart + m_fMinSize;
	m_vOffset.y = g_TrigTable.m_pSines[(int)m_fAngleY] * (fSize * m_fSizeY);

	fMove = fRate * m_fRateX;
	if(g_EyeDrop.m_nState == EyeDrop::DOWN)
		fMove *= 1.5f;
	m_fAngleX += fMove * fTime;
	if(m_fAngleX > g_TrigTable.m_nSize)
		m_fAngleX -= g_TrigTable.m_nSize;

	float fSin = g_TrigTable.m_pSines[(int)m_fAngleX];
	float fSide = fSize * m_fSizeX;
	if(g_EyeDrop.m_nState == EyeDrop::DOWN)
		fSide *= 1.5f;
	fSide *= fSin;

	DVector vUp, vRight, vForward;
	g_pClientDE->GetRotationVectors(pRot, &vUp, &vRight, &vForward);
	vRight *= fSide;
	m_vOffset += vRight;
}
