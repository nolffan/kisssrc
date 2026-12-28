// CinematicScript.cpp -- the scripts: files with events, which start at given times.
//
// object.lto 0x100c4510 to 0x100c5a60 and 0x100c5d40 to 0x100c6920. The names are ours.

#include "CinematicCamera.h"
#include "CinematicScript.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "SaveLoad.h"
#include "FormatString.h"
#include "TextUtil.h"
#include "MsgIds.h"

#define MAX_SCRIPTS			1000
#define MAX_SCRIPT_ARGS		100
#define MAX_SCRIPT_LINE		1024

// The types of MID_CINEMATIC, the first byte of the message.
enum
{
	CINEMATIC_LETTERBOX,
	CINEMATIC_USER_INPUT,
	CINEMATIC_MOVE_PLAYER,
	CINEMATIC_TURN_PLAYER,
	CINEMATIC_CAMERA_START,
	CINEMATIC_CAMERA_POS,
	CINEMATIC_CAMERA_FOV,
	CINEMATIC_CAMERA_STOP,

	// From the client:
	CINEMATIC_MOVE_DONE		= 0x80,
	CINEMATIC_SKIP			= 0x81
};

extern CommandNode	*g_pFirstCommand;		// CinematicEvent.cpp

static CommandNode*	FindCommand(char *pName);


