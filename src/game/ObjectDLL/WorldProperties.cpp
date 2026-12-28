// WorldProperties.cpp -- WorldProperties, the object with the properties of a level.
//
// object.lto 0x10103c50 to 0x10104ca0. The name of the class is in the retail binary. The
// other names are ours. The object copies the properties to console variables of the server.

#include <stdio.h>
#include <string.h>
#include "WorldProperties.h"
#include "CinematicScript.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "ScriptCommands.h"
#include "ServerShell.h"

#define CONVAR_OWNER		2
#define MAX_MUSIC_ARGS		10

enum
{
	WORLDVAR_BOOL,
	WORLDVAR_FLOAT,
	WORLDVAR_STRING,
	WORLDVAR_VECTOR,
	WORLDVAR_COLOR
};

struct WorldVar
{
	int		m_nType;
	char	*m_pVar;		// the console variable
	char	*m_pProp;		// the property
};

CCinematicEvent*	ParseeventMusic_t(char *pContext, int nArgs, char **ppArgs);	// 0x100bad50

static WorldVar	s_Vars[] =					// 0x1014bcd0
{
	{WORLDVAR_STRING, "MusicDirectory", "MusicDirectory"},
	{WORLDVAR_VECTOR, "Wind", "Wind"},
	{WORLDVAR_FLOAT, "FarZ", "FarZ"},
	{WORLDVAR_FLOAT, "PanSky", "PanSky"},
	{WORLDVAR_BOOL, "PanSkyTexture", "PanSkyTexture"},
	{WORLDVAR_FLOAT, "PanSkyOffsetX", "PanSkyOffsetX"},
	{WORLDVAR_FLOAT, "PanSkyOffsetZ", "PanSkyOffsetZ"},
	{WORLDVAR_FLOAT, "PanSkyScaleX", "PanSkyScaleX"},
	{WORLDVAR_FLOAT, "PanSkyScaleZ", "PanSkyScaleZ"},
	{WORLDVAR_STRING, "EnvironmentMap", "EnvironmentMap"},
	{WORLDVAR_COLOR, "LightScale", "LightScale"},
	{WORLDVAR_STRING, "ServerSoftSky", "SoftSky"},
	{WORLDVAR_BOOL, "FogClipping", "FogClipping"},
	{WORLDVAR_COLOR, "ServerFog", "FogColor"},
	{WORLDVAR_BOOL, "ServerEnableFog", "EnableFog"},
	{WORLDVAR_FLOAT, "ServerFogNearZ", "FogNearZ"},
	{WORLDVAR_FLOAT, "ServerFogFarZ", "FogFarZ"},
	{WORLDVAR_BOOL, "ServerSkyFog", "SkyFog"},
	{WORLDVAR_FLOAT, "ServerSkyFogNearZ", "SkyFogNearZ"},
	{WORLDVAR_FLOAT, "ServerSkyFogFarZ", "SkyFogFarZ"},
	{WORLDVAR_BOOL, "ServerSaturate", "Saturate"},
};

#define NUM_VARS	(sizeof(s_Vars) / sizeof(s_Vars[0]))

static int		s_nObjects;					// 0x10173248


BEGIN_CLASS(WorldProperties)
	ADD_STRINGPROP(MusicDirectory, "")
	ADD_VECTORPROP(Wind)
	ADD_BOOLPROP(EnableFog, 0)
	ADD_COLORPROP(FogColor, 127.0f, 127.0f, 127.0f)
	ADD_REALPROP(FogNearZ, 1.0f)
	ADD_REALPROP(FogFarZ, 5000.0f)
	ADD_REALPROP(FarZ, 5000.0f)
	ADD_BOOLPROP(SkyFog, 0)
	ADD_REALPROP(SkyFogNearZ, 100.0f)
	ADD_REALPROP(SkyFogFarZ, 1000.0f)
	ADD_STRINGPROP(EnvironmentMap, "Textures\\metal2.dtx")
	PROP_DEFINEGROUP(SkyPanning, PF_GROUP1)
	ADD_STRINGPROP_FLAG(PanSkyTexture, "Textures\\SkyPan.dtx", PF_GROUP1)
	ADD_BOOLPROP_FLAG(PanSky, 0, PF_GROUP1)
	ADD_REALPROP_FLAG(PanSkyOffsetX, 10.0f, PF_GROUP1)
	ADD_REALPROP_FLAG(PanSkyOffsetZ, 10.0f, PF_GROUP1)
	ADD_REALPROP_FLAG(PanSkyScaleX, 10.0f, PF_GROUP1)
	ADD_REALPROP_FLAG(PanSkyScaleZ, 10.0f, PF_GROUP1)
	ADD_COLORPROP(LightScale, 255.0f, 255.0f, 255.0f)
	ADD_STRINGPROP(SoftSky, "textures\\environmentmaps\\clouds\\clouds")
	ADD_STRINGPROP(starting_cinematic, "")
	ADD_BOOLPROP(Saturate, 0)
	ADD_BOOLPROP(FogClipping, 0)
