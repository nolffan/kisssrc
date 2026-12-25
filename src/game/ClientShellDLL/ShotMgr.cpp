// ShotMgr.cpp -- the shots that the client shows: rays, balls, and vortexes.
//
// cshell.dll 0x2009c980 to 0x2009d890. The names are ours.

#include "ShotMgr.h"
#include "MagmaCannonShot.h"
#include "ScourgeShot.h"
#include "SpiritLanceShot.h"
#include "StargazeShot.h"
#include "GalaxionShot.h"
#include "ZeroCannonShot.h"
#include "WindBladeShot.h"
#include "TwisterShot.h"
#include "DracoShot.h"
#include "ClientGlobals.h"
#include "GalaxionShot.h"

typedef char CheckShot[sizeof(Shot) == 0x28 ? 1 : -1];

ShotMgr				g_ShotMgr;								// 0x201c0f00
static SfxRegister	s_Register(SFX_SHOT, &g_ShotMgr);		// 0x201c0ef8
static char			s_nNextID;								// 0x201c0f10: 0 to 127


ShotMgr::ShotMgr()
{
	m_Shots.Create(MAX_SHOTS);
	m_Unknown10 = false;
}


void ShotMgr::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(object.m_hObject)
	{
		DDWORD dwFlags = g_pClientDE->GetObjectClientFlags(object.m_hObject);
		g_pClientDE->SetObjectClientFlags(object.m_hObject, dwFlags | CF_NOTIFYREMOVE);
	}

	DVector vStart, vEnd, vNormal;
	switch(g_pClientDE->ReadFromMessageByte(hMessage))
	{
		case SHOTMSG_MAGMACANNON:
		{
			char nIndex = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pClientDE->ReadFromMessageVector(hMessage, &vStart);
			g_pClientDE->ReadFromMessageVector(hMessage, &vEnd);
			g_pClientDE->ReadFromMessageVector(hMessage, &vNormal);
			HPOLY hPoly = (HPOLY)g_pClientDE->ReadFromMessageDWord(hMessage);
			DBYTE nHitFlags = g_pClientDE->ReadFromMessageByte(hMessage);
			AddShot(this, object, SHOT_MAGMACANNON, true, NO_SHOT_ID, nIndex, vStart, vEnd, vNormal, hPoly, nHitFlags);
			break;
		}

		case SHOTMSG_MAGMABLAST:
		{
			DBYTE nID = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pClientDE->ReadFromMessageVector(hMessage, &vEnd);
			g_pClientDE->ReadFromMessageVector(hMessage, &vStart);
			D_WORD nSeed = g_pClientDE->ReadFromMessageWord(hMessage);
			FireMagmaBlast(nID, vEnd, vStart, nSeed);
			break;
		}

		case SHOTMSG_ZEROCANNON:
		{
			char nIndex = g_pClientDE->ReadFromMessageByte(hMessage);
			char nID = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pClientDE->ReadFromMessageVector(hMessage, &vNormal);
			g_pClientDE->ReadFromMessageVector(hMessage, &vEnd);
			g_pClientDE->ReadFromMessageVector(hMessage, &vStart);
			HPOLY hPoly = (HPOLY)g_pClientDE->ReadFromMessageDWord(hMessage);
			char nHitFlags = g_pClientDE->ReadFromMessageByte(hMessage);
			AddShot(this, object, SHOT_ZEROCANNON, true, nID, nIndex, vNormal, vEnd, vStart, hPoly, nHitFlags);
			break;
		}

		case SHOTMSG_SCOURGE:
		{
			char nIndex = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pClientDE->ReadFromMessageVector(hMessage, &vNormal);
			g_pClientDE->ReadFromMessageVector(hMessage, &vEnd);
			g_pClientDE->ReadFromMessageVector(hMessage, &vStart);
			HPOLY hPoly = (HPOLY)g_pClientDE->ReadFromMessageDWord(hMessage);
			char nHitFlags = g_pClientDE->ReadFromMessageByte(hMessage);
			AddShot(this, object, SHOT_SCOURGE, true, NO_SHOT_ID, nIndex, vNormal, vEnd, vStart, hPoly, nHitFlags);
			break;
		}

		case SHOTMSG_WINDBLADE:
			AddShot(this, object, SHOT_WINDBLADE, true, NO_SHOT_ID);
			break;

		case SHOTMSG_STARGAZE:
		{
			g_pClientDE->ReadFromMessageVector(hMessage, &vEnd);
			g_pClientDE->ReadFromMessageVector(hMessage, &vStart);
			int nTargets = (char)g_pClientDE->ReadFromMessageByte(hMessage);
			for(int i=0; i < nTargets; i++)
			{
				ObjectRef target(0);
				target.m_hObject = g_pClientDE->ReadFromMessageObject(hMessage);
				g_pClientDE->SetObjectClientFlags(target.m_hObject, CF_NOTIFYREMOVE);
				AddShot(this, target, SHOT_STARGAZE, true, NO_SHOT_ID, vEnd, vStart, target.m_hObject);
			}
			break;
		}

		case SHOTMSG_GALAXION:
		{
			g_pClientDE->ReadFromMessageVector(hMessage, &vNormal);
			g_pClientDE->ReadFromMessageVector(hMessage, &vEnd);
			g_pClientDE->ReadFromMessageVector(hMessage, &vStart);
			float fLength = g_pClientDE->ReadFromMessageFloat(hMessage);
			float fRadius = g_pClientDE->ReadFromMessageFloat(hMessage);
			AddShot(this, object, SHOT_GALAXION, true, NO_SHOT_ID, vNormal, vEnd, vStart, fLength, fRadius);
			break;
		}

		case SHOTMSG_SPIRITLANCE:
			g_pClientDE->ReadFromMessageVector(hMessage, &vEnd);
			g_pClientDE->ReadFromMessageVector(hMessage, &vStart);
			AddShot(this, object, SHOT_SPIRITLANCE, true, NO_SHOT_ID, vEnd, vStart);
			break;

		case SHOTMSG_TWISTER_END:
		{
			char nIndex = g_pClientDE->ReadFromMessageByte(hMessage);
			HLOCALOBJ hTarget = g_pClientDE->ReadFromMessageObject(hMessage);
			for(int i=0; i < m_Shots.m_nItems; i++)
			{
				TwisterShot *pShot = (TwisterShot*)GetShot(i);
				if(pShot->m_nType == SHOT_TWISTER && pShot->m_nIndex == nIndex && pShot->m_hTarget == hTarget)
					pShot->Stop();
			}
			break;
		}

		case SHOTMSG_TWISTER:
		{
			char nIndex = g_pClientDE->ReadFromMessageByte(hMessage);
			HLOCALOBJ hTarget = g_pClientDE->ReadFromMessageObject(hMessage);
			AddShot(this, object, SHOT_TWISTER, true, NO_SHOT_ID, nIndex, hTarget);
			break;
		}

		case SHOTMSG_SCOURGEGLOW:
		{
			DBYTE nIndex = g_pClientDE->ReadFromMessageByte(hMessage);
			AddShot(this, object, SHOT_SCOURGEGLOW, true, NO_SHOT_ID, nIndex);
			break;
		}

		case SHOTMSG_SCOURGEGLOW_END:
		{
			DBYTE nIndex = g_pClientDE->ReadFromMessageByte(hMessage);
			for(int i=0; i < m_Shots.m_nItems; i++)
			{
				ScourgeGlowShot *pShot = (ScourgeGlowShot*)GetShot(i);
				if(pShot->m_nType == SHOT_SCOURGEGLOW && pShot->m_nIndex == nIndex)
					pShot->End();
			}
			break;
		}
	}
}


