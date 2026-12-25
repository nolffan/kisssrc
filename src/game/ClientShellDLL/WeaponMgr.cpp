// WeaponMgr.cpp -- the weapons of the player.
//
// cshell.dll 0x2009d890 to 0x2009f570. The names are ours.

#include <stdio.h>
#include "WeaponMgr.h"
#include "BeastClaws.h"
#include "ClientShell.h"
#include "DracoShot.h"
#include "Fists.h"
#include "GalaxionShot.h"
#include "HudMgr.h"
#include "MagmaCannonShot.h"
#include "PlayerDecls.h"
#include "PunisherWeapon.h"
#include "ScourgeShot.h"
#include "Settings.h"
#include "Sound.h"
#include "SpiritLanceShot.h"
#include "StargazeShot.h"
#include "ThornBladeWeapon.h"
#include "TwisterShot.h"
#include "WindBladeShot.h"
#include "ZeroCannonShot.h"

typedef char CheckWeaponMgr[sizeof(WeaponMgr) == 0x80 ? 1 : -1];
typedef char CheckZoom[sizeof(CameraZoom) == 0x24 ? 1 : -1];

#define NUM_WEAPON_SLOTS		6
#define RECOIL_SPEED			10.0f

// The flags of CClientShell::GetControlFlags, as in MoveMgr.h.
#define CONTROL_FIRE			0x00800
#define CONTROL_USE				0x02000

// The flag of a player that has the Hawk Eyes without a limit of the time. (The use is not sure.)
#define VIEWFLAG_HAWKEYES		0x80000000

enum
{
	STATE_ALIVE	= 1,			// PLAYERSTATE_ALIVE
	STATE_2,
	STATE_DEAD
};

WeaponType *g_pWeaponTypes[NUM_WEAPONS] =		// 0x2011057c
{
	&g_Fists, &g_BeastClaws, &g_Punisher, &g_ThornBlade, &g_Twister, &g_Scourge, &g_MagmaCannon,
	&g_ZeroCannon, &g_WindBlade, &g_Draco, &g_Galaxion, &g_SpiritLance, &g_Stargaze
};


WeaponMgr::WeaponMgr()
{
	m_pCurrent = 0;
	m_bShow = true;
	Show(true);
	for(int i=0; i < NUM_WEAPONS; i++)
		m_pWeapons[i] = 0;
}


WeaponMgr::~WeaponMgr()
{
	DeleteAll();
}


void WeaponMgr::DeleteAll()
{
	for(int i=0; i < NUM_WEAPONS; i++)
	{
		if(m_pWeapons[i])
		{
			delete m_pWeapons[i];
			m_pWeapons[i] = 0;
		}
	}
}


void WeaponMgr::Init(CClientShell *pShell)
{
	DeleteAll();
	m_pShell = pShell;
	m_pWeapons[ITEM_FISTS - ITEM_FISTS] = new FistsWeapon(m_pShell);
	m_pWeapons[ITEM_THORNBLADE - ITEM_FISTS] = new ThornBladeWeapon(m_pShell);
	m_pWeapons[ITEM_BEASTCLAWS - ITEM_FISTS] = new BeastClawsWeapon(m_pShell);
	m_pWeapons[ITEM_TWISTER - ITEM_FISTS] = new TwisterClientWeapon(m_pShell);
	m_pWeapons[ITEM_PUNISHER - ITEM_FISTS] = new PunisherWeapon(m_pShell);
	m_pWeapons[ITEM_SCOURGE - ITEM_FISTS] = new ScourgeWeapon(m_pShell);
	m_pWeapons[ITEM_ZEROCANNON - ITEM_FISTS] = new ZeroCannonClientWeapon(m_pShell);
	m_pWeapons[ITEM_MAGMACANNON - ITEM_FISTS] = new MagmaCannonWeapon(m_pShell);
	m_pWeapons[ITEM_WINDBLADE - ITEM_FISTS] = new WindBladeClientWeapon(m_pShell);
	m_pWeapons[ITEM_STARGAZE - ITEM_FISTS] = new StargazeWeapon(m_pShell);
	m_pWeapons[ITEM_SPIRITLANCE - ITEM_FISTS] = new SpiritLanceWeapon(m_pShell);
	m_pWeapons[ITEM_GALAXION - ITEM_FISTS] = new GalaxionWeapon(m_pShell);
	m_pWeapons[ITEM_DRACO - ITEM_FISTS] = new DracoClientWeapon(m_pShell);
	m_pCurrent = 0;
	VEC_SET(m_vRecoil, 0.0f, 0.0f, 0.0f);
}


