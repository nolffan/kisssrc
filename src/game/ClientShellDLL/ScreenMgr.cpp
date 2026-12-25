// ScreenMgr.cpp -- the pictures that replace the game for some time.
//
// cshell.dll 0x200ad190 to 0x200ad420. The names are ours.

#include "ScreenMgr.h"
#include "ClientUtil.h"


ScreenMgr::ScreenMgr()
{
	m_pScreen = 0;
	m_nType = SCREEN_NONE;
}


ScreenMgr::~ScreenMgr()
{
	Delete();
}


void ScreenMgr::Open(int nType)
{
	if(nType < 0 || nType >= NUM_SCREENS)
	{
		ConsolePrintf("Tried to enter unknown ScreenType");
		return;
	}

	if(m_pScreen)
	{
		delete m_pScreen;
		m_pScreen = 0;
		m_nType = SCREEN_NONE;
	}

	switch(nType)
	{
		case SCREEN_CONNECT:
			m_pScreen = new ConnectScreen;
			break;
		case SCREEN_INTERMISSION:
			m_pScreen = new IntermissionScreen;
			break;
		case SCREEN_PAUSETEXT:
			m_pScreen = new PauseTextScreen;
			break;
		case SCREEN_PAUSE:
			m_pScreen = new PauseScreen;
			break;
		case SCREEN_SCORES:
			m_pScreen = new ScoreScreen;
			break;
		case SCREEN_LOADING:
			m_pScreen = new LoadingScreen;
			break;
		default:
			m_nType = SCREEN_NONE;
			break;
	}

	if(m_pScreen)
		m_pScreen->Init();
	m_nType = nType;
}


void ScreenMgr::Draw(HSURFACE hDest)
{
	if(m_pScreen)
		m_pScreen->Draw(hDest);
}


void ScreenMgr::Delete()
{
	if(m_pScreen)
	{
		delete m_pScreen;
		m_pScreen = 0;
	}
	m_nType = SCREEN_NONE;
}


void ScreenMgr::Close()
{
	if(m_pScreen)
		m_pScreen->Close();
	Delete();
}


void ScreenMgr::OnKey(int *pKey)
{
	if(m_pScreen)
	{
		if(!m_pScreen->OnKey(pKey))
		{
			// The screen can close itself.
			if(m_pScreen)
			{
				m_pScreen->Close();
				if(m_pScreen)
				{
					delete m_pScreen;
					m_pScreen = 0;
				}
			}
		}
	}
}