Shot* ShotMgr::AddShot(ShotMgr *pMgr, ObjectRef owner, int nType, bool bServer, char nID, ...)
{
	bool bNew = true;
	Shot *pShot = 0;

	if(nID >= 0)
	{
		for(int i=0; i < pMgr->m_Shots.m_nItems; i++)
		{
			Shot *pOld = pMgr->GetShot(i);
			if(pOld->m_nID == nID)
			{
				bNew = false;
				pShot = pOld;
				break;
			}
		}
	}

	va_list args;
	va_start(args, nID);
	switch(nType)
	{
		case SHOT_MAGMACANNON:
			if(!pShot)
				pShot = new MagmaCannonShot;
			pShot->Init(args);
			break;

		case SHOT_ZEROCANNON:
			if(!pShot)
				pShot = new ZeroCannonShot;
			pShot->Init(args);
			break;

		case SHOT_SCOURGE:
			if(!pShot)
				pShot = new ScourgeShot;
			pShot->Init(args);
			break;

		case SHOT_WINDBLADE:
			if(!pShot)
				pShot = new WindBladeShot;
			pShot->Init(args);
			break;

		case SHOT_STARGAZE:
			if(!pShot)
				pShot = new StargazeShot;
			pShot->Init(args);
			break;

		case SHOT_GALAXION:
			if(!pShot)
				pShot = new GalaxionShot;
			pShot->Init(args);
			break;

		case SHOT_DRACO:
			if(!pShot)
				pShot = new DracoShot;
			pShot->Init(args);
			break;

		case SHOT_TWISTER:
			if(!pShot)
				pShot = new TwisterShot;
			pShot->Init(args);
			break;

		case SHOT_SPIRITLANCE:
			if(!pShot)
				pShot = new SpiritLanceShot;
			pShot->Init(args);
			break;

		case SHOT_SCOURGEGLOW:
			if(!pShot)
				pShot = new ScourgeGlowShot;
			pShot->Init(args);
			break;
	}
	va_end(args);

	if(pShot)
	{
		pShot->m_hOwner = owner.m_hObject;
		pShot->m_nType = nType;
		if(!pShot->Start(bServer) || (bNew && !pMgr->m_Shots.AddItem(pShot)))
		{
			delete pShot;
			return 0;
		}
	}
	return pShot;
}