void WeaponMgr::CreateSet1()
{
	m_pWeapons[ITEM_FISTS - ITEM_FISTS] = new FistsWeapon(m_pShell);
	m_pWeapons[ITEM_THORNBLADE - ITEM_FISTS] = new ThornBladeWeapon(m_pShell);
	m_pWeapons[ITEM_BEASTCLAWS - ITEM_FISTS] = new BeastClawsWeapon(m_pShell);
	m_pWeapons[ITEM_TWISTER - ITEM_FISTS] = new TwisterClientWeapon(m_pShell);
	m_pWeapons[ITEM_PUNISHER - ITEM_FISTS] = new PunisherWeapon(m_pShell);
	m_pWeapons[ITEM_SCOURGE - ITEM_FISTS] = new ScourgeWeapon(m_pShell);
	m_pWeapons[ITEM_ZEROCANNON - ITEM_FISTS] = new ZeroCannonClientWeapon(m_pShell);
	m_pWeapons[ITEM_MAGMACANNON - ITEM_FISTS] = new MagmaCannonWeapon(m_pShell);
	m_pWeapons[ITEM_WINDBLADE - ITEM_FISTS] = new WindBladeClientWeapon(m_pShell);
	m_pWeapons[ITEM_STARGAZE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_SPIRITLANCE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_GALAXION - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_DRACO - ITEM_FISTS] = new ClientWeapon;
}


void WeaponMgr::CreateSet2()
{
	m_pWeapons[ITEM_FISTS - ITEM_FISTS] = new FistsWeapon(m_pShell);
	m_pWeapons[ITEM_THORNBLADE - ITEM_FISTS] = new ThornBladeWeapon(m_pShell);
	m_pWeapons[ITEM_BEASTCLAWS - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_TWISTER - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_PUNISHER - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_SCOURGE - ITEM_FISTS] = new ScourgeWeapon(m_pShell);
	m_pWeapons[ITEM_ZEROCANNON - ITEM_FISTS] = new ZeroCannonClientWeapon(m_pShell);
	m_pWeapons[ITEM_MAGMACANNON - ITEM_FISTS] = new MagmaCannonWeapon(m_pShell);
	m_pWeapons[ITEM_WINDBLADE - ITEM_FISTS] = new WindBladeClientWeapon(m_pShell);
	m_pWeapons[ITEM_STARGAZE - ITEM_FISTS] = new StargazeWeapon(m_pShell);
	m_pWeapons[ITEM_SPIRITLANCE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_GALAXION - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_DRACO - ITEM_FISTS] = new ClientWeapon;
}


void WeaponMgr::CreateSet3()
{
	m_pWeapons[ITEM_FISTS - ITEM_FISTS] = new FistsWeapon(m_pShell);
	m_pWeapons[ITEM_THORNBLADE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_BEASTCLAWS - ITEM_FISTS] = new BeastClawsWeapon(m_pShell);
	m_pWeapons[ITEM_TWISTER - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_PUNISHER - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_SCOURGE - ITEM_FISTS] = new ScourgeWeapon(m_pShell);
	m_pWeapons[ITEM_ZEROCANNON - ITEM_FISTS] = new ZeroCannonClientWeapon(m_pShell);
	m_pWeapons[ITEM_MAGMACANNON - ITEM_FISTS] = new MagmaCannonWeapon(m_pShell);
	m_pWeapons[ITEM_WINDBLADE - ITEM_FISTS] = new WindBladeClientWeapon(m_pShell);
	m_pWeapons[ITEM_STARGAZE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_SPIRITLANCE - ITEM_FISTS] = new SpiritLanceWeapon(m_pShell);
	m_pWeapons[ITEM_GALAXION - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_DRACO - ITEM_FISTS] = new ClientWeapon;
}


