// TriggerBrushCinematic.cpp -- CTriggerBrushCinematic, a volume that plays a script.
//
// object.lto 0x1002e220 to 0x1002e6a0.

#include "TriggerBrushCinematic.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "ScriptCommands.h"
#include "StrCopy.h"


BEGIN_CLASS(CTriggerBrushCinematic)
	ADD_STRINGPROP_FLAG(script_name, "cinematics\\", 0)
END_CLASS_DEFAULT_FLAGS(CTriggerBrushCinematic, CTriggerBrush, NULL, NULL, 0)


CTriggerBrushCinematic::CTriggerBrushCinematic() : m_bPlayed(false), m_bLoaded(false)
{
}


CTriggerBrushCinematic::~CTriggerBrushCinematic()
{
}


void CTriggerBrushCinematic::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	*pCreate->m_pContainerCode = CC_TRIGGERCINEMATIC;

	if(nType == 1)
	{
		PropReader prop;
		prop.GetString256(m_ScriptName, "script_name");
	}
}


void CTriggerBrushCinematic::InitialUpdate(int nType)
{
	CTriggerBrush::InitialUpdate(nType);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CTriggerBrushCinematic::Update()
{
	if(!m_bLoaded)
	{
		LoadScript(m_ScriptName);
		m_bLoaded = true;
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	}
}


void CTriggerBrushCinematic::Enter(HOBJECT &hObject)
{
	if(m_bPlayed == true)
		return;

	if(IsPlayer(hObject))
	{
		PlayScript(m_ScriptName);
		m_bPlayed = true;
	}
}


void CTriggerBrushCinematic::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_ScriptName);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPlayed);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLoaded);
}


void CTriggerBrushCinematic::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	m_ScriptName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bPlayed = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bLoaded = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
