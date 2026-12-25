// CinematicScript.h -- the scripts: files with events, which start at given times.
//
// object.lto 0x100c4510 to 0x100c6920. The names are ours.

#ifndef __CINEMATICSCRIPT_H__
#define __CINEMATICSCRIPT_H__

#include "CinematicEvent.h"
#include "ObjectGroup.h"
#include "SaveGameObject.h"
#include "ScriptCommands.h"

typedef int	(*CompareEventFn)(CCinematicEvent *pEvent1, CCinematicEvent *pEvent2);

struct EventNode
{
						EventNode()			{m_pNext = 0;}

	CCinematicEvent		*m_pEvent;				// +0x00
	EventNode			*m_pNext;				// +0x04
};

class EventList
{
	public:

						EventList()			{m_pFirst = 0; m_nEvents = 0;}
						~EventList()							// 0x100c4c80
						{
							while(m_pFirst)
							{
								EventNode *pNext = m_pFirst->m_pNext;
								delete m_pFirst;
								m_pFirst = pNext;
							}
							m_nEvents = 0;
						}

		void			AddSorted(CCinematicEvent *pEvent, CompareEventFn pfnCompare);	// 0x100c4cb0
		void			AddLast(CCinematicEvent *pEvent);		// 0x100c4da0

		void			AddFirst(CCinematicEvent *pEvent)
		{
			EventNode *pNode = new EventNode;
			pNode->m_pEvent = pEvent;
			pNode->m_pNext = m_pFirst;
			m_pFirst = pNode;
			m_nEvents++;
		}

		EventNode*		GetLast()
		{
			EventNode *pLast = 0;
			for(EventNode *pNode = m_pFirst; pNode; pNode = pNode->m_pNext)
				pLast = pNode;
			return pLast;
		}

		EventNode		*m_pFirst;				// +0x00
		int				m_nEvents;				// +0x04
};

class EventArray : public OwnerPtrList<CCinematicEvent>
{
	public:

		// Makes a new array without items.
		void SetSize(int nMax)
		{
			if(nMax < 1)
				nMax = 1;
			else if(nMax > 10000)
				nMax = 10000;

			m_nMax = nMax;
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
			SetMax(m_nMax);
		}
};

// The size is 0x228.
class CinematicScript
{
	public:

						CinematicScript();						// 0x100c6080
						~CinematicScript();						// 0x100c60d0

		CommandNode*	ParseLine(int *pLine, char *pText, char *pName, float *pTime, EventList *pList, int *pCount);	// 0x100c4550
		bool			Create(char *pName, CommandLineList *pLines);	// 0x100c47a0
		bool			LoadFile(char *pFilename);				// 0x100c4990

		void			Start();								// 0x100c61c0
		void			Update(float fTime);					// 0x100c6260
		bool			IsDone();								// 0x100c6380
		void			PrintDone();							// 0x100c63b0
		void			PrintAborted();							// 0x100c63d0
		static bool		HasName(char *pName, CinematicScript *pScript);	// 0x100c63f0
		void			Clear();								// 0x100c6410
		bool			UsesCamera();							// 0x100c6520
		char*			GetEndingScript();						// 0x100c6530
		void			Save(HMESSAGEWRITE hWrite);				// 0x100c6540
		void			Load(HMESSAGEREAD hRead);				// 0x100c6670

		char*			GetName();

		FixedString<256>	m_Name;				// +0x000
		EventArray		m_Events;				// +0x100: in the order of the time
		int				m_nFrame;				// +0x10c: of the last update
		float			m_fTime;				// +0x110
		int				m_nNext;				// +0x114: the next event to start
		EventArray		m_Running;				// +0x118: it does not own the events
		bool			m_bCamera;				// +0x124
		FixedString<256>	m_EndingScript;		// +0x125: plays after an abort
};

void		ResetScripts();												// 0x100c4fc0
bool		CreateScript(char *pName, CommandLineList *pLines);			// 0x100c5200
void		SkipScript(char *pName);									// 0x100c54f0: the player does not want to see it
bool		IsScriptPlaying(char *pName);								// 0x100c55b0
char*		GetCurrentScript();											// 0x100c5620
void		UpdateScripts(float fTime);									// 0x100c5630
void		DeleteScripts();											// 0x100c5700
void		OnCinematicMessage(HMESSAGEREAD hRead);						// 0x100c5830: from the client
void		AddScriptSaveObjects(ObjectList *pList);					// 0x100c5d40
void		AddLoadedScript(CinematicScript *pScript, bool bPlaying);	// 0x100c5dd0

// The messages to the client.
void		MovePlayerTo(DVector *pPos, bool bLast);					// 0x100c5770
void		TurnPlayerTo(DVector *pPos);								// 0x100c57c0
bool		IsPlayerMoveDone();											// 0x100c5810
void		SendCameraStart();											// 0x100c5880
void		SendCameraPos(DVector *pPos, DRotation *pRot);				// 0x100c58c0
void		SendCameraFOV(float fFOV);									// 0x100c5910
void		SendCameraStop();											// 0x100c5960
void		SetLetterbox(bool bOn);										// 0x100c59a0
void		SetUserInput(bool bOn);										// 0x100c5a10

// The size is 0x5c.
class CCinematicScriptSaveObject : public CSaveGameObject
{
	public:

						CCinematicScriptSaveObject();			// 0x100c5f70
		virtual			~CCinematicScriptSaveObject();			// 0x100c5fb0

		static CCinematicScriptSaveObject*	Create(ObjectCreateStruct *pStruct);	// 0x100c5f20

		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100c5ff0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100c5fc0

		CinematicScript	*m_pScript;				// +0x54
		bool			m_bPlaying;				// +0x58
};

#endif  // __CINEMATICSCRIPT_H__
