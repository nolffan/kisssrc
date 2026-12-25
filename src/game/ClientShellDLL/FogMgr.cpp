// FogMgr.cpp -- the fog of the world.
//
// cshell.dll 0x200d27b0 to 0x200d3250. The names are ours.

#include "FogMgr.h"
#include "ClientShell.h"
#include "ConVar.h"
#include "ContainerEffects.h"
#include "DisplayMgr.h"
#include "FormatString.h"
#include "Settings.h"

FogMgr	g_FogMgr;


FogSettings::FogSettings()
{
	m_bFog = 1;
	m_fNear = 0.0f;
	m_fFar = 8192.0f;
	m_vColor.x = 0.5f;
	m_vColor.y = 0.5f;
	m_vColor.z = 0.5f;
	m_bSkyFog = 1;
	m_fSkyNear = 0.0f;
	m_fSkyFar = 8192.0f;
	m_bClipping = 0;
}


FogMgr::FogMgr()
{
	m_fTime = 0.0f;
	m_bLoaded = false;
}


FogMgr::~FogMgr()
{
}


void FogMgr::ReadVars()
{
	if(m_bLoaded == true)
	{
		m_bLoaded = false;
		return;
	}

	FogSettings fog;

	if(!g_pSettings->IsOn(&g_pSettings->m_Group1be4[11]))
	{
		fog.m_bFog = 0;
		Set(&fog);
		return;
	}

	if(GetVarFloat("ServerEnableFog") == 0.0f)
	{
		fog.m_bFog = 0;
		Set(&fog);
		return;
	}

	fog.m_bFog = 1;
	fog.m_fNear = GetVarFloat("ServerFogNearZ");
	fog.m_fFar = GetVarFloat("ServerFogFarZ");
	fog.m_vColor.x = GetVarFloat("ServerFogR");
	fog.m_vColor.y = GetVarFloat("ServerFogG");
	fog.m_vColor.z = GetVarFloat("ServerFogB");

	if(GetVarFloat("ServerSkyFog") != 0.0f)
	{
		fog.m_bSkyFog = 1;
		fog.m_fSkyNear = GetVarFloat("ServerSkyFogNearZ");
		fog.m_fSkyFar = GetVarFloat("ServerSkyFogFarZ");
	}
	else
	{
		fog.m_bSkyFog = 0;
	}

	fog.m_bClipping = GetVarFloat("FogClipping") != 0.0f;
	Set(&fog);
}


void FogMgr::Apply(FogSettings *pFog)
{
	char text[256];
	text[0] = 0;

	FormatString(text, "FogEnable %d", pFog->m_bFog);
	g_pCommonLT->RunConsoleString(text);

	if(pFog->m_bFog == 0)
	{
		if(g_pClientShell->m_pDisplay)
			g_pClientShell->m_pDisplay->SetClearColor(0.0f, 0.0f, 0.0f);
		return;
	}

	FormatString(text, "FogNearZ %d", (int)pFog->m_fNear);
	g_pCommonLT->RunConsoleString(text);
	FormatString(text, "FogFarZ %d", (int)pFog->m_fFar);
	g_pCommonLT->RunConsoleString(text);

	float fRed = pFog->m_vColor.x;
	FormatString(text, "FogR %d", (int)fRed);
	g_pCommonLT->RunConsoleString(text);
	float fGreen = pFog->m_vColor.y;
	FormatString(text, "FogG %d", (int)fGreen);
	g_pCommonLT->RunConsoleString(text);
	float fBlue = pFog->m_vColor.z;
	FormatString(text, "FogB %d", (int)fBlue);
	g_pCommonLT->RunConsoleString(text);

	if(g_pClientShell->m_pDisplay)
		g_pClientShell->m_pDisplay->SetClearColor(fRed * (1.0f/256.0f), fGreen * (1.0f/256.0f), fBlue * (1.0f/256.0f));

	FormatString(text, "SkyFog %d", pFog->m_bSkyFog);
	g_pCommonLT->RunConsoleString(text);

	if(pFog->m_bSkyFog == 1)
	{
		FormatString(text, "SkyFogNearZ %d", (int)pFog->m_fSkyNear);
		g_pCommonLT->RunConsoleString(text);
		FormatString(text, "SkyFogFarZ %d", (int)pFog->m_fSkyFar);
		g_pCommonLT->RunConsoleString(text);
	}
}


void FogMgr::Set(FogSettings *pFog)
{
	m_Current = *pFog;
	Apply(pFog);
}


void FogMgr::SetTimed(FogSettings *pFog, float fTime)
{
	if(fTime >= 0.0f)
	{
		if(fTime > MAX_FOG_TIME)
			fTime = MAX_FOG_TIME;

		if(fTime > 0.0f)
		{
			m_Target = *pFog;
			m_fTime = fTime;
			return;
		}
	}

	Set(pFog);
	m_fTime = 0.0f;
}