void WeaponMgr::CreateSet4()
{
	m_pWeapons[ITEM_FISTS - ITEM_FISTS] = new FistsWeapon(m_pShell);
	m_pWeapons[ITEM_THORNBLADE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_BEASTCLAWS - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_TWISTER - ITEM_FISTS] = new TwisterClientWeapon(m_pShell);
	m_pWeapons[ITEM_PUNISHER - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_SCOURGE - ITEM_FISTS] = new ScourgeWeapon(m_pShell);
	m_pWeapons[ITEM_ZEROCANNON - ITEM_FISTS] = new ZeroCannonClientWeapon(m_pShell);
	m_pWeapons[ITEM_MAGMACANNON - ITEM_FISTS] = new MagmaCannonWeapon(m_pShell);
	m_pWeapons[ITEM_WINDBLADE - ITEM_FISTS] = new WindBladeClientWeapon(m_pShell);
	m_pWeapons[ITEM_STARGAZE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_SPIRITLANCE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_GALAXION - ITEM_FISTS] = new GalaxionWeapon(m_pShell);
	m_pWeapons[ITEM_DRACO - ITEM_FISTS] = new ClientWeapon;
}


void WeaponMgr::CreateSet5()
{
	m_pWeapons[ITEM_FISTS - ITEM_FISTS] = new FistsWeapon(m_pShell);
	m_pWeapons[ITEM_THORNBLADE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_BEASTCLAWS - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_TWISTER - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_PUNISHER - ITEM_FISTS] = new PunisherWeapon(m_pShell);
	m_pWeapons[ITEM_SCOURGE - ITEM_FISTS] = new ScourgeWeapon(m_pShell);
	m_pWeapons[ITEM_ZEROCANNON - ITEM_FISTS] = new ZeroCannonClientWeapon(m_pShell);
	m_pWeapons[ITEM_MAGMACANNON - ITEM_FISTS] = new MagmaCannonWeapon(m_pShell);
	m_pWeapons[ITEM_WINDBLADE - ITEM_FISTS] = new WindBladeClientWeapon(m_pShell);
	m_pWeapons[ITEM_STARGAZE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_SPIRITLANCE - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_GALAXION - ITEM_FISTS] = new ClientWeapon;
	m_pWeapons[ITEM_DRACO - ITEM_FISTS] = new DracoClientWeapon(m_pShell);
}


void WeaponMgr::Term()
{
	m_pCurrent = 0;
	DeleteAll();
}


void WeaponMgr::Select(int nWeapon, bool bSend)
{
	if(nWeapon > ITEM_WEAPON_START && nWeapon < ITEM_WEAPON_END)
	{
		if(m_pShell->m_pInventory->Find(nWeapon))
		{
			if(m_pCurrent)
				m_pCurrent->Select(nWeapon, bSend);
			else
				Get(nWeapon)->SelectReady(bSend);
		}
	}
}


// The weapon changes immediately: there is no animation that puts the old weapon away.
void WeaponMgr::ForceReady(int nWeapon)
{
	if(m_pCurrent)
	{
		m_pCurrent->Show(false);
		m_pCurrent->Select(nWeapon, true);
		m_pCurrent->SendSelect(nWeapon);
	}
	Get(nWeapon)->SelectReady(true);
	if(m_pCurrent && m_pCurrent->m_nAnim == 0)
		m_pCurrent->ResetAnim();
}


void WeaponMgr::Show(bool bShow)
{
	bool bChange = m_bShow != bShow;
	m_bShow = bShow;
	if(bChange && m_pCurrent)
	{
		if(bShow)
		{
			m_pCurrent->Show(true);
			m_pCurrent->ShowFlash(true);
		}
		else
		{
			m_pCurrent->Show(false);
			m_pCurrent->ShowFlash(false);
			SetRemoveBiased(true);
		}
	}
}