static int CompareEvents(CCinematicEvent *pEvent1, CCinematicEvent *pEvent2)	// 0x100c4510
{
	if(pEvent1->m_fTime < pEvent2->m_fTime)
		return -1;
	if(pEvent1->m_fTime > pEvent2->m_fTime)
		return 1;
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CinematicScript::ParseLine   [0x100c4550]
//	PURPOSE:	Makes the event of a line. Gives the command, or 0.
// ----------------------------------------------------------------------- //
CommandNode* CinematicScript::ParseLine(int *pLine, char *pText, char *pName, float *pTime, EventList *pList, int *pCount)
{
	(*pLine)++;

	int nLen = strlen(pText);
	if(pText[0] == 0 || pText[0] == ';' || pText[0] == '\'' || (pText[0] == '/' && pText[1] == '/') || pText[0] == '\n')
		return 0;

	if(pText[nLen-1] == '\n')
	{
		pText[nLen-1] = 0;
		nLen--;
	}
	if(nLen < 1)
		return 0;

	char *pArgs[MAX_SCRIPT_ARGS];
	int nArgs = ParseArgs(pText, pArgs);
	if(nArgs == 0)
		return 0;
	if(nArgs == 1)
	{
		PrintAll("Script %s(%d): invalid line.", pName, *pLine);
		return 0;
	}

	float fTime;
	if(!ParseUnsignedFloat(pArgs[0], &fTime))
	{
		PrintAll("Script %s(%d): invalid time.", pName, *pLine);
		return 0;
	}

	bool bSort = false;
	if(fTime < *pTime)
	{
		PrintAll("Script %s(%d): out of sequence start time.", pName, *pLine);
		bSort = true;
	}

	CommandNode *pCommand = FindCommand(pArgs[1]);
	if(pCommand)
	{
		ParseCommandFn pfnParse = pCommand->m_pfnParse;
		if(pfnParse)
		{
			char context[256];
			FormatString(context, "Script %s(%d):", pName, *pLine);
			CCinematicEvent *pEvent = pfnParse(context, nArgs-2, &pArgs[2]);
			if(!pEvent)
			{
				PrintAll("%s invalid parameters to command \"%s\"", context, pArgs[1]);
				return 0;
			}

			pEvent->SetContext(context);
			pEvent->SetTime(fTime);
			if(bSort == true)
				pList->AddSorted(pEvent, CompareEvents);
			else
				pList->AddLast(pEvent);
			*pTime = fTime;
			(*pCount)++;
			return pCommand;
		}
	}

	PrintAll("Script %s(%d): unknown command \"%s\"", pName, *pLine, pArgs[1]);
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CinematicScript::Create   [0x100c47a0]
// ----------------------------------------------------------------------- //
bool CinematicScript::Create(char *pName, CommandLineList *pLines)
{
	if(!pName || !pName[0])
		return false;

	Clear();

	char text[MAX_SCRIPT_LINE];
	float fTime = 0.0f;
	EventList list;
	int nEvents = 0;
	int nLine = 0;

	CommandLine *pLine = pLines->m_pFirst;
	if(!pLine)
		return false;

	for(; pLine; pLine = pLine->m_pNext)
	{
		strncpy(text, pLine->m_Text, sizeof(text));
		ParseLine(&nLine, text, pName, &fTime, &list, &nEvents);
	}
	if(nEvents < 1)
		return false;

	m_Events.SetSize(nEvents);
	for(EventNode *pNode = list.m_pFirst; pNode; pNode = pNode->m_pNext)
		m_Events.AddItem(pNode->m_pEvent);

	m_Name.Set(pName);
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CinematicScript::LoadFile   [0x100c4990]
// ----------------------------------------------------------------------- //
bool CinematicScript::LoadFile(char *pFilename)
{
	if(!pFilename || !pFilename[0])
		return false;

	Clear();

	DStream *pStream = 0;
	if(g_pServerDE->OpenFile(pFilename, &pStream) != LT_OK)
	{
		PrintAll("Could not open script file: %s", pFilename);
		return false;
	}
	if(!pStream)
		return false;

	float fTime = 0.0f;
	EventList list;
	int nEvents = 0;
	int nLine = 0;
	char text[MAX_SCRIPT_LINE];

	m_bCamera = false;
	while(pStream->ReadTextLine(text, sizeof(text)) == LT_OK)
	{
		CommandNode *pCommand = ParseLine(&nLine, text, pFilename, &fTime, &list, &nEvents);
		if(pCommand)
		{
			if(pCommand->m_nType == SCRIPTCMD_CAMERA)
				m_bCamera = true;
			else if(pCommand->m_nType == SCRIPTCMD_ENDING)
			{
				// The name follows the data of CCinematicEvent in the event.
				EventNode *pLast = list.GetLast();
				if(pLast)
					m_EndingScript.Set((char*)pLast->m_pEvent + sizeof(CCinematicEvent));
			}
		}
	}
	pStream->Release();

	m_Events.SetSize(nEvents);
	for(EventNode *pNode = list.m_pFirst; pNode; pNode = pNode->m_pNext)
		m_Events.AddItem(pNode->m_pEvent);

	m_Name.Set(pFilename);
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	FindCommand   [0x100c4c00]
//	PURPOSE:	Finds a command, and puts it at the start of the list.
// ----------------------------------------------------------------------- //
static CommandNode* FindCommand(char *pName)
{
	if(!g_pFirstCommand)
		return 0;
	if(stricmp(pName, g_pFirstCommand->m_Name) == 0)
		return g_pFirstCommand;

	CommandNode *pPrev = g_pFirstCommand;
	for(CommandNode *pNode = pPrev->m_pNext; pNode; pNode = pNode->m_pNext)
	{
		if(stricmp(pName, pNode->m_Name) == 0)
		{
			pPrev->m_pNext = pNode->m_pNext;
			pNode->m_pNext = g_pFirstCommand;
			g_pFirstCommand = pNode;
			return pNode;
		}
		pPrev = pNode;
	}
	return 0;
}


void EventList::AddSorted(CCinematicEvent *pEvent, CompareEventFn pfnCompare)
{
	if(!m_pFirst)
	{
		AddFirst(pEvent);
		return;
	}

	EventNode *pNew = new EventNode;
	pNew->m_pEvent = pEvent;
	if(pfnCompare(pEvent, m_pFirst->m_pEvent) < 0)
	{
		pNew->m_pNext = m_pFirst;
		m_pFirst = pNew;
		m_nEvents++;
		return;
	}

	EventNode *pPrev = m_pFirst;
	for(EventNode *pNode = pPrev->m_pNext; pNode; pNode = pNode->m_pNext)
	{
		if(pfnCompare(pNode->m_pEvent, pEvent) > 0)
		{
			pNew->m_pNext = pPrev->m_pNext;
			pPrev->m_pNext = pNew;
			m_nEvents++;
			return;
		}
		pPrev = pNode;
	}
	pPrev->m_pNext = pNew;
	pNew->m_pNext = 0;
	m_nEvents++;
}


void EventList::AddLast(CCinematicEvent *pEvent)
{
	if(!m_pFirst)
	{
		AddFirst(pEvent);
		return;
	}

	EventNode *pNew = new EventNode;
	pNew->m_pEvent = pEvent;
	EventNode *pLast = GetLast();
	pLast->m_pNext = pNew;
	pNew->m_pNext = 0;
	m_nEvents++;
}


static OwnerPtrList<CinematicScript>	s_Scripts;				// 0x1015a0b0
static OwnerPtrList<CinematicScript>	s_Playing;				// 0x1015a0a0
static bool			s_bListChanged;			// 0x1015a0bc: s_Playing changed in an update
static char			*s_pCurrent;			// 0x1015a0c0: the name of the script in the update
static int			s_nFrame;				// 0x1015a0c4
static bool			s_bMoveDone;			// 0x1015a0c8: the client finished to move the player


void ResetScripts()
{
	s_Playing.m_nItems = 0;
	s_Scripts.DeleteAll();
	s_pCurrent = 0;
	s_Scripts.Create(MAX_SCRIPTS);
	s_Playing.Create(MAX_SCRIPTS);
}


CinematicScript* LoadScript(char *pName)
{
	if(!pName || !pName[0])
		return 0;

	CinematicScript *pScript = s_Scripts.Find(pName, CinematicScript::HasName);
	if(pScript)
		return pScript;

	pScript = new CinematicScript;
	if(!pScript->LoadFile(pName))
	{
		PrintAll("Could not load script with name: %s", pName);
#ifdef KISSSRC_MODERN
		delete pScript;
#endif
		return 0;
	}
	if(!s_Scripts.AddItem(pScript))
	{
		PrintAll("Too many scripts loaded.");
		delete pScript;
		return 0;
	}
	return pScript;
}


bool CreateScript(char *pName, CommandLineList *pLines)
{
	if(!pName || !pName[0])
		return false;

	CinematicScript *pScript = s_Scripts.Find(pName, CinematicScript::HasName);
	if(pScript)
		return false;

	pScript = new CinematicScript;
	if(!pScript->Create(pName, pLines))
	{
		PrintAll("Could not create dynamic script: %s", pName);
		return false;
	}
	if(!s_Scripts.AddItem(pScript))
	{
		PrintAll("Too many scripts loaded.");
		delete pScript;
		return false;
	}
	return true;
}


void PlayScript(char *pName)
{
	if(!pName || !pName[0])
		return;
	if(IsScriptPlaying(pName) == true)
		return;

	CinematicScript *pScript = s_Scripts.Find(pName, CinematicScript::HasName);
	if(!pScript)
	{
		PrintAll("Tried to play script \"%s\" without loading it first.", pName);
		return;
	}

	pScript->Start();
	DebugPrintf("Playing Script: %s", pScript->GetName());
	if(pScript->IsDone() == true)
		return;
	if(!s_Playing.AddItem(pScript))
	{
		PrintAll("Error playing back script \"%s\": too many scripts playing.", pName);
		return;
	}
	s_bListChanged = true;
}


void StopScript(char *pName)
{
	for(int i=0; i < s_Playing.m_nItems; i++)
	{
		if(CinematicScript::HasName(pName, s_Playing.Get(i)) == true)
		{
			if(s_Playing.Get(i)->UsesCamera() == true)
			{
				ReleaseCinematicCamera();
				SetLetterbox(false);
				SetUserInput(true);
			}

			char *pEnding = s_Playing.Get(i)->GetEndingScript();
			if(pEnding && pEnding[0])
				PlayScript(pEnding);

			s_Playing.Get(i)->PrintAborted();
			s_Playing.RemoveItem(i);
			s_bListChanged = true;
			return;
		}
	}
}


void SkipScript(char *pName)
{
	for(int i=0; i < s_Playing.m_nItems; i++)
	{
		if(CinematicScript::HasName(pName, s_Playing.Get(i)) == true)
		{
			CinematicScript *pScript = s_Playing.Get(i);
			char *pEnding = pScript->GetEndingScript();
			if(pEnding && pEnding[0] && pScript->UsesCamera() == true)
			{
				ReleaseCinematicCamera();
				SetLetterbox(false);
				SetUserInput(true);
				if(stricmp(pEnding, "none") != 0)
					PlayScript(pEnding);
				s_Playing.RemoveItem(i);
				s_bListChanged = true;
			}
			return;
		}
	}
}


bool IsScriptPlaying(char *pName)
{
	if(!pName || !pName[0])
		return false;
	return s_Playing.Find(pName, CinematicScript::HasName) != 0;
}


char* GetCurrentScript()
{
	return s_pCurrent;
}


void UpdateScripts(float fTime)
{
	s_nFrame++;
	for(int i=0; i < s_Playing.m_nItems; i++)
	{
		CinematicScript *pScript = s_Playing.Get(i);
		if(pScript->m_nFrame == s_nFrame)
			continue;

		pScript->m_nFrame = s_nFrame;
		s_bListChanged = false;
		s_pCurrent = pScript->GetName();
		pScript->Update(fTime);

		// An event can start or stop a script.
		if(s_bListChanged == true)
			i = -1;
		else if(pScript->IsDone() == true)
		{
			pScript->PrintDone();
			s_Playing.RemoveItem(i);
			i--;
		}
	}
	s_pCurrent = 0;
	UpdateCinematicFOV(fTime);
}


void DeleteScripts()
{
	s_Playing.m_nItems = 0;
	s_Scripts.DeleteAll();
}


#define SEND_CINEMATIC(pMsg) \
	g_pServerDE->SendToClient(*pMsg, MID_CINEMATIC, 0, MESSAGE_GUARANTEED); \
	pMsg->Release();


void MovePlayerTo(DVector *pPos, bool bLast)
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_MOVE_PLAYER);
	pMsg->WriteVector(*pPos);
	pMsg->WriteByte(bLast);
	SEND_CINEMATIC(pMsg)
}


void TurnPlayerTo(DVector *pPos)
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_TURN_PLAYER);
	pMsg->WriteVector(*pPos);
	SEND_CINEMATIC(pMsg)
}


