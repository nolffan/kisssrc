// InputLock.cpp -- the reasons why the game does not read the commands, the keys or the mouse.
//
// cshell.dll 0x200d3e50 to 0x200d41c0. The names are ours.

#include <stdio.h>
#include <stdarg.h>
#include "InputLock.h"

InputLock	g_InputLock;

static char *s_ReasonNames[] =		// 0x2011baf0
{
	"DISABLE_PAUSE",
	"DISABLE_CINEMATIC",
	"DISABLE_MENU",
	"DISABLE_LOADING",
	"DISABLE_PAMPHLET"
};

static char *s_TypeNames[] =		// 0x2011bb04
{
	"IT_COMMANDS",
	"IT_KEYS",
	"IT_SERVER_COMMANDS",
	"IT_MOUSE"
};


// For tests: no function calls it.
void PrintInputLock(int nType, DDWORD dwFlags, char *pFormat, ...)		// 0x200d3e6a
{
	static char message[2048];		// 0x201d1740
	static char text[1024];			// 0x201d1f40
	va_list args;

	va_start(args, pFormat);
	_vsnprintf(text, sizeof(text)-1, pFormat, args);
	_snprintf(message, sizeof(message)-1, "%s, reason: ", s_TypeNames[nType]);
	for(int i=0; i < sizeof(s_ReasonNames)/sizeof(s_ReasonNames[0]); i++)
	{
		if(dwFlags & (1 << i))
			strcat(message, s_ReasonNames[i]);
	}
	strcat(message, text);
	g_pClientDE->CPrint(message);
}


InputLock::InputLock()
{
	Reset();
}


void InputLock::Reset()
{
	int i;

	for(i=0; i < MAX_TIMED_LOCKS; i++)
	{
		m_Timed[i].m_fTime = 0.0f;
		m_Timed[i].m_bUsed = false;
		m_Timed[i].m_bUnlock = false;
	}
	for(i=0; i < MAX_TIMED_LOCKS; i++)
		m_Timed[i].m_bUsed = false;
	memset(m_dwLocks, 0, sizeof(m_dwLocks));
}


void InputLock::Lock(int nType, DDWORD dwFlags, float fDelay)
{
	int i;
	float fTime = g_pClientDE->GetTime() + fDelay;

	// A later unlock with the same reason must not occur.
	for(i=0; i < MAX_TIMED_LOCKS; i++)
	{
		TimedLock *pLock = &m_Timed[i];
		if(pLock->m_bUsed == true && pLock->m_bUnlock == true && pLock->m_fTime > fTime)
		{
			DDWORD dwLeft = pLock->m_dwFlags & ~(pLock->m_dwFlags & dwFlags);
			if(!dwLeft)
				pLock->m_bUsed = false;
			else
				pLock->m_dwFlags = dwLeft;
		}
	}

	if(fDelay != 0.0f)
	{
		for(i=0; i < MAX_TIMED_LOCKS; i++)
		{
			if(!m_Timed[i].m_bUsed)
			{
				TimedLock *pLock = &m_Timed[i];
				pLock->m_nType = nType;
				pLock->m_dwFlags = dwFlags;
				pLock->m_fTime = g_pClientDE->GetTime() + fDelay;
				pLock->m_bUsed = true;
				pLock->m_bUnlock = false;
				goto Done;
			}
		}
	}
	m_dwLocks[nType] |= dwFlags;

Done:
	if(nType == IT_SERVER_COMMANDS && m_dwLocks[IT_SERVER_COMMANDS])
		g_pClientDE->SetInputState(DFALSE);
}


void InputLock::Unlock(int nType, DDWORD dwFlags, float fDelay)
{
	int i;
	float fTime = g_pClientDE->GetTime() + fDelay;

	for(i=0; i < MAX_TIMED_LOCKS; i++)
	{
		TimedLock *pLock = &m_Timed[i];
		if(pLock->m_bUsed == true && !pLock->m_bUnlock && pLock->m_fTime > fTime)
		{
			DDWORD dwLeft = pLock->m_dwFlags & ~(pLock->m_dwFlags & dwFlags);
			if(!dwLeft)
				pLock->m_bUsed = false;
			else
				pLock->m_dwFlags = dwLeft;
		}
	}

	if(fDelay != 0.0f)
	{
		for(i=0; i < MAX_TIMED_LOCKS; i++)
		{
			if(!m_Timed[i].m_bUsed)
			{
				TimedLock *pLock = &m_Timed[i];
				pLock->m_nType = nType;
				pLock->m_dwFlags = dwFlags;
				pLock->m_fTime = g_pClientDE->GetTime() + fDelay;
				pLock->m_bUsed = true;
				pLock->m_bUnlock = true;
				goto Done;
			}
		}
	}
	m_dwLocks[nType] &= ~dwFlags;

Done:
	if(nType == IT_SERVER_COMMANDS && !m_dwLocks[IT_SERVER_COMMANDS])
		g_pClientDE->SetInputState(DTRUE);
}


void InputLock::Update()
{
	float fNow = g_pClientDE->GetTime();

	for(int i=0; i < MAX_TIMED_LOCKS; i++)
	{
		TimedLock *pLock = &m_Timed[i];
		if(pLock->m_bUsed == true && fNow >= pLock->m_fTime)
		{
			pLock->m_fTime = 0.0f;
			pLock->m_bUsed = false;
			if(pLock->m_bUnlock == true)
				Unlock(pLock->m_nType, pLock->m_dwFlags, 0.0f);
			else
				Lock(pLock->m_nType, pLock->m_dwFlags, 0.0f);
		}
	}
}