void WeaponMgr::Update(float fTime)
{
	DDWORD dwFlags = m_pShell->GetControlFlags();
	if(!m_pCurrent)
		return;

	switch(m_pShell->m_nPlayerState)
	{
		case STATE_ALIVE:
		{
			if(dwFlags & CONTROL_FIRE)
				m_pCurrent->Attack();
			DVector vPos;
			Rotation rRot;
			m_pShell->GetCameraPos(&vPos);
			GetViewRotation(&rRot);
			m_pCurrent->Update(fTime, &vPos, &rRot);
			break;
		}

		case STATE_2:
		case STATE_DEAD:
		{
			DVector vPos;
			Rotation rRot;
			m_pShell->GetCameraPos(&vPos);
			m_pShell->GetCameraRotation(&rRot);
			m_pCurrent->Update(fTime, &vPos, &rRot);
			break;
		}
	}

	if(m_pShell->GetControlFlags() & CONTROL_USE)
	{
		if(m_pCurrent)
			m_pCurrent->m_KickTimer.Start(1.0f);
	}

	UpdateRecoil(fTime);
	for(int i=0; i < NUM_WEAPONS; i++)
	{
		if(m_pWeapons[i])
			m_pWeapons[i]->UpdateAlways(fTime);
	}
}


// The recoil goes back to zero.
void WeaponMgr::UpdateRecoil(float fTime)
{
	DVector vMove(fTime * RECOIL_SPEED, fTime * RECOIL_SPEED, fTime * RECOIL_SPEED);

	if(m_vRecoil.x < 0.0f)
	{
		m_vRecoil.x += vMove.x;
		if(m_vRecoil.x > 0.0f)
			m_vRecoil.x = 0.0f;
	}
	else if(m_vRecoil.x > 0.0f)
	{
		m_vRecoil.x -= vMove.x;
		if(m_vRecoil.x < 0.0f)
			m_vRecoil.x = 0.0f;
	}

	if(m_vRecoil.y < 0.0f)
	{
		m_vRecoil.y += vMove.y;
		if(m_vRecoil.y > 0.0f)
			m_vRecoil.y = 0.0f;
	}
	else if(m_vRecoil.y > 0.0f)
	{
		m_vRecoil.y -= vMove.y;
		if(m_vRecoil.y < 0.0f)
			m_vRecoil.y = 0.0f;
	}

	if(m_vRecoil.z < 0.0f)
	{
		m_vRecoil.z += vMove.z;
		if(m_vRecoil.z > 0.0f)
			m_vRecoil.z = 0.0f;
	}
	else if(m_vRecoil.z > 0.0f)
	{
		m_vRecoil.z -= vMove.z;
		if(m_vRecoil.z < 0.0f)
			m_vRecoil.z = 0.0f;
	}
}


int WeaponMgr::GetCharacter()
{
	return g_NetClient.m_nCharacter;
}


// Gets the order of the weapons from the settings.
void WeaponMgr::ReadSlots()
{
	for(WeaponType **ppType = g_pWeaponTypes; ppType < &g_pWeaponTypes[NUM_WEAPONS]; ppType++)
	{
		WeaponType *pType = *ppType;
		if(!pType)
			continue;

		float fSlot;
		switch(pType->m_nID)
		{
			case ITEM_BEASTCLAWS:
			case ITEM_PUNISHER:
			case ITEM_THORNBLADE:
			case ITEM_TWISTER:
				fSlot = g_pSettings->m_Group0444[11].m_fValue;
				break;
			case ITEM_SCOURGE:
				fSlot = g_pSettings->m_Group0444[10].m_fValue;
				break;
			case ITEM_MAGMACANNON:
				fSlot = g_pSettings->m_Group0444[8].m_fValue;
				break;
			case ITEM_ZEROCANNON:
				fSlot = g_pSettings->m_Group0444[9].m_fValue;
				break;
			case ITEM_WINDBLADE:
				fSlot = g_pSettings->m_Group0444[7].m_fValue;
				break;
			case ITEM_DRACO:
			case ITEM_GALAXION:
			case ITEM_SPIRITLANCE:
			case ITEM_STARGAZE:
				fSlot = g_pSettings->m_Group0444[6].m_fValue;
				break;
			default:
				continue;
		}
		pType->m_nSlot = (int)fSlot + 1;
	}
}