bool IsPlayerMoveDone()
{
	if(s_bMoveDone == true)
	{
		s_bMoveDone = false;
		return true;
	}
	return false;
}


void OnCinematicMessage(HMESSAGEREAD hRead)
{
	DBYTE nType = g_pServerDE->ReadFromMessageByte(hRead);
	if(nType == CINEMATIC_MOVE_DONE)
		s_bMoveDone = true;
	else if(nType == CINEMATIC_SKIP)
	{
		char *pName = g_pServerDE->ReadFromMessageString(hRead);
		if(pName && pName[0])
			SkipScript(pName);
	}
}


void SendCameraStart()
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_CAMERA_START);
	SEND_CINEMATIC(pMsg)
}


void SendCameraPos(DVector *pPos, DRotation *pRot)
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_CAMERA_POS);
	pMsg->WriteVector(*pPos);
	pMsg->WriteRotation(*pRot);
	SEND_CINEMATIC(pMsg)
}


void SendCameraFOV(float fFOV)
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_CAMERA_FOV);
	pMsg->WriteFloat(fFOV);
	SEND_CINEMATIC(pMsg)
}


void SendCameraStop()
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_CAMERA_STOP);
	SEND_CINEMATIC(pMsg)
}


void SetLetterbox(bool bOn)
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_LETTERBOX);
	pMsg->WriteByte(bOn);
	if(bOn == true)
	{
		char *pName = GetCurrentScript();
		if(!pName)
			pMsg->WriteString("");
		else
			pMsg->WriteString(pName);
	}
	SEND_CINEMATIC(pMsg)
}