void FogMgr::Update(float fFrameTime)
{
	if(m_fTime <= 0.0f)
		return;

	if(m_fTime <= fFrameTime)
	{
		if(g_pClientShell->m_pContainers && g_pClientShell->m_pContainers->m_bFog == true)
			return;

		Set(&m_Target);
		m_fTime = 0.0f;
		return;
	}

	float fPart = fFrameTime / m_fTime;
	m_fTime -= fFrameTime;

	m_Current.m_bFog = m_Target.m_bFog;
	if(m_Current.m_bFog)
	{
		m_Current.m_fNear += (m_Target.m_fNear - m_Current.m_fNear) * fPart;
		m_Current.m_fFar += (m_Target.m_fFar - m_Current.m_fFar) * fPart;
		m_Current.m_vColor.x += (m_Target.m_vColor.x - m_Current.m_vColor.x) * fPart;
		m_Current.m_vColor.y += (m_Target.m_vColor.y - m_Current.m_vColor.y) * fPart;
		m_Current.m_vColor.z += (m_Target.m_vColor.z - m_Current.m_vColor.z) * fPart;

		m_Current.m_bSkyFog = m_Target.m_bSkyFog;
		if(m_Current.m_bSkyFog)
		{
			m_Current.m_fSkyNear += (m_Target.m_fSkyNear - m_Current.m_fSkyNear) * fPart;
			m_Current.m_fSkyFar += (m_Target.m_fSkyFar - m_Current.m_fSkyFar) * fPart;
		}
	}

	if(g_pClientShell->m_pContainers && !g_pClientShell->m_pContainers->m_bFog)
		Set(&m_Current);
}


void FogMgr::ReadMessage(HMESSAGEREAD hRead)
{
	FogSettings fog;

	float fTime = g_pClientDE->ReadFromMessageFloat(hRead);

	fog.m_bFog = g_pClientDE->ReadFromMessageByte(hRead);
	if(!fog.m_bFog)
	{
		Set(&fog);
		return;
	}

	fog.m_fNear = g_pClientDE->ReadFromMessageFloat(hRead);
	fog.m_fFar = g_pClientDE->ReadFromMessageFloat(hRead);
	fog.m_vColor.x = g_pClientDE->ReadFromMessageFloat(hRead);
	fog.m_vColor.y = g_pClientDE->ReadFromMessageFloat(hRead);
	fog.m_vColor.z = g_pClientDE->ReadFromMessageFloat(hRead);

	fog.m_bSkyFog = g_pClientDE->ReadFromMessageByte(hRead);
	if(!fog.m_bSkyFog)
	{
		SetTimed(&fog, fTime);
		return;
	}

	fog.m_fSkyNear = g_pClientDE->ReadFromMessageFloat(hRead);
	fog.m_fSkyFar = g_pClientDE->ReadFromMessageFloat(hRead);
	SetTimed(&fog, fTime);
}


static inline void WriteFog(FogSettings *pFog, HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageByte(hWrite, pFog->m_bFog);
	g_pClientDE->WriteToMessageFloat(hWrite, pFog->m_fNear);
	g_pClientDE->WriteToMessageFloat(hWrite, pFog->m_fFar);
	g_pClientDE->WriteToMessageVector(hWrite, &pFog->m_vColor);
	g_pClientDE->WriteToMessageByte(hWrite, pFog->m_bSkyFog);
	g_pClientDE->WriteToMessageFloat(hWrite, pFog->m_fSkyNear);
	g_pClientDE->WriteToMessageFloat(hWrite, pFog->m_fSkyFar);
	g_pClientDE->WriteToMessageByte(hWrite, pFog->m_bClipping);
}


static inline void ReadFog(FogSettings *pFog, HMESSAGEREAD hRead)
{
	pFog->m_bFog = g_pClientDE->ReadFromMessageByte(hRead);
	pFog->m_fNear = g_pClientDE->ReadFromMessageFloat(hRead);
	pFog->m_fFar = g_pClientDE->ReadFromMessageFloat(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &pFog->m_vColor);
	pFog->m_bSkyFog = g_pClientDE->ReadFromMessageByte(hRead);
	pFog->m_fSkyNear = g_pClientDE->ReadFromMessageFloat(hRead);
	pFog->m_fSkyFar = g_pClientDE->ReadFromMessageFloat(hRead);
	pFog->m_bClipping = g_pClientDE->ReadFromMessageByte(hRead);
}


void FogMgr::Save(HMESSAGEWRITE hWrite)
{
	WriteFog(&m_Current, hWrite);
	WriteFog(&m_Target, hWrite);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fTime);
}


void FogMgr::Load(HMESSAGEREAD hRead)
{
	ReadFog(&m_Current, hRead);
	ReadFog(&m_Target, hRead);
	m_fTime = g_pClientDE->ReadFromMessageFloat(hRead);
	Apply(&m_Current);
	m_bLoaded = true;
}
