// EventStargrave.cpp -- the events of CStargrave.
//
// object.lto 0x100c1c40 to 0x100c22a0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include <stdlib.h>
#include "CinematicEvent.h"
#include "Print.h"
#include "SaveLoad.h"
#include "Stargrave.h"


class CCinematicEventStargrave_Animate : public CCinematicEvent
{
	public:

						CCinematicEventStargrave_Animate()	{}
						CCinematicEventStargrave_Animate(char *pAnim, float fPause, bool bLoop);
						~CCinematicEventStargrave_Animate()	{}	// 0x100c1d50

		virtual char*	GetName()	{return "CCinematicEventStargrave_Animate";}	// 0x100c1d60
		virtual void	Start();				// 0x100c1dc0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c1f60
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c1fb0

		char		m_Anim[127];		// +0x108
		float		m_fPause;		// +0x188
		bool		m_bLoop;		// +0x18c
};

DECLARE_EVENT(CCinematicEventStargrave_Animate)
REGISTER_COMMAND(CCinematicEventStargrave_Animate, "stargrave_animate")
REGISTER_EVENT(CCinematicEventStargrave_Animate)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStargrave_Animate::CCinematicEventStargrave_Animate   [0x100c1d70]
// ----------------------------------------------------------------------- //
CCinematicEventStargrave_Animate::CCinematicEventStargrave_Animate(char *pAnim, float fPause, bool bLoop)
{
	strncpy(m_Anim, pAnim, sizeof(m_Anim)-1);
	m_Anim[sizeof(m_Anim)-1] = 0;
	m_fPause = fPause;
	m_bLoop = bLoop;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStargrave_Animate::Start   [0x100c1dc0]
// ----------------------------------------------------------------------- //
void CCinematicEventStargrave_Animate::Start()
{
	ObjectList *pList = g_pServerDE->FindNamedObjects("CStargrave0");
	if(!pList)
		return;

	if(pList->m_pFirstLink && pList->m_nInList)
	{
		for(ObjectLink *pLink = pList->m_pFirstLink; pLink; pLink = pLink->m_pNext)
		{
			HOBJECT hObject = pLink->m_hObject;
			CStargrave *pStargrave = CStargrave::FromHandle(hObject);
			if(pStargrave)
			{
				float fPause = m_fPause;
				pStargrave->SetAnim(m_Anim, m_bLoop);
				pStargrave->m_fPauseEnd = g_pServerDE->GetTime() + fPause;
				pStargrave->Pause();
			}
		}
		g_pServerDE->RelinquishList(pList);
		return;
	}

	g_pServerDE->RelinquishList(pList);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventStargrave_Animate   [0x100c1e90]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventStargrave_Animate(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 3)
		PrintAll("%s Wrong number of arguments to command \"Stargrave_Animate\".", pContext);

	float fPause = (float)atof(ppArgs[1]);
	bool bLoop = false;
	if(stricmp(ppArgs[2], "TRUE") == 0 || stricmp(ppArgs[2], "1") == 0)
		bLoop = true;

	return new CCinematicEventStargrave_Animate(ppArgs[0], fPause, bLoop);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStargrave_Animate::Save   [0x100c1f60]
// ----------------------------------------------------------------------- //
void CCinematicEventStargrave_Animate::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Anim);
	SaveFloat(hWrite, m_fPause);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLoop);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStargrave_Animate::Load   [0x100c1fb0]
// ----------------------------------------------------------------------- //
void CCinematicEventStargrave_Animate::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Anim, g_pServerDE->ReadFromMessageString(hRead));
	m_fPause = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bLoop = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}


class CCinematicEventStargrave_EndScript : public CCinematicEvent
{
	public:

						CCinematicEventStargrave_EndScript()	{}
						~CCinematicEventStargrave_EndScript()	{}	// 0x100c2150

		virtual char*	GetName()	{return "CCinematicEventStargrave_EndScript";}	// 0x100c2160
		virtual void	Start();				// 0x100c2170
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c2270
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c2280
};

DECLARE_EVENT(CCinematicEventStargrave_EndScript)
REGISTER_COMMAND(CCinematicEventStargrave_EndScript, "stargrave_endscript")
REGISTER_EVENT(CCinematicEventStargrave_EndScript)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStargrave_EndScript::Start   [0x100c2170]
// ----------------------------------------------------------------------- //
void CCinematicEventStargrave_EndScript::Start()
{
	ObjectList *pList = g_pServerDE->FindNamedObjects("CStargrave0");
	if(!pList)
		return;

	if(pList->m_pFirstLink && pList->m_nInList)
	{
		for(ObjectLink *pLink = pList->m_pFirstLink; pLink; pLink = pLink->m_pNext)
		{
			HOBJECT hObject = pLink->m_hObject;
			CStargrave *pStargrave = CStargrave::FromHandle(hObject);
			if(pStargrave)
				pStargrave->Unpause();
		}
		g_pServerDE->RelinquishList(pList);
		return;
	}

	g_pServerDE->RelinquishList(pList);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventStargrave_EndScript   [0x100c21f0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventStargrave_EndScript(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 0)
		PrintAll("%s Wrong number of arguments to command \"stargrave_endscript\".", pContext);

	return new CCinematicEventStargrave_EndScript;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStargrave_EndScript::Save   [0x100c2270]
// ----------------------------------------------------------------------- //
void CCinematicEventStargrave_EndScript::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStargrave_EndScript::Load   [0x100c2280]
// ----------------------------------------------------------------------- //
void CCinematicEventStargrave_EndScript::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
}