void SetUserInput(bool bOn)
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(CINEMATIC_USER_INPUT);
	pMsg->WriteByte(bOn);
	SEND_CINEMATIC(pMsg)
}


void AddScriptSaveObjects(ObjectList *pList)
{
	for(int i=0; i < s_Scripts.m_nItems; i++)
	{
		CinematicScript *pScript = s_Scripts.Get(i);
		if(pScript)
		{
			ObjectCreate create((DBYTE)OT_NORMAL);
			CCinematicScriptSaveObject *pObject = CCinematicScriptSaveObject::Create(&create);
			if(pObject)
			{
				pObject->m_pScript = pScript;
				pObject->m_bPlaying = IsScriptPlaying(pScript->GetName());
				g_pServerDE->AddObjectToList(pList, pObject->m_hObject);
			}
		}
	}
}


void AddLoadedScript(CinematicScript *pScript, bool bPlaying)
{
	s_Scripts.AddItem(pScript);
	if(bPlaying == true)
		s_Playing.AddItem(pScript);
}


BEGIN_CLASS(CCinematicScriptSaveObject)
END_CLASS_DEFAULT_FLAGS(CCinematicScriptSaveObject, CSaveGameObject, NULL, NULL, CF_HIDDEN)

CCinematicScriptSaveObject* CCinematicScriptSaveObject::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CCinematicScriptSaveObject");
	return (CCinematicScriptSaveObject*)g_pServerDE->CreateObject(hClass, pStruct);
}


CCinematicScriptSaveObject::CCinematicScriptSaveObject()
{
	m_pScript = 0;
	m_bPlaying = false;
}


CCinematicScriptSaveObject::~CCinematicScriptSaveObject()
{
}


void CCinematicScriptSaveObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	if(m_pScript)
	{
		m_pScript->Save(hWrite);
		g_pServerDE->WriteToMessageByte(hWrite, m_bPlaying);
	}
}


void CCinematicScriptSaveObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_pScript = new CinematicScript;
	m_pScript->Load(hRead);
	m_bPlaying = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	AddLoadedScript(m_pScript, m_bPlaying);
}


CinematicScript::CinematicScript()
{
	m_fTime = 0.0f;
	m_nNext = 0;
	m_nFrame = 0;
	m_bCamera = false;
}


CinematicScript::~CinematicScript()
{
	Clear();
}


void CinematicScript::Start()
{
	m_fTime = 0.0f;
	m_nNext = 0;
	m_Running.m_nItems = 0;
	m_Running.SetSize(m_Events.m_nItems);
}


void CinematicScript::Update(float fTime)
{
	for(int i=0; i < m_Running.m_nItems; i++)
	{
		m_Running.Get(i)->Update(fTime);
		if(m_Running.Get(i)->IsDone() == true)
		{
			m_Running.RemoveItem(i);
			i--;
		}
	}

	m_fTime += fTime;
	while(m_nNext < m_Events.m_nItems)
	{
		CCinematicEvent *pEvent = m_Events.Get(m_nNext);
		if(pEvent->m_fTime > m_fTime)
			break;

		pEvent->Start();
		if(!m_Events.Get(m_nNext)->IsDone())
			m_Running.AddItem(m_Events.Get(m_nNext));
		m_nNext++;
	}
}


bool CinematicScript::IsDone()
{
	if(m_nNext >= m_Events.m_nItems && m_Running.m_nItems < 1)
		return true;
	return false;
}


void CinematicScript::PrintDone()
{
	DebugPrintf("Finished script \"%s\" at time %f", m_Name.m_Text, m_fTime);
}


void CinematicScript::PrintAborted()
{
	DebugPrintf("Aborted script \"%s\" at time %f", m_Name.m_Text, m_fTime);
}


bool CinematicScript::HasName(char *pName, CinematicScript *pScript)
{
	return stricmp(pName, pScript->GetName()) == 0;
}


void CinematicScript::Clear()
{
	m_Running.m_nItems = 0;
	m_Running.SetSize(1);
	m_Events.DeleteAll();
	m_Events.SetSize(1);
}


char* CinematicScript::GetName()
{
	return m_Name;
}


bool CinematicScript::UsesCamera()
{
	return m_bCamera;
}


char* CinematicScript::GetEndingScript()
{
	return m_EndingScript;
}


void CinematicScript::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	SaveFloat(hWrite, m_fTime);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nNext);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCamera);
	g_pServerDE->WriteToMessageString(hWrite, m_EndingScript);

	int nEvents = m_Events.m_nItems;
	g_pServerDE->WriteToMessageDWord(hWrite, nEvents);
	int i;
	for(i=0; i < nEvents; i++)
	{
		CCinematicEvent *pEvent = m_Events.Get(i);
		if(pEvent)
		{
			char *pName = pEvent->GetName();
			g_pServerDE->WriteToMessageString(hWrite, pName);
			pEvent->Save(hWrite);
		}
	}

	int nRunning = m_Running.m_nItems;
	g_pServerDE->WriteToMessageDWord(hWrite, nRunning);
	for(i=0; i < nRunning; i++)
	{
		CCinematicEvent *pEvent = m_Running.Get(i);
		if(pEvent)
			g_pServerDE->WriteToMessageDWord(hWrite, m_Events.FindItem(pEvent));
	}
}


void CinematicScript::Load(HMESSAGEREAD hRead)
{
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nNext = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bCamera = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_EndingScript.Set(g_pServerDE->ReadFromMessageString(hRead));

	int nEvents = g_pServerDE->ReadFromMessageDWord(hRead);
	m_Events.SetSize(nEvents);
	m_Running.SetSize(nEvents);
	int i;
	for(i=0; i < nEvents; i++)
	{
		FixedString<256> name;
		name.Set(g_pServerDE->ReadFromMessageString(hRead));
		CCinematicEvent *pEvent = CreateCinematicEvent(name);
		if(!pEvent)
			return;
		pEvent->Load(hRead);
		m_Events.AddItem(pEvent);
	}

	int nRunning = g_pServerDE->ReadFromMessageDWord(hRead);
	for(i=0; i < nRunning; i++)
	{
		int nEvent = g_pServerDE->ReadFromMessageDWord(hRead);
		CCinematicEvent *pEvent = m_Events.Get(nEvent);
		if(pEvent)
			m_Running.AddItem(pEvent);
	}
}