END_CLASS_DEFAULT(WorldProperties, CBaseClass, NULL, NULL)


static void SetConVarFloat(char *pName, float fVal)			// 0x10104340
{
	char text[32];
	_snprintf(text, 31, "%.4f", fVal);
	g_pCommonLT->SetConVar2(pName, text, CONVAR_OWNER);
}


static void SetConVarBool(char *pName, bool bVal)			// 0x10104380
{
	if(!bVal)
		g_pCommonLT->SetConVar2(pName, "0.0", CONVAR_OWNER);
	else
		g_pCommonLT->SetConVar2(pName, "1.0", CONVAR_OWNER);
}


static void SaveConVar(HMESSAGEWRITE hWrite, char *pName)	// 0x101043b0
{
	float fVal;
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		fVal = 0.0f;
	else
		fVal = g_pCommonLT->GetVarValueFloat(hVar);
	g_pServerDE->WriteToMessageFloat(hWrite, fVal);
}


static void LoadConVar(HMESSAGEREAD hRead, char *pName)		// 0x101043f0
{
	float fVal = g_pServerDE->ReadFromMessageFloat(hRead);
	SetConVarFloat(pName, fVal);
}


static inline char* GetConVarString(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		return 0;
	return g_pCommonLT->GetVarValueString(hVar);
}


static void SaveConVarString(HMESSAGEWRITE hWrite, char *pName)	// 0x10104420
{
	g_pServerDE->WriteToMessageString(hWrite, GetConVarString(pName));
}


static void LoadConVarString(HMESSAGEREAD hRead, char *pName)	// 0x10104470
{
	char text[128];
	strcpy(text, g_pServerDE->ReadFromMessageString(hRead));
	g_pCommonLT->SetConVar2(pName, text, CONVAR_OWNER);
}


WorldProperties::WorldProperties()
{
}


WorldProperties::~WorldProperties()
{
	s_nObjects--;
}


void WorldProperties::PreCreate(ObjectCreate *pCreate, int nType)
{
	PropReader props;
	char cinematic[256];
	cinematic[0] = 0;

	if(nType != (int)PRECREATE_WORLDFILE)
	{
		g_bStartsWithCamera = false;
		m_StartingCinematic.m_Text[0] = 0;
		return;
	}

	if(props.GetString256(cinematic, "starting_cinematic") == true && cinematic[0])
	{
		memcpy(&m_StartingCinematic, cinematic, sizeof(m_StartingCinematic));
		CinematicScript *pScript = LoadScript(cinematic);
		if(pScript)
			g_bStartsWithCamera = pScript->UsesCamera();
	}

	for(int i=0; i < (int)NUM_VARS; i++)
	{
		PropReader reader;
		WorldVar *pVar = &s_Vars[i];

		switch(pVar->m_nType)
		{
			case WORLDVAR_BOOL:
			{
				bool bVal;
				reader.GetByte((DBYTE*)&bVal, pVar->m_pProp);
				SetConVarBool(pVar->m_pVar, bVal);
				break;
			}

			case WORLDVAR_FLOAT:
			{
				float fVal;
				reader.GetFloat(&fVal, pVar->m_pProp);
				SetConVarFloat(pVar->m_pVar, fVal);
				// Retail has no break here. Refer to RETAIL_BUGS.md.
#ifdef KISSSRC_MODERN
				break;
#endif
			}

			case WORLDVAR_STRING:
			{
				char *pVal;
				reader.GetString(&pVal, pVar->m_pProp);
				g_pCommonLT->SetConVar2(pVar->m_pVar, pVal, CONVAR_OWNER);
				break;
			}

			case WORLDVAR_VECTOR:
			{
				DVector vVal;
				char name[128];
				reader.GetVector(&vVal, pVar->m_pProp);
				_snprintf(name, 127, "%sX", pVar->m_pVar);
				SetConVarFloat(name, vVal.x);
				_snprintf(name, 127, "%sY", pVar->m_pVar);
				SetConVarFloat(name, vVal.y);
				_snprintf(name, 127, "%sZ", pVar->m_pVar);
				SetConVarFloat(name, vVal.z);
				break;
			}

			case WORLDVAR_COLOR:
			{
				DVector vVal;
				char name[128];
				reader.GetVector(&vVal, pVar->m_pProp);
				_snprintf(name, 127, "%sR", pVar->m_pVar);
				SetConVarFloat(name, vVal.x);
				_snprintf(name, 127, "%sG", pVar->m_pVar);
				SetConVarFloat(name, vVal.y);
				_snprintf(name, 127, "%sB", pVar->m_pVar);
				SetConVarFloat(name, vVal.z);
				break;
			}
		}
	}

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(s_Vars[0].m_pVar);
	if(!hVar)
		PlayMusic(0);
	else
		PlayMusic(g_pCommonLT->GetVarValueString(hVar));
}


