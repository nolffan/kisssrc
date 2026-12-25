// SceneLights.cpp -- the lights of a scene in the menus.
//
// cshell.dll 0x200262d0 to 0x20027710. The names are ours.

#include <math.h>
#include "SceneLight.h"
#include "Random.h"

#ifndef MATH_PI
#define MATH_PI		3.14159265358979323846f
#endif

// The last arguments of SceneLights::AddNode.
static char		*s_pNode = "Root";		// 0x2010b5cc
static DVector	s_vColor;				// 0x20128580

static void	UpdateHead(SceneLight *pLight, float fTime);	// 0x20027120
static void	UpdateNode(SceneLight *pLight, float fTime);	// 0x200271a0
static void	UpdateFire(SceneLight *pLight, float fTime);	// 0x20027260
static void	UpdatePulse(SceneLight *pLight, float fTime);	// 0x200273d0
static void	UpdateFlash(SceneLight *pLight, float fTime);	// 0x20027460
static void	UpdateFlying(SceneLight *pLight, float fTime);	// 0x200274f0


SceneLight* SceneLights::Add(int nType, HLOCALOBJ hObject, char *pNode, float fRadius, bool bSprite)
{
	int n = m_nLights;
	if(n >= MAX_SCENE_LIGHTS)
		return 0;

	DVector vObject, vNode;
	DRotation rNode;
	VEC_INIT(vNode);
	VEC_INIT(vObject);
	if(pNode && hObject)
	{
		g_pClientDE->GetObjectPos(hObject, &vObject);
		g_pClientDE->GetModelNodeTransform(hObject, pNode, &vNode, &rNode);
	}

	SceneLight *pLight = new SceneLight;
	m_pLights[n] = pLight;
	if(!pLight)
		return 0;

	switch(nType)
	{
		case SCENELIGHT_GRAY:
			pLight->Create(0);
			m_pLights[n]->SetMove(LIGHTMOVE_WITH, hObject);
			m_pLights[n]->SetColor(0.75f, 0.75f, 0.75f);
			m_pLights[n]->SetRadius(fRadius);
			break;
		case SCENELIGHT_PURPLE:
			pLight->Create(0);
			m_pLights[n]->SetMove(LIGHTMOVE_ORBITTIMED, hObject, MATH_PI * 1.25f, MATH_PI * 0.5f, 0.0f);
			m_pLights[n]->SetUpdate(UpdateFlying);
			m_pLights[n]->SetColor(0.5f, 0.0f, 1.0f);
			m_pLights[n]->SetPlace(&vNode, 0.0f, 0.0f, 64.0f);
			m_pLights[n]->SetRadius(0.0f);
			m_pLights[n]->SetPos(&vNode);
			if(bSprite == true)
			{
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/blueflare.spr", 0, FLAG_VISIBLE | FLAG_SPRITECHROMAKEY);
				m_pLights[n]->SetSpriteScale(0.0f, 0.0f, 0.0f);
			}
			break;
		case SCENELIGHT_BLUE:
			pLight->Create(0);
			m_pLights[n]->SetMove(LIGHTMOVE_ORBITTIMED, hObject, MATH_PI * 1.25f, MATH_PI * 0.5f, 0.0f);
			m_pLights[n]->SetUpdate(UpdateFlying);
			m_pLights[n]->SetColor(0.0f, 0.0f, 1.0f);
			m_pLights[n]->SetPlace(&vNode, 0.0f, 0.0f, 64.0f);
			m_pLights[n]->SetRadius(0.0f);
			m_pLights[n]->SetPos(&vNode);
			if(bSprite == true)
			{
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/blueflare.spr", 0, FLAG_VISIBLE | FLAG_SPRITECHROMAKEY);
				m_pLights[n]->SetSpriteScale(0.0f, 0.0f, 0.0f);
			}
			break;
		case SCENELIGHT_RED:
			pLight->Create(0);
			m_pLights[n]->SetMove(LIGHTMOVE_ORBITTIMED, hObject, MATH_PI, MATH_PI * 2.5f, 0.0f);
			m_pLights[n]->SetColor(1.0f, 0.0f, 0.0f);
			m_pLights[n]->SetPlace(&vNode, 0.0f, 45.0f, 45.0f);
			m_pLights[n]->SetUpdate(UpdateFlying);
			m_pLights[n]->SetRadius(0.0f);
			m_pLights[n]->SetPos(&vNode);
			if(bSprite == true)
			{
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/redflare.spr", 0, FLAG_VISIBLE | FLAG_SPRITECHROMAKEY);
				m_pLights[n]->SetSpriteScale(0.0f, 0.0f, 0.0f);
			}
			break;
		case SCENELIGHT_GREEN:
			pLight->Create(0);
			m_pLights[n]->SetMove(LIGHTMOVE_ORBITTIMED, hObject, MATH_PI * 1.65f, MATH_PI * 0.33f, 0.0f);
			m_pLights[n]->SetColor(0.0f, 1.0f, 0.0f);
			m_pLights[n]->SetPlace(&vNode, 64.0f, 0.0f, 0.0f);
			m_pLights[n]->SetUpdate(UpdateFlying);
			m_pLights[n]->SetRadius(0.0f);
			m_pLights[n]->SetPos(&vNode);
			if(bSprite == true)
			{
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/redflare.spr", 0, FLAG_VISIBLE | FLAG_SPRITECHROMAKEY);
				m_pLights[n]->SetSpriteScale(0.0f, 0.0f, 0.0f);
			}
			break;
		case SCENELIGHT_FLASH:
			pLight->Create(0);
			m_pLights[n]->SetMove(LIGHTMOVE_ORBIT, hObject, 0.0f, MATH_PI, 0.0f);
			m_pLights[n]->SetUpdate(UpdateFlash);
			m_pLights[n]->SetColor(1.0f, 1.0f, 1.0f);
			m_pLights[n]->SetPlace(&vObject, 200.0f, 0.0f, 0.0f);
			m_pLights[n]->SetRadius(fRadius);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/redflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		case SCENELIGHT_HEAD:
			pLight->Create(0);
			m_pLights[n]->SetNode(hObject, "Head");
			m_pLights[n]->SetUpdate(UpdateHead);
			m_pLights[n]->SetColor(1.0f, 0.0f, 0.0f);
			m_pLights[n]->SetPlace(&vObject, 0.0f, 45.0f, 45.0f);
			m_pLights[n]->SetRadius(96.0f);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/redflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		case SCENELIGHT_PULSEBLUE:
			pLight->Create(0);
			m_pLights[n]->SetUpdate(UpdatePulse);
			m_pLights[n]->SetColor(0.0f, 0.0f, 1.0f);
			m_pLights[n]->SetPlace(&vObject, 0.0f, 0.0f, 64.0f);
			m_pLights[n]->SetRadius(fRadius);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/blueflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		case SCENELIGHT_PULSEBLUESIDE:
			pLight->Create(0);
			m_pLights[n]->SetColor(0.0f, 0.0f, 1.0f);
			m_pLights[n]->SetUpdate(UpdatePulse);
			m_pLights[n]->SetPlace(&vObject, 32.0f, 0.0f, 0.0f);
			m_pLights[n]->SetRadius(fRadius);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/blueflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		case SCENELIGHT_PULSEREDSIDE:
			pLight->Create(0);
			m_pLights[n]->SetColor(1.0f, 0.0f, 0.0f);
			m_pLights[n]->SetUpdate(UpdatePulse);
			m_pLights[n]->SetPlace(&vObject, -32.0f, 0.0f, 0.0f);
			m_pLights[n]->SetRadius(fRadius);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/redflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		case SCENELIGHT_WHITE:
			pLight->Create(0);
			m_pLights[n]->SetColor(1.0f, 1.0f, 1.0f);
			m_pLights[n]->SetUpdate(0);
			m_pLights[n]->SetRadius(fRadius);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/whiteflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		case SCENELIGHT_NODE:
			pLight->Create(0);
			m_pLights[n]->SetNode(hObject, s_pNode);
			m_pLights[n]->SetUpdate(UpdatePulse);
			m_pLights[n]->SetColor(s_vColor.x, s_vColor.y, s_vColor.z);
			m_pLights[n]->SetPlace(&vObject, 0.0f, 45.0f, 45.0f);
			m_pLights[n]->SetRadius(96.0f);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/redflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		case SCENELIGHT_FIRE:
			pLight->Create(0);
			m_pLights[n]->SetUpdate(UpdateFire);
			m_pLights[n]->SetColor(1.0f, 0.75f, 0.0f);
			m_pLights[n]->SetPlace(&vObject);
			m_pLights[n]->SetRadius(fRadius);
			if(bSprite == true)
				m_pLights[n]->CreateSprite(OT_SPRITE, "sprites/flares/whiteflare.spr", 0, FLAG_VISIBLE | FLAG_GLOWSPRITE);
			break;
		default:
			return 0;
	}

	m_nTypes[n] = nType;
	m_nLights++;
	return m_pLights[n];
}


