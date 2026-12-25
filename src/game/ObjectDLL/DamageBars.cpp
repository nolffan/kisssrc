// DamageBars.cpp -- the health bars of the monsters.
//
// object.lto 0x100ea670 to 0x100eac20. The names are ours.

#include <string.h>
#include "../Shared/MsgIds.h"
#include "BossCommon.h"
#include "Print.h"
#include "ServerShell.h"

#define MAX_BARS		10
#define MAX_BARMODE		3
#define BAR_KEEPTIME	4.0f	// A bar that is off for this time is free.
#define BAR_CLEARTIME	0.2f	// For this time, the clients get the information that the bar is off.

// The size is 0x18.
struct BarSlot
{
				BarSlot()			// 0x100ea620
	{
		m_bUsed = false;
		m_hObject = 0;
		m_fOffTime = 9999.0f;
		m_pBar = 0;
	}

	bool		m_bUsed;		// +0x00
	float		m_fOffTime;		// +0x04
	HOBJECT		m_hObject;		// +0x08
	DamageBar	*m_pBar;		// +0x0c
	float		m_fHealth;		// +0x10
	float		m_fTime;		// +0x14
};

static void	ResetDamageBars();

static PreStart	s_Reset(ResetDamageBars);		// 0x101642a8
static BarSlot	*s_Recent[MAX_BARS];			// 0x101642ac: the last changed bar is the first
static BarSlot	s_Bars[MAX_BARS];				// 0x101642d8
static DDWORD	s_nMode;						// 0x101643c8

static void	SendDamageBars();
static void	SendReset();
static void	MakeRecent(BarSlot *pSlot);
static void	RemoveRecent(BarSlot *pSlot);
static void	RemoveBar(BarSlot *pSlot);


static inline float GetConVarFloat(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		return 0.0f;
	return g_pCommonLT->GetVarValueFloat(hVar);
}


static inline void WriteInt(HMESSAGEWRITE hWrite, int n)	{g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)n);}
static inline float Min(float a, float b)	{return (a < b) ? a : b;}
static inline float Max(float a, float b)	{return (a > b) ? a : b;}
static inline float Clamp(float fValue, float fMin, float fMax)
{
	if(fValue < fMin)
		fValue = fMin;
	if(fValue > fMax)
		fValue = fMax;
	return fValue;
}


void SetDamageBars(int nMode)
{
	if((DDWORD)nMode > MAX_BARMODE)
		nMode = MAX_BARMODE;
	s_nMode = nMode;
}


int GetDamageBars()
{
	return s_nMode;
}


static void ClearBars()
{
	int i;
	for(i = 0; i < MAX_BARS; i++)
		s_Recent[i] = 0;
	for(i = 0; i < MAX_BARS; i++)
	{
		s_Bars[i].m_bUsed = false;
		s_Bars[i].m_pBar = 0;
	}
}


void UpdateDamageBars(float fFrameTime)
{
	if(!IsPrintAllOn())
		return;

	for(int i = 0; i < MAX_BARS; i++)
	{
		BarSlot *pSlot = &s_Bars[i];
		if(!pSlot->m_bUsed)
		{
			pSlot->m_fOffTime += fFrameTime;
			continue;
		}

		if(!pSlot->m_pBar)
			return;

		pSlot->m_fTime += fFrameTime;
		if(pSlot->m_fTime > pSlot->m_pBar->m_fTime)
			RemoveBar(pSlot);
		if(!pSlot->m_hObject)
			RemoveBar(pSlot);
		if((float)pSlot->m_pBar->m_nLevel < GetConVarFloat("DamageBars"))
			RemoveBar(pSlot);
	}

	SendDamageBars();
}


static void ResetDamageBars()
{
	ClearBars();
	SendReset();
}


static BarSlot* FindBar(HOBJECT *phObject)
{
	for(int i = 0; i < MAX_BARS; i++)
	{
		if(s_Bars[i].m_bUsed && s_Bars[i].m_hObject == *phObject)
			return &s_Bars[i];
	}
	return 0;
}


static BarSlot* GetBar(HOBJECT *phObject, bool bFind)
{
	int i;

	if(bFind == true)
	{
		for(i = 0; i < MAX_BARS; i++)
		{
			if(s_Bars[i].m_bUsed && s_Bars[i].m_hObject == *phObject)
				return &s_Bars[i];
		}
	}

	for(i = 0; i < MAX_BARS; i++)
	{
		if(!s_Bars[i].m_bUsed && s_Bars[i].m_fOffTime > BAR_KEEPTIME)
			return &s_Bars[i];
	}

	for(i = 0; i < MAX_BARS; i++)
	{
		if(!s_Bars[i].m_bUsed)
			return &s_Bars[i];
	}

	return s_Recent[MAX_BARS - 1];
}


