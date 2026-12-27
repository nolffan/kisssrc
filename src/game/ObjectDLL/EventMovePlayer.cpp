// EventMovePlayer.cpp -- the event that moves the player on a path.
//
// object.lto 0x100ba440 to 0x100ba920. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "CinematicPath.h"
#include "CinematicPoint.h"
#include "CinematicScript.h"
#include "Print.h"

class CCinematicEventMovePlayer;
static CCinematicEventMovePlayer	*s_pMovePlayer;		// 0x101599e4


class CCinematicEventMovePlayer : public CCinematicEvent
{
	public:

						CCinematicEventMovePlayer()	{}
						CCinematicEventMovePlayer(char *pPath);
						~CCinematicEventMovePlayer();	// 0x100ba5c0

		virtual char*	GetName()	{return "CCinematicEventMovePlayer";}	// 0x100ba560
		virtual void	Start();				// 0x100ba5d0
		virtual void	Update(float fTime);	// 0x100ba680
		virtual bool	IsDone();				// 0x100ba6f0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100ba810
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100ba880

		void			GoToPoint(int nPoint);		// 0x100ba780

		FixedString<16>		m_Path;		// +0x108
		bool		m_bDone;		// +0x118
		CCinematicPath		*m_pPath;		// +0x11c
		int		m_nPoint;		// +0x120
};

DECLARE_EVENT(CCinematicEventMovePlayer)
REGISTER_COMMAND(CCinematicEventMovePlayer, "move_player")
REGISTER_EVENT(CCinematicEventMovePlayer)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::CCinematicEventMovePlayer   [0x100ba570]
// ----------------------------------------------------------------------- //
CCinematicEventMovePlayer::CCinematicEventMovePlayer(char *pPath)
{
	m_Path.Set(pPath);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::~CCinematicEventMovePlayer   [0x100ba5c0]
// ----------------------------------------------------------------------- //
CCinematicEventMovePlayer::~CCinematicEventMovePlayer()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::Start   [0x100ba5d0]
// ----------------------------------------------------------------------- //
void CCinematicEventMovePlayer::Start()
{
	m_bDone = true;

	m_pPath = CCinematicPath::Find(m_Path);
	if(!m_pPath)
	{
		PrintAll("%s Could not find cinematic path %s", m_Context.m_Text, m_Path.m_Text);
		return;
	}
	if(m_pPath->GetNumPoints() < 1)
	{
		PrintAll("%s Path has no points.", m_Context.m_Text);
		return;
	}

	if(s_pMovePlayer)
	{
		PrintAll("%s move_player event started while another was still running.", m_Context.m_Text);
		s_pMovePlayer->m_bDone = true;
	}
	s_pMovePlayer = this;
	m_nPoint = 0;
	GoToPoint(0);
	m_bDone = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::Update   [0x100ba680]
// ----------------------------------------------------------------------- //
void CCinematicEventMovePlayer::Update(float fTime)
{
	if(!m_pPath || m_bDone == true)
		return;

	if(IsPlayerMoveDone())
	{
		m_nPoint++;
		if(m_nPoint >= m_pPath->GetNumPoints())
		{
			m_bDone = true;
			if(s_pMovePlayer == this)
				s_pMovePlayer = 0;
		}
		else
			GoToPoint(m_nPoint);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::IsDone   [0x100ba6f0]
// ----------------------------------------------------------------------- //
bool CCinematicEventMovePlayer::IsDone()
{
	return m_bDone;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::GoToPoint   [0x100ba780]
// ----------------------------------------------------------------------- //
void CCinematicEventMovePlayer::GoToPoint(int nPoint)
{
	if(!m_pPath)
		return;

	CCinematicPoint *pPoint = m_pPath->GetPoint(nPoint);
	if(!pPoint)
	{
		PrintAll("%s Error getting point number %d", m_Context.m_Text, nPoint);
		m_bDone = true;
		return;
	}

	DVector vPos = *pPoint->GetPos();
	bool bLast = (m_pPath->GetNumPoints() <= nPoint+1);
	MovePlayerTo(&vPos, bLast);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventMovePlayer   [0x100ba700]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventMovePlayer(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s wrong number of arguments.", pContext);
		return 0;
	}

	return new CCinematicEventMovePlayer(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::Save   [0x100ba810]
// ----------------------------------------------------------------------- //
void CCinematicEventMovePlayer::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Path);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDone);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
	bool bMoves = false;
	if(s_pMovePlayer == this)
		bMoves = true;
	g_pServerDE->WriteToMessageByte(hWrite, bMoves);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventMovePlayer::Load   [0x100ba880]
// ----------------------------------------------------------------------- //
void CCinematicEventMovePlayer::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Path.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bDone = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
	if(g_pServerDE->ReadFromMessageByte(hRead) == true)
		s_pMovePlayer = this;
}