SceneLight* SceneLights::AddNode(int nType, HLOCALOBJ hObject, char *pNode, DVector vColor, float fRadius, bool bSprite)
{
	s_pNode = pNode;
	VEC_COPY(s_vColor, vColor);
	return Add(nType, hObject, pNode, fRadius, bSprite);
}


void SceneLights::Update(float fTime)
{
	for(int i=0; i < m_nLights; i++)
		m_pLights[i]->Update(fTime);
}


static void UpdateHead(SceneLight *pLight, float fTime)
{
	float f = 1.0f - Random(0.0f, fTime * 10.0f);

	DVector vColor;
	VEC_MULSCALAR(vColor, pLight->m_vColor, f);
	g_pClientDE->SetObjectColor(pLight->m_hLight, vColor.x, vColor.y, vColor.z, 1.0f);
	UpdateNode(pLight, fTime);
}


// Moves the light and its sprite 16 units behind the node.
static void UpdateNode(SceneLight *pLight, float fTime)
{
	DVector vUp, vRight, vForward;

	g_pCommonLT->GetRotationVectors(pLight->m_rNode, vUp, vRight, vForward);
	VEC_MULSCALAR(vForward, vForward, -16.0f);
	VEC_ADD(pLight->m_vNode, vForward, pLight->m_vNode);
	g_pClientDE->SetObjectPos(pLight->m_hLight, &pLight->m_vNode);
	if(pLight->m_hSprite)
		g_pClientDE->SetObjectPos(pLight->m_hSprite, &pLight->m_vNode);
}