// The player gets a weapon. If the setting c_AutoSwitch is on, a better weapon goes in the hand.
void WeaponMgr::OnNewWeapon(int nWeapon)
{
	if(!(bool)(char)g_pSettings->m_Group0444[12].m_fValue)
		return;

	WeaponType *pType = Get(nWeapon)->m_pType;
	if(!pType)
		return;

	if(m_pCurrent)
	{
		int nNew = pType->m_nSlot;
		int nOld = m_pCurrent->m_pType->m_nSlot;
		if(!((nNew < nOld && nNew) || !nOld))
			return;
	}
	Select(nWeapon, true);
}


void WeaponMgr::SelectPrev()
{
	int nOld;
	if(!m_pCurrent || !(nOld = m_pCurrent->m_pType->m_nSlot))
		nOld = 1;

	ClientWeapon *pWeapon;
	for(int i = nOld - 1; i != nOld; i--)
	{
		if(i < 1)
			i = NUM_WEAPON_SLOTS;
		pWeapon = FindSlot(i);
		if(pWeapon && m_pShell->m_pInventory->Find(pWeapon->m_pType->m_nID))
			break;
	}
	if(nOld != i && pWeapon)
		Select(pWeapon->m_pType->m_nID, true);
}


void WeaponMgr::SelectNext()
{
	int nOld;
	if(!m_pCurrent || !(nOld = m_pCurrent->m_pType->m_nSlot))
		nOld = NUM_WEAPON_SLOTS;

	ClientWeapon *pWeapon;
	for(int i = nOld + 1; i != nOld; i++)
	{
		if(i > NUM_WEAPON_SLOTS)
			i = 1;
		pWeapon = FindSlot(i);
		if(pWeapon && m_pShell->m_pInventory->Find(pWeapon->m_pType->m_nID))
			break;
	}
	if(nOld != i && pWeapon)
		Select(pWeapon->m_pType->m_nID, true);
}


// NULL if the character of the player has no weapon in this place.
ClientWeapon *WeaponMgr::FindSlot(int nSlot)
{
	int nCharacter = g_NetClient.m_nCharacter;
	for(int i=0; i < NUM_WEAPONS; i++)
	{
		if(m_pWeapons[i] && m_pWeapons[i]->m_pType && m_pWeapons[i]->m_pType->m_nSlot == nSlot)
		{
			if(m_pWeapons[i]->m_pType->m_nCharacter == nCharacter || m_pWeapons[i]->m_pType->m_nCharacter == -1)
				return m_pWeapons[i];
		}
	}
	return 0;
}


void WeaponMgr::RemoveWeapons()
{
	if(m_pCurrent)
		m_pCurrent->Select(ITEM_FISTS, true);
	for(int i = ITEM_BEASTCLAWS; i < ITEM_WEAPON_END; i++)
		((Inventory*)m_pShell->m_pInventory)->Remove(i, 1);
}


void WeaponMgr::Save(HMESSAGEWRITE hWrite)
{
	m_Zoom.Save(hWrite);
}


void WeaponMgr::Load(HMESSAGEREAD hRead)
{
	m_Zoom.Load(hRead);
}


CameraZoom::CameraZoom()
{
	SetOn(false);
	m_hSound = 0;
}


bool CameraZoom::IsOn()
{
	return m_bOn;
}


void CameraZoom::SetOn(bool bOn)
{
	if(bOn)
		IsOn();
	else
	{
		m_bIn = false;
		m_fDegrees = 0.0f;
	}
	m_bOn = bOn;
}


