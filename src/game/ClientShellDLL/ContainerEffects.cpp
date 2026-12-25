// ContainerEffects.cpp -- what the player sees and hears in water, lava and other containers.
//
// cshell.dll 0x200b99b0 to 0x200ba5a0. The names are ours.

#include <math.h>
#include "ContainerEffects.h"
#include "CameraStates.h"
#include "ClientShell.h"
#include "Random.h"
#include "Sound.h"

#define SHAKING		0x3f800000

// The user flag of an object that is a container.
#define USRFLG_CONTAINER	2

static char *s_UnderWaterSounds[] =			// 0x2011dfc8
{
	"sounds/player/playerunderwater1.wav",
	"sounds/player/playerunderwater2.wav"
};

static char *s_SlowUnderWaterSounds[] =		// 0x2011dff0
{
	"sounds/player/playerslowunderwater1.wav",
	"sounds/player/playerslowunderwater2.wav"
};

// A color with a function to add to it.
struct AddColor : public DVector
{
	void Add(float r, float g, float b)		// 0x200ba440
	{
		x += r;
		y += g;
		z += b;
	}
};

// The color is 0 to 1.
inline void SetFog(FogSettings *pFog, char bFog, float fNear, float fFar, DVector vColor,
	char bSkyFog, float fSkyNear, float fSkyFar, char bClipping)		// 0x200ba0f0
{
	pFog->m_bFog = bFog;
	pFog->m_fNear = fNear;
	pFog->m_fFar = fFar;
	pFog->m_vColor.x = vColor.x * 255.0f;
	pFog->m_vColor.y = vColor.y * 255.0f;
	pFog->m_vColor.z = vColor.z * 255.0f;
	pFog->m_bSkyFog = bSkyFog;
	pFog->m_fSkyNear = fSkyNear;
	pFog->m_fSkyFar = fSkyFar;
	pFog->m_bClipping = bClipping;
}


ContainerEffects::ContainerEffects()
{
	Reset();
}


void ContainerEffects::Reset()
{
	for(int i=0; i < NUM_CONTAINER_CODES; i++)
	{
		m_bIn[i] = false;
		m_fEnterTimes[i] = 0.0f;
		m_fLeaveTimes[i] = 0.0f;
	}

	m_bEffects = false;
	m_bAdd = false;
	m_bScale = false;
	m_bFog = false;
	m_fNextSound = 0.0f;
}


void ContainerEffects::Update(HLOCALOBJ *pObjects, int nObjects, DVector *pAdd, DVector *pScale)
{
	int i;

	memset(m_nStates, 0, sizeof(m_nStates));
	memset(m_nCodes, 0, sizeof(m_nCodes));

	float fNow = g_pClientDE->GetTime();

	for(i=0; i < nObjects; i++)
	{
		if(g_pClientDE->GetObjectUserFlags(pObjects[i]) & USRFLG_CONTAINER)
		{
			D_WORD nContainer;
			g_pClientDE->GetContainerCode(pObjects[i], &nContainer);

			int nCode = nContainer;
			m_nCodes[i] = nCode;
			if(!m_bIn[nCode])
			{
				m_nStates[nCode] = CONTAINER_ENTER;
				m_fEnterTimes[nCode] = fNow;
				switch(nCode)
				{
					case CC_COLDWATER:
						StartColdShake();
						break;
					case CC_ELECTRIFIEDWATER:
						StartElectricShake();
						break;
				}
				float fDelay = Random(1.0f, 3.0f);
				m_fNextSound = g_pClientDE->GetTime() + fDelay;
				m_bIn[nCode] = true;
			}
			else
			{
				m_nStates[nCode] = CONTAINER_IN;
			}
		}
	}

	for(i=0; i < NUM_CONTAINER_CODES; i++)
	{
		if(m_bIn[i] == true && m_nStates[i] == CONTAINER_OUT)
		{
			m_nStates[i] = CONTAINER_LEAVE;
			m_fLeaveTimes[i] = fNow;
			switch(i)
			{
				case CC_COLDWATER:
				case CC_ELECTRIFIEDWATER:
					SetCameraShift(0.0f, 0.0f, 0.0f);
					break;
			}
			m_bIn[i] = false;
		}
	}

	m_bEffects = false;
	m_bAdd = false;
	m_bScale = false;
	m_bFog = false;
	pAdd->x = pAdd->y = pAdd->z = 0.0f;
	pScale->x = pScale->y = pScale->z = 0.0f;

	if(nObjects == 0)
		return;

	bool bFound = false;
	for(i=0; i < nObjects; i++)
	{
		int nCode = m_nCodes[i];
		if(nCode)
		{
			bFound = true;
			GetEffects(nCode, pAdd, pScale, &m_Fog);
			UpdateShake(nCode);
			UpdateSound(nCode);
		}
	}

	if(!bFound)
		return;

	if(pAdd->x > 1.0f)
		pAdd->x = 1.0f;
	if(pAdd->y > 1.0f)
		pAdd->y = 1.0f;
	if(pAdd->z > 1.0f)
		pAdd->z = 1.0f;

	if(pAdd->x != g_vZero.x || pAdd->y != g_vZero.y || pAdd->z != g_vZero.z)
		m_bAdd = true;
	if(*pScale != g_vZero)
		m_bScale = true;
	if(m_Fog.m_bFog == 1)
		m_bFog = true;
}


