// CinematicEvent.cpp -- the base of the events, and the lists of the commands and of the classes.
//
// object.lto 0x100c3f70 to 0x100c4090 (CCinematicEvent), 0x100c43a0 to 0x100c4510
// (ScriptCommand), 0x100c5a60 to 0x100c5d40 (EventClass).

#include "CinematicEvent.h"

extern ServerDE	*g_pServerDE;


CCinematicEvent::CCinematicEvent()
{
	m_fTime = 0.0f;
}


CCinematicEvent::~CCinematicEvent()
{
}


void CCinematicEvent::SetContext(char *pText)
{
	m_Context.Set(pText);
}


void CCinematicEvent::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageFloat(hWrite, m_fTime);
	g_pServerDE->WriteToMessageString(hWrite, m_Context);
}


void CCinematicEvent::Load(HMESSAGEREAD hRead)
{
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Context.Set(g_pServerDE->ReadFromMessageString(hRead));
}


CommandNode	*g_pFirstCommand;		// 0x1015a098


ScriptCommand::ScriptCommand(char *pName, ParseCommandFn pfnParse)
{
	CommandNode *pNode = new CommandNode;
	pNode->m_Name.Set(pName);
	pNode->m_Name.ToLower();
	pNode->m_pfnParse = pfnParse;
	pNode->m_nType = SCRIPTCMD_NORMAL;
	pNode->m_pNext = g_pFirstCommand;
	g_pFirstCommand = pNode;
}


ScriptCommand::ScriptCommand(char *pName, ParseCommandFn pfnParse, int nType)
{
	CommandNode *pNode = new CommandNode;
	pNode->m_Name.Set(pName);
	pNode->m_Name.ToLower();
	pNode->m_pfnParse = pfnParse;
	pNode->m_nType = nType;
	pNode->m_pNext = g_pFirstCommand;
	g_pFirstCommand = pNode;
}


ScriptCommand::~ScriptCommand()
{
	while(g_pFirstCommand)
	{
		CommandNode *pNext = g_pFirstCommand->m_pNext;
		delete g_pFirstCommand;
		g_pFirstCommand = pNext;
	}
}


typedef int	(*CompareClassFn)(EventClass **ppClass1, EventClass **ppClass2);
typedef int	(*CompareClassNameFn)(EventClass *pClass, char *pName);

// The classes, in the order of the names.
class EventClassList
{
	public:

						EventClassList()		{m_nClasses = 0; m_ppClasses = 0;}
						~EventClassList()
						{
							if(m_ppClasses)
							{
								delete[] m_ppClasses;
								m_ppClasses = 0;
							}
							m_nClasses = 0;
						}

		void			Add(EventClass *pClass, CompareClassFn pfnCompare)
		{
			if(!pClass || !pfnCompare)
				return;

			EventClass **ppNew = new EventClass*[m_nClasses+1];
			int i;
			for(i=0; i < m_nClasses; i++)
			{
				if(pfnCompare(&m_ppClasses[i], &pClass) == 1)
					break;
				ppNew[i] = m_ppClasses[i];
			}
			ppNew[i] = pClass;
			for(; i < m_nClasses; i++)
				ppNew[i+1] = m_ppClasses[i];

			if(m_ppClasses)
			{
				delete[] m_ppClasses;
				m_ppClasses = 0;
			}
			m_ppClasses = ppNew;
			m_nClasses++;
		}

		EventClass*		Find(char *pName, CompareClassNameFn pfnCompare)
		{
			if(!pfnCompare || m_nClasses < 1)
				return 0;

			int nHigh = m_nClasses-1;
			int nLow = 0;
			while(nHigh - nLow > 5)
			{
				int i = (nHigh + nLow) / 2;
				int nResult = pfnCompare(m_ppClasses[i], pName);
				if(nResult == -1)
					nHigh = i-1;
				else if(nResult == 1)
					nLow = i+1;
				else if(nResult == 0)
					return m_ppClasses[i];
			}

			for(int i=nLow; i <= nHigh; i++)
			{
				if(pfnCompare(m_ppClasses[i], pName) == 0)
					return m_ppClasses[i];
			}
			return 0;
		}

		int				m_nClasses;				// +0x00
		EventClass		**m_ppClasses;			// +0x04
};

static EventClassList	*s_pClasses;			// 0x1015a0cc
static bool				s_bClassesMade;			// 0x1015a0d0

static int CompareClasses(EventClass **ppClass1, EventClass **ppClass2);
static int CompareClassName(EventClass *pClass, char *pName);


EventClass::EventClass(char *pName, CreateEventFn pfnCreate)
{
	if(!s_bClassesMade)
	{
		s_bClassesMade = true;
		s_pClasses = new EventClassList;
	}

	m_pName = pName;
	m_pfnCreate = pfnCreate;
	s_pClasses->Add(this, CompareClasses);
}


EventClass::~EventClass()
{
	if(s_pClasses)
	{
		delete s_pClasses;
		s_pClasses = 0;
	}
}


static int CompareClasses(EventClass **ppClass1, EventClass **ppClass2)		// 0x100c5bd0
{
	return strcmp((*ppClass2)->m_pName, (*ppClass1)->m_pName);
}


static int CompareClassName(EventClass *pClass, char *pName)				// 0x100c5c20
{
	return strcmp(pName, pClass->m_pName);
}


CCinematicEvent* CreateCinematicEvent(char *pName)
{
	if(!pName)
		return 0;

	EventClass *pClass = s_pClasses->Find(pName, CompareClassName);
	if(!pClass)
		return 0;
	return pClass->m_pfnCreate();
}