void WorldProperties::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	s_nObjects++;
	if(s_nObjects > 1)
		PrintAll("More than one WorldProperties object is in the map!!");
}


void WorldProperties::Update()
{
	if(!g_pServerShell->IsMultiplayer() && !m_StartingCinematic.IsEmpty())
		PlayScript(m_StartingCinematic);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


// The property has the name of the song and the parameters of the command "music".
void WorldProperties::PlayMusic(char *pMusic)
{
	int nArgs = 0;
	char *args[MAX_MUSIC_ARGS];
	char text[128];

	strcpy(text, pMusic);
	if(stricmp(text, "transition") != 0)
		strcat(text, " transition measure");

	char *pText = text;
	int i = 0;
	while(*pText && i < MAX_MUSIC_ARGS)
	{
		while(*pText == ' ' && *pText)
		{
			*pText = 0;
			pText++;
		}
		if(pText)
		{
			nArgs++;
			args[i] = pText;
			i++;
			while(*pText != ' ' && *pText)
				pText++;
		}
	}

	if(nArgs >= 3)
	{
		CCinematicEvent *pEvent = ParseeventMusic_t("eventMusic_t created in WorldProperties", nArgs, args);
		if(pEvent)
		{
			pEvent->Start();
			delete pEvent;
		}
	}
}


void WorldProperties::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	for(int i=0; i < (int)NUM_VARS; i++)
	{
		WorldVar *pVar = &s_Vars[i];
		switch(pVar->m_nType)
		{
			case WORLDVAR_BOOL:
			case WORLDVAR_FLOAT:
				SaveConVar(hWrite, pVar->m_pVar);
				break;

			case WORLDVAR_STRING:
				SaveConVarString(hWrite, pVar->m_pVar);
				break;

			case WORLDVAR_VECTOR:
			{
				char name[128];
				_snprintf(name, 127, "%sX", pVar->m_pVar);
				SaveConVar(hWrite, name);
				_snprintf(name, 127, "%sY", pVar->m_pVar);
				SaveConVar(hWrite, name);
				_snprintf(name, 127, "%sZ", pVar->m_pVar);
				SaveConVar(hWrite, name);
				break;
			}

			case WORLDVAR_COLOR:
			{
				char name[128];
				_snprintf(name, 127, "%sR", pVar->m_pVar);
				SaveConVar(hWrite, name);
				_snprintf(name, 127, "%sG", pVar->m_pVar);
				SaveConVar(hWrite, name);
				_snprintf(name, 127, "%sB", pVar->m_pVar);
				SaveConVar(hWrite, name);
				break;
			}
		}
	}
}


void WorldProperties::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	for(int i=0; i < (int)NUM_VARS; i++)
	{
		WorldVar *pVar = &s_Vars[i];
		switch(pVar->m_nType)
		{
			case WORLDVAR_BOOL:
			case WORLDVAR_FLOAT:
				LoadConVar(hRead, pVar->m_pVar);
				break;

			case WORLDVAR_STRING:
				LoadConVarString(hRead, pVar->m_pVar);
				break;

			case WORLDVAR_VECTOR:
			{
				char name[128];
				_snprintf(name, 127, "%sX", pVar->m_pVar);
				LoadConVar(hRead, name);
				_snprintf(name, 127, "%sY", pVar->m_pVar);
				LoadConVar(hRead, name);
				_snprintf(name, 127, "%sZ", pVar->m_pVar);
				LoadConVar(hRead, name);
				break;
			}

			case WORLDVAR_COLOR:
			{
				char name[128];
				_snprintf(name, 127, "%sR", pVar->m_pVar);
				LoadConVar(hRead, name);
				_snprintf(name, 127, "%sG", pVar->m_pVar);
				LoadConVar(hRead, name);
				_snprintf(name, 127, "%sB", pVar->m_pVar);
				LoadConVar(hRead, name);
				break;
			}
		}
	}
}