void ShowDamageBar(HOBJECT *phObject, float fHealth, DamageBar *pBar)
{
	if(!IsPrintAllOn())
		return;
	if((float)pBar->m_nLevel < GetConVarFloat("DamageBars"))
		return;

	BarSlot *pSlot = FindBar(phObject);
	if(!pSlot)
	{
		if(fHealth < 1.0f)
			return;
		pSlot = GetBar(phObject, false);
		if(!pSlot)
			return;
	}

	if(!pSlot->m_bUsed || pSlot->m_hObject != *phObject)
	{
		pSlot->m_hObject = *phObject;
		pSlot->m_pBar = pBar;
	}

	if(fHealth < 0.0f)
		fHealth = 0.0f;
	if(fHealth > pBar->m_fMax)
		fHealth = pBar->m_fMax;
	pSlot->m_fHealth = fHealth;
	pSlot->m_fTime = 0.0f;
	pSlot->m_bUsed = true;
	RemoveRecent(pSlot);
	MakeRecent(pSlot);
}


// Takes the bar out of the list and moves the others up.
static void RemoveRecent(BarSlot *pSlot)
{
	int nCount = 0;
	for(int i = 0; i < MAX_BARS; i++)
	{
		if(s_Recent[i] != pSlot)
			s_Recent[nCount++] = s_Recent[i];
	}
	for(; nCount < MAX_BARS; nCount++)
		s_Recent[nCount] = 0;
}


static void MakeRecent(BarSlot *pSlot)
{
	for(int i = MAX_BARS - 1; i >= 1; i--)
		s_Recent[i] = s_Recent[i - 1];
	s_Recent[0] = pSlot;
}


static void RemoveBar(BarSlot *pSlot)
{
	pSlot->m_bUsed = false;
	pSlot->m_fOffTime = 0.0f;
	RemoveRecent(pSlot);
}


void HideDamageBar(HOBJECT *phObject)
{
	if(!IsPrintAllOn())
		return;

	// Retail bug: the last bar is not in the loop.
	for(int i = 0; i < MAX_BARS - 1; i++)
	{
		if(s_Bars[i].m_bUsed && s_Bars[i].m_hObject == *phObject)
			RemoveBar(&s_Bars[i]);
	}
}


DamageBar::DamageBar()
{
	m_nLevel = 2;
	m_fMax = 100.0f;
	m_Name.Set("Mr. Badguy");
	m_fTime = 5.0f;
}


DamageBar::DamageBar(int nLevel, float fMax, char *pName, float fTime)
{
	m_nLevel = nLevel;
	m_fMax = fMax;
	m_Name.Set(pName);
	m_fTime = fTime;
}


static void SendDamageBars()
{
	if(!IsPrintAllOn())
		return;

	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteByte(MAX_BARS);
	for(int i = 0; i < MAX_BARS; i++)
	{
		if(!s_Bars[i].m_bUsed && s_Bars[i].m_fOffTime > BAR_CLEARTIME)
		{
			pMsg->WriteByte(0);
			continue;
		}

		if(!s_Bars[i].m_pBar)
			break;

		pMsg->WriteByte(1);
		pMsg->WriteByte((DBYTE)s_Bars[i].m_pBar->m_nLevel);
		pMsg->WriteObject(s_Bars[i].m_hObject);
		pMsg->WriteString(s_Bars[i].m_pBar->m_Name);

		float fMax = s_Bars[i].m_pBar->m_fMax;
		float fHealth = s_Bars[i].m_fHealth;
		if(fMax < fHealth)
			fMax = s_Bars[i].m_fHealth;
		pMsg->WriteFloat(s_Bars[i].m_fHealth / fMax);
	}

	g_pServerDE->SendToClient(*pMsg, MID_MONSTER_HEALTH_BAR_DATA, 0, MESSAGE_GUARANTEED);
	pMsg->Release();
}


static void SendReset()
{
	LMessage *pMsg = CreateMessage();
	if(pMsg)
	{
		g_pServerDE->SendToClient(*pMsg, MID_MONSTER_HEALTH_BAR_RESET, 0, MESSAGE_GUARANTEED);
		pMsg->Release();
	}
}


void GameInfo::Write(HMESSAGEWRITE hWrite)
{
	int nTeams = m_nTeams;
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)nTeams);
	int nType = m_nType;
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)nType);
}
