// EventTurnPlayer.cpp -- the event that turns the player to a point.
//
// object.lto 0x100bf5f0 to 0x100bfa30. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include <stdlib.h>
#include "CinematicEvent.h"
#include "CinematicPoint.h"
#include "CinematicScript.h"
#include "Print.h"

class CCinematicEventTurnPlayer;
static CCinematicEventTurnPlayer	*s_pTurnPlayer;		// 0x10159d6c


class CCinematicEventTurnPlayer : public CCinematicEvent
{
	public:

						CCinematicEventTurnPlayer()	{}
						CCinematicEventTurnPlayer(char *pPath, int nPoint);
						~CCinematicEventTurnPlayer();	// 0x100bf780

		virtual char*	GetName()	{return "CCinematicEventTurnPlayer";}	// 0x100bf710
		virtual void	Start();				// 0x100bf790
		virtual void	Update(float fTime);	// 0x100bf840
		virtual bool	IsDone();				// 0x100bf880
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bf920
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bf990

		FixedString<16>		m_Path;		// +0x108
		int		m_nPoint;		// +0x118
		bool		m_bDone;		// +0x11c
};

DECLARE_EVENT(CCinematicEventTurnPlayer)
REGISTER_COMMAND(CCinematicEventTurnPlayer, "turn_player")
REGISTER_EVENT(CCinematicEventTurnPlayer)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTurnPlayer::CCinematicEventTurnPlayer   [0x100bf720]
// ----------------------------------------------------------------------- //
CCinematicEventTurnPlayer::CCinematicEventTurnPlayer(char *pPath, int nPoint)
{
	m_Path.Set(pPath);
	m_nPoint = nPoint;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTurnPlayer::~CCinematicEventTurnPlayer   [0x100bf780]
// ----------------------------------------------------------------------- //
CCinematicEventTurnPlayer::~CCinematicEventTurnPlayer()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTurnPlayer::Start   [0x100bf790]
// ----------------------------------------------------------------------- //
void CCinematicEventTurnPlayer::Start()
{
	m_bDone = true;

	CCinematicPoint *pPoint = FindCinematicPoint(m_Path, m_nPoint);
	if(!pPoint)
	{
		PrintAll("%s Could not find cinematic point %s:%d", m_Context.m_Text, m_Path.m_Text, m_nPoint);
		return;
	}

	if(s_pTurnPlayer)
	{
		PrintAll("%s turn_player event started while another was still running.", m_Context.m_Text);
		s_pTurnPlayer->m_bDone = true;
	}
	s_pTurnPlayer = this;
	DVector vPos = *pPoint->GetPos();
	TurnPlayerTo(&vPos);
	m_bDone = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTurnPlayer::Update   [0x100bf840]
// ----------------------------------------------------------------------- //
void CCinematicEventTurnPlayer::Update(float fTime)
{
	if(m_bDone == true)
		return;

	if(IsPlayerMoveDone())
	{
		m_bDone = true;
		if(s_pTurnPlayer == this)
			s_pTurnPlayer = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTurnPlayer::IsDone   [0x100bf880]
// ----------------------------------------------------------------------- //
bool CCinematicEventTurnPlayer::IsDone()
{
	return m_bDone;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTurnPlayer   [0x100bf890]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTurnPlayer(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s wrong number of arguments.", pContext);
		return 0;
	}

	return new CCinematicEventTurnPlayer(ppArgs[0], atoi(ppArgs[1]));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTurnPlayer::Save   [0x100bf920]
// ----------------------------------------------------------------------- //
void CCinematicEventTurnPlayer::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Path);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDone);
	bool bTurns = false;
	if(s_pTurnPlayer == this)
		bTurns = true;
	g_pServerDE->WriteToMessageByte(hWrite, bTurns);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTurnPlayer::Load   [0x100bf990]
// ----------------------------------------------------------------------- //
void CCinematicEventTurnPlayer::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Path.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bDone = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	if(g_pServerDE->ReadFromMessageByte(hRead) == true)
		s_pTurnPlayer = this;
}
