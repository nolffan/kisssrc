// EventPlayer.cpp -- the event that gives a command to the player.
//
// object.lto 0x100c1910 to 0x100c1c40. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CharMgr.h"
#include "CinematicEvent.h"
#include "PlayerObj.h"
#include "Print.h"
#include "ServerShell.h"


class CCinematicEventPlayer : public CCinematicEvent
{
	public:

						CCinematicEventPlayer()	{}
						CCinematicEventPlayer(char *pCommand);
						~CCinematicEventPlayer()	{}	// 0x100c1a20

		virtual char*	GetName()	{return "CCinematicEventPlayer";}	// 0x100c1a30
		virtual void	Start();				// 0x100c1a80
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c1be0

		char		m_Command[127];		// +0x108
};

DECLARE_EVENT(CCinematicEventPlayer)
REGISTER_COMMAND(CCinematicEventPlayer, "player")
REGISTER_EVENT(CCinematicEventPlayer)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPlayer::CCinematicEventPlayer   [0x100c1a40]
// ----------------------------------------------------------------------- //
CCinematicEventPlayer::CCinematicEventPlayer(char *pCommand)
{
	strncpy(m_Command, pCommand, sizeof(m_Command)-1);
	m_Command[sizeof(m_Command)-1] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPlayer::Start   [0x100c1a80]
// ----------------------------------------------------------------------- //
void CCinematicEventPlayer::Start()
{
	if(g_pServerShell->m_GameInfo.m_nType != 0)
		return;

	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
		pPlayer->Trigger(m_Command);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventPlayer   [0x100c1ad0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventPlayer(char *pContext, int nArgs, char **ppArgs)
{
	char command[1024];
	command[0] = 0;
	for(int i=0; i < nArgs; i++)
	{
		strcat(command, ppArgs[i]);
		if(i < nArgs-1)
			strcat(command, " ");
	}

	return new CCinematicEventPlayer(command);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPlayer::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventPlayer::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Command);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPlayer::Load   [0x100c1be0]
// ----------------------------------------------------------------------- //
void CCinematicEventPlayer::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Command, g_pServerDE->ReadFromMessageString(hRead));
}