void ContainerEffects::GetEffects(int nCode, DVector *pAdd, DVector *pScale, FogSettings *pFog)
{
	DVector vColor(0.0f, 0.0f, 0.0f);

	pFog->m_bFog = 0;

	switch(nCode)
	{
		case CC_WATER:
		case CC_ELECTRIFIEDWATER:
			((AddColor*)pAdd)->Add(0.0f, 0.1f, 0.35f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 2048.0f, DVector(0.75f, 0.85f, 0.95f), 0, 0.0f, 0.0f, 0);
			break;

		case CC_COLDWATER:
			((AddColor*)pAdd)->Add(0.5f, 0.5f, 0.65f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 2048.0f, DVector(0.9f, 0.9f, 0.9f), 0, 0.0f, 0.0f, 0);
			break;

		case CC_LAVA:
			pScale->Init(0.75f, 0.25f, 0.0f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 512.0f, DVector(0.5f, 0.125f, 0.0f), 0, 0.0f, 0.0f, 0);
			break;

		case CC_SLIME:
			((AddColor*)pAdd)->Add(0.1f, 0.4f, 0.15f);
			pScale->Init(0.1f, 0.33f, 0.1f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 1024.0f, DVector(0.1f, 0.5f, 0.1f), 0, 0.0f, 0.0f, 0);
			break;

		case CC_SOULSOUP:
			pScale->Init(0.75f, 0.25f, 0.75f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 1024.0f, DVector(0.25f, 0.1f, 0.25f), 0, 0.0f, 0.0f, 0);
			break;

		case CC_BLOOD:
			pScale->Init(0.9f, 0.25f, 0.25f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 1024.0f, DVector(0.25f, 0.0f, 0.0f), 0, 0.0f, 0.0f, 0);
			break;

		case CC_QUICKSAND:
			pScale->Init(0.47f, 0.32f, 0.15f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 256.0f, DVector(1.0f, 0.9f, 0.75f), 0, 0.0f, 0.0f, 0);
			break;

		case CC_BOILINGTAR:
		case CC_COLDTAR:
			pScale->Init(0.1f, 0.1f, 0.1f);
			m_bEffects = true;
			SetFog(pFog, 1, 0.0f, 1024.0f, DVector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0.0f, 0);
			break;

		// No class of object.lto is known for these codes.
		case 0x0b:
		case 0x0c:
		case 0x0d:
		case 0x0e:
		case 0x0f:
			((AddColor*)pAdd)->Add(0.0f, 0.25f, 0.5f);
			m_bEffects = true;
			SetFog(pFog, 0, 0.0f, 2048.0f, vColor, 0, 0.0f, 0.0f, 0);
			break;

		case 0x10:
			((AddColor*)pAdd)->Add(0.0f, 0.75f, 0.0f);
			m_bEffects = true;
			SetFog(pFog, 0, 0.0f, 2048.0f, vColor, 0, 0.0f, 0.0f, 0);
			break;

		case 0x12:
		case 0x14:
		case 0x19:
		case 0x1a:
			((AddColor*)pAdd)->Add(0.0f, 0.25f, 0.5f);
			SetFog(pFog, 0, 0.0f, 0.0f, *pAdd, 0, 0.0f, 0.0f, 0);
			break;

		case 0x18:
			((AddColor*)pAdd)->Add(1.0f, 0.0f, 0.0f);
			SetFog(pFog, 0, 0.0f, 0.0f, *pAdd, 0, 0.0f, 0.0f, 0);
			break;
	}
}


