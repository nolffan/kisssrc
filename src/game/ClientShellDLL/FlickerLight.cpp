// FlickerLight.cpp -- see FlickerLight.h
//
// cshell.dll 0x20052530 to 0x20052f10.

#include "FlickerLight.h"
#include "ObjectCreate.h"

static FlickerLightCreator	g_FlickerLights;
static SfxRegister			g_RegisterFlickerLights(SFX_FLICKERLIGHT, &g_FlickerLights);

#define NUM_LIGHTPATTERNS	10

static char *s_pPatterns[NUM_LIGHTPATTERNS] =			// 0x2010daf8
{
	"a",
	"aaaaazzzzz",
	"aaaaaz",
	"az",
	"azzzz",
	"abcdefghijklmnopqrstuvwxyz",
	"zyxwvutsrqponmlkjihgfedcba",
	"acegikmoqsuwywusqomkigeca",
	"iamtheamoebaspellitwithoe",
	"acbhebmiafdl"
};


FlickerLightCreator::~FlickerLightCreator()
{
	DeletePool();
}


void FlickerLightCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vColor;
	char *pPattern;

	DBYTE nFlags = g_pClientDE->ReadFromMessageByte(hMessage);
	if(object.m_hObject)
		g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
	else
		g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageVector(hMessage, &vColor);
	float fRadius = g_pClientDE->ReadFromMessageFloat(hMessage);
	if(nFlags & LIGHTMSG_PATTERN)
		pPattern = g_pClientDE->ReadFromMessageString(hMessage);
	else
	{
		int nPattern = g_pClientDE->ReadFromMessageByte(hMessage);
		if(nPattern >= NUM_LIGHTPATTERNS)
			nPattern = 0;
		pPattern = s_pPatterns[nPattern];
	}

	FlickerLight *pLight = m_pPool->Alloc();
	if(pLight)
		pLight->Setup(object.m_hObject, &vPos, &vColor, fRadius, pPattern, nFlags);
}


void FlickerLightCreator::Update(float fTime)
{
	if(m_nFrame == g_nFrame)
		return;
	m_nFrame = g_nFrame;
	for(FlickerLight *pLight = m_pPool->m_pActive; pLight; pLight = (FlickerLight*)pLight->m_pNextActive)
		pLight->Update(fTime);
}


void FlickerLightCreator::OnObjectRemove(ObjectRef &object)
{
	FlickerLight *pPrev = 0;
	for(FlickerLight *pLight = m_pPool->m_pActive; pLight; pLight = (FlickerLight*)pLight->m_pNextActive)
	{
		if(pLight->m_hObject == object.m_hObject)
			m_pPool->FreeNext(pLight, pPrev);
		else
			pPrev = pLight;
	}
}


void FlickerLight::Setup(HLOCALOBJ hObject, DVector *pPos, DVector *pColor, float fRadius, char *pPattern, DBYTE nFlags)
{
	m_hObject = hObject;
	if(hObject)
		g_pClientDE->GetObjectPos(hObject, pPos);
	m_Light.Create(pPos, pColor, fRadius, pPattern, nFlags);
	m_fNextTime = 0.0f;
}


void FlickerLight::Update(float fTime)
{
	if(m_hObject)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_hObject, &vPos);
		g_pClientDE->SetObjectPos(m_Light.m_hLight, &vPos);
	}
	if(g_pClientDE->GetTime() >= m_fNextTime)
	{
		m_Light.Step(fTime);
		if(m_Light.m_nFlags & LIGHTMSG_FAST)
			m_fNextTime = g_pClientDE->GetTime() + 0.05f;
		else
			m_fNextTime = g_pClientDE->GetTime() + 0.1f;
	}
}


void PatternLight::Create(DVector *pPos, DVector *pColor, float fRadius, char *pPattern, DBYTE nFlags)
{
	VEC_COPY(m_vColor, *pColor);
	m_fRadius = fRadius;
	strncpy(m_Pattern, pPattern, MAX_LIGHTPATTERN-1);
	m_Pattern[MAX_LIGHTPATTERN-1] = 0;
	m_nPos = 0;
	m_nLen = strlen(m_Pattern);
	m_nFlags = nFlags;

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_LIGHT;
	*create.m_pPos = *pPos;
	*create.m_pFlags = 0x41;
	if(nFlags & 0x02)
		*create.m_pFlags |= 0x20;
	if(nFlags & 0x04)
		*create.m_pFlags |= 0x08;
	if(nFlags & 0x80)
		*create.m_pFlags |= 0x10;
	m_hLight = CreateObject(&create);

	float fBright = GetBrightness();
	if(m_nFlags & LIGHTMSG_COLOR)
		g_pClientDE->SetLightColor(m_hLight, fBright * m_vColor.x, fBright * m_vColor.y, fBright * m_vColor.z);
	else
		g_pClientDE->SetLightColor(m_hLight, m_vColor.x, m_vColor.y, m_vColor.z);
	if(m_nFlags & LIGHTMSG_RADIUS)
		g_pClientDE->SetLightRadius(m_hLight, fBright * m_fRadius);
	else
		g_pClientDE->SetLightRadius(m_hLight, m_fRadius);
	g_pClientDE->SetLightRadius(m_hLight, m_fRadius);
}


void PatternLight::Step(float fTime)
{
	m_nPos++;
	if(m_nPos >= m_nLen)
		m_nPos = 0;

	float fBright = GetBrightness();
	if(m_nFlags & LIGHTMSG_COLOR)
		g_pClientDE->SetLightColor(m_hLight, fBright * m_vColor.x, fBright * m_vColor.y, fBright * m_vColor.z);
	if(m_nFlags & LIGHTMSG_RADIUS)
		g_pClientDE->SetLightRadius(m_hLight, fBright * m_fRadius);
}


void PatternLight::Clear()
{
	if(m_hLight)
	{
		g_pClientDE->DeleteObject(m_hLight);
		m_hLight = 0;
	}
}