void CameraZoom::ZoomIn(float fDegrees, float fTime)
{
	PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
	if(!pView)
		return;
	if(!g_pClientShell->m_pInventory->Find(ITEM_HAWKEYES) && !(pView->m_dwFlags & VIEWFLAG_HAWKEYES))
		return;

	if(m_Timer.IsActive())
	{
		if(m_bIn)
			return;
		m_Timer.Reverse();
	}
	else
		m_Timer.Start(fTime);

	m_fDegrees = fDegrees;
	m_fTime = fTime;
	m_bIn = true;
	SetOn(true);

	if(!(pView->m_dwFlags & VIEWFLAG_HAWKEYES))
	{
		HudTimers *pTimers = g_pClientShell->m_pHudMgr->GetTimers();
		if(pTimers)
		{
			// The number of the items is the number of the seconds that are left.
			HudTimerData data;
			data.m_fElapsed = 0.0f;
			data.m_fDuration = 30.0f;
			data.m_nTimer = HUDTIMER_HAWKEYES;
			data.m_fElapsed = 30.0f - g_pClientShell->m_pInventory->GetCount(ITEM_HAWKEYES);
			pTimers->Command("timer", &data);
		}
	}

	if(!g_pClientDE->IsDone(m_hSound))
		g_pClientDE->KillSound(m_hSound);
	SoundInfo sound;
	m_hSound = sound.PlayLocalVolume("sounds/pickups/hawkin.wav", 0, 100, 0);
}


void CameraZoom::ZoomOut(float fTime)
{
	if(m_Timer.IsActive())
	{
		if(!m_bIn)
			return;
		m_Timer.Reverse();
	}
	else
		m_Timer.Start(fTime);

	m_bIn = false;
	SetOn(true);

	PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
	HudTimers *pTimers = g_pClientShell->m_pHudMgr->GetTimers();
	if(pView && !(pView->m_dwFlags & VIEWFLAG_HAWKEYES))
	{
		int nLeft = (int)pTimers->m_Timers[HUDTIMER_HAWKEYES].GetLeft();
		int nRemove = g_pClientShell->m_pInventory->GetCount(ITEM_HAWKEYES) - nLeft;
		g_pClientShell->m_pInventory->Remove(ITEM_HAWKEYES, nRemove, true);
	}
	pTimers->m_Timers[HUDTIMER_HAWKEYES].SetActive(false);

	if(!g_pClientDE->IsDone(m_hSound))
		g_pClientDE->KillSound(m_hSound);
	SoundInfo sound;
	m_hSound = sound.PlayLocalVolume("sounds/pickups/hawkout.wav", 0, 100, 0);
}


void CameraZoom::Toggle(float fDegrees, float fTime)
{
	if(m_bIn)
		ZoomOut(fTime);
	else
		ZoomIn(fDegrees, fTime);
}


void CameraZoom::Update(float fTime, float *pFovX, float *pFovY)
{
	if(!IsOn())
		return;

	float fZoom;
	m_Timer.Update(fTime);
	if(m_Timer.IsActive())
		fZoom = m_Timer.GetFraction();
	else
	{
		fZoom = 1.0f;
		if(!m_bIn)
			SetOn(false);
	}
	if(!m_bIn)
		fZoom = 1.0f - fZoom;

	*pFovX -= DEG_TO_RAD(fZoom * m_fDegrees);
	*pFovY -= DEG_TO_RAD(fZoom * m_fDegrees);

	if(m_bIn)
	{
		bool bEnd = false;
		bool bLimit = false;
		HudTimers *pTimers = g_pClientShell->m_pHudMgr->GetTimers();
		if(!pTimers->m_Timers[HUDTIMER_HAWKEYES].IsActive())
			bEnd = true;
		PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
		if(pView && !(pView->m_dwFlags & VIEWFLAG_HAWKEYES))
			bLimit = true;
		if(bEnd && bLimit)
			ZoomOut(m_fTime);
	}

	char text[16];
	sprintf(text, "%f", fZoom * 3.0f + 1.0f);
	g_pCommonLT->SetConVar("lodscale", text);
}


void CameraZoom::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageByte(hWrite, m_bOn);
	g_pClientDE->WriteToMessageByte(hWrite, m_bIn);
	g_pClientDE->WriteToMessageFloat(hWrite, GetDegrees());
	g_pClientDE->WriteToMessageFloat(hWrite, GetTime());
	m_Timer.Save(hWrite);
}


void CameraZoom::Load(HMESSAGEREAD hRead)
{
	m_bOn = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_bIn = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_fDegrees = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pClientDE->ReadFromMessageFloat(hRead);
	m_Timer.Load(hRead);
}