void ShotMgr::Update(float fTime)
{
	g_TickCounters.Start(g_nWeaponTicks);
	for(int i=0; i < m_Shots.m_nItems; i++)
	{
		m_Shots.m_pItems[i]->UpdateShot(fTime);
		if(m_Shots.m_pItems[i]->m_bDone)
		{
			m_Shots.DeleteItem(i);
			i--;
		}
	}
	g_TickCounters.Stop(g_nWeaponTicks);
}


void ShotMgr::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_Shots.m_nItems-1; i >= 0; i--)
	{
		m_Shots.m_pItems[i]->OnObjectRemove(object);
		Shot *pShot = m_Shots.m_pItems[i];
		if(object.m_hObject == pShot->m_hOwner && pShot->CanRemove())
		{
			m_Shots.DeleteItem(i);
			return;
		}
	}
}


void ShotMgr::Clear()
{
	for(int i=m_Shots.m_nItems-1; i >= 0; i--)
		m_Shots.m_pItems[i]->OnClear();
	m_Shots.DeleteAll();
}


Shot::Shot(ObjectRef &object) : ObjectEffect(object)
{
	m_bDone = false;
	m_hOwner = 0;
	m_nID = s_nNextID;
	s_nNextID++;
	if(s_nNextID < 0)
		s_nNextID = 0;
}


Shot::~Shot()
{
}


void Shot::Init(va_list args)
{
}


bool Shot::Start(bool bServer)
{
	return true;
}


bool Shot::IsDone()
{
	return false;
}


void Shot::Stop()
{
	m_bDone = true;
}


int Shot::GetIndex()
{
	return g_ShotMgr.m_Shots.FindItem(this);
}


bool Shot::CanRemove()
{
	return true;
}


void Shot::OnClear()
{
}


void Shot::OnObjectRemove(ObjectRef &object)
{
}