// Cold water and electrified water shake the camera at random times.
void ContainerEffects::UpdateShake(int nCode)
{
	float fNow = g_pClientDE->GetTime();

	switch(nCode)
	{
		case CC_COLDWATER:
		case CC_ELECTRIFIEDWATER:
			if(fNow > m_fShakeStart && fNow < m_fShakeEnd)
			{
				m_nShaking = SHAKING;
				float fSize = (float)sin((fNow - m_fShakeStart) / m_fShakeTime * MATH_PI) * m_fShakeSize;
				SetCameraShift(Random(-fSize, fSize), Random(-fSize, fSize), Random(-fSize, fSize));
			}
			else if(m_nShaking == SHAKING)
			{
				SetCameraShift(0.0f, 0.0f, 0.0f);
				if(nCode == CC_COLDWATER)
					StartColdShake();
				else if(nCode == CC_ELECTRIFIEDWATER)
					StartElectricShake();
			}
			break;
	}
}


void ContainerEffects::UpdateSound(int nCode)
{
	float fNow = g_pClientDE->GetTime();

	switch(nCode)
	{
		case CC_WATER:
		case CC_COLDWATER:
		case CC_ELECTRIFIEDWATER:
			if(m_fNextSound <= fNow)
			{
				SoundInfo sound;
				int i = RandomInt(0, 99) >= 50 ? 1 : 0;
				sound.PlayLocal(s_UnderWaterSounds[i], 1, 0);
				m_fNextSound = Random(2.0f, 5.0f) + fNow;
			}
			break;

		case CC_SLIME:
		case CC_SOULSOUP:
		case CC_BOILINGTAR:
		case CC_BLOOD:
			if(m_fNextSound <= fNow)
			{
				SoundInfo sound;
				int i = RandomInt(0, 99) >= 50 ? 1 : 0;
				sound.PlayLocal(s_SlowUnderWaterSounds[i], 1, 0);
				m_fNextSound = Random(2.0f, 5.0f) + fNow;
			}
			break;
	}
}


void ContainerEffects::StartColdShake()
{
	m_nShaking = 0;
	float fDelay = Random(0.1f, 3.0f);
	m_fShakeStart = g_pClientDE->GetTime() + fDelay;
	m_fShakeEnd = Random(0.5f, 3.0f) + m_fShakeStart;
	m_fShakeTime = m_fShakeEnd - m_fShakeStart;
	m_fShakeSize = Random(0.01f, 0.02f);
}


void ContainerEffects::StartElectricShake()
{
	m_nShaking = 0;
	float fDelay = Random(0.25f, 0.75f);
	m_fShakeStart = g_pClientDE->GetTime() + fDelay;
	m_fShakeEnd = Random(0.5f, 1.0f) + m_fShakeStart;
	m_fShakeTime = m_fShakeEnd - m_fShakeStart;
	m_fShakeSize = Random(0.05f, 0.075f);
}