inline void Clamp(float &f, float fMin, float &fMax)
{
	if(f < fMin)
		f = fMin;
	if(fMax < f)
		f = fMax;
}


static void UpdateFire(SceneLight *pLight, float fTime)
{
	pLight->m_fTimer += fTime;
	if(pLight->m_fTimer < pLight->m_fTimer2)
		return;

	DVector vColor;
	float f = Random(0.25f, 1.5f);
	g_pClientDE->GetLightColor(pLight->m_hLight, &vColor.x, &vColor.y, &vColor.z);
	VEC_MULSCALAR(vColor, vColor, f);
	Clamp(vColor.x, pLight->m_vColor.x * 0.25f, pLight->m_vColor.x);
	Clamp(vColor.y, pLight->m_vColor.y * 0.25f, pLight->m_vColor.y);
	Clamp(vColor.z, pLight->m_vColor.z * 0.25f, pLight->m_vColor.z);
	g_pClientDE->SetLightColor(pLight->m_hLight, vColor.x, vColor.y, vColor.z);
	pLight->m_fTimer2 = Random(0.01f, 0.1f);
	pLight->m_fTimer = 0.0f;
}


static void UpdatePulse(SceneLight *pLight, float fTime)
{
	pLight->m_fTimer += fTime * (MATH_PI * 0.5f);
	if(pLight->m_fTimer > MATH_PI)
		pLight->m_fTimer -= MATH_PI;

	float f = (float)sin(pLight->m_fTimer);
	DVector vColor;
	VEC_MULSCALAR(vColor, pLight->m_vColor, f);
	g_pClientDE->SetObjectColor(pLight->m_hLight, vColor.x, vColor.y, vColor.z, 1.0f);
}


static void UpdateFlash(SceneLight *pLight, float fTime)
{
	DVector vColor;

	pLight->m_fTimer += fTime;
	if(pLight->m_fTimer > 0.1f)
	{
		VEC_COPY(vColor, pLight->m_vColor);
		pLight->m_fTimer = 0.0f;
	}
	else
		VEC_SET(vColor, 0.0f, 0.0f, 0.0f);
	g_pClientDE->SetObjectColor(pLight->m_hLight, vColor.x, vColor.y, vColor.z, 1.0f);
}


static void UpdateFlying(SceneLight *pLight, float fTime)
{
	pLight->m_fTimer2 += fTime;
	if(pLight->m_fTimer2 < 2.0f)
		return;

	pLight->m_fTimer += fTime * (MATH_PI * 0.125f);
	if(pLight->m_fTimer > MATH_PI)
		pLight->m_fTimer -= MATH_PI;

	DVector vPos, vObject, vDir;
	g_pClientDE->GetObjectPos(pLight->m_hLight, &vPos);
	g_pClientDE->GetObjectPos(pLight->m_hObject, &vObject);
	VEC_SUB(vDir, vPos, vObject);
	float fInv = VEC_INVMAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fInv);

	float fDist = VEC_MAG(pLight->m_vOffset);
	float f = (float)sin(pLight->m_fTimer);
	if(f < 0.05f && pLight->m_fTimer2 > 3.0f)
		pLight->m_fTimer2 = 0.0f;
	fDist *= f;
	VEC_MULSCALAR(vDir, vDir, fDist);
	VEC_ADD(vPos, vDir, pLight->m_vCenter);

	if(pLight->m_hSprite)
	{
		g_pClientDE->SetObjectPos(pLight->m_hSprite, &vPos);
		float fScale = f * 0.45f + 0.05f;
		if(pLight->m_fTimer2 < 2.0f)
			fScale = 0.0f;
		pLight->SetSpriteScale(fScale, fScale, fScale);
	}
	g_pClientDE->SetLightRadius(pLight->m_hLight, f * 96.0f);
}
