// RechargeStation.cpp -- CRechargeStation, a station that gives health to Stargrave.
//
// object.lto 0x10001150 to 0x10001aa0. The names are ours, but for the names of the properties.

#include "RechargeStation.h"
#include "BossCommon.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "PropReader.h"
#include "Stargrave.h"

#define RECHARGE_HEALTH		1350.0f
#define BEAM_SPRITE			"sprites/credits/lightning.spr"


BEGIN_CLASS(CRechargeStation)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 32.0f, 96.0f, 32.0f, PF_HIDDEN | PF_DIMS)
	ADD_VECTORPROP_VAL_FLAG(Emitter1, 0.0f, 0.0f, 0.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(Emitter2, 0.0f, 0.0f, 0.0f, 0)
	ADD_STRINGPROP_FLAG(HalfDeadScriptObj, "", 0)
	ADD_STRINGPROP_FLAG(DeathScriptObj, "", 0)
END_CLASS_DEFAULT_FLAGS(CRechargeStation, CBaseStargrave, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CRechargeStation)		// 0x100013c0


static DamageBar g_RechargeBar(1, RECHARGE_HEALTH, "Charge Station", 3.0f);		// 0x1014f3f0


CRechargeStation::CRechargeStation()
{
	VEC_INIT(m_vEmitter1);
	VEC_INIT(m_vEmitter2);
	m_nState = RECHARGE_IDLE;
	m_nBeam1 = -1;
	m_nBeam2 = -1;
	m_fMaxHealth = RECHARGE_HEALTH;
}


void CRechargeStation::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 3)
		return;

	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = FLAG_SOLID | FLAG_TOUCH_NOTIFY;

	PropReader prop;
	char *pName;

	// Retail reads Emitter1 two times.
	prop.GetVector(&m_vEmitter1, "Emitter1");
#ifdef KISSSRC_MODERN
	prop.GetVector(&m_vEmitter2, "Emitter2");
#else
	prop.GetVector(&m_vEmitter2, "Emitter1");
#endif
	prop.GetString(&pName, "DeathScriptObj");
	COPY_SCRIPTNAME(m_DeathScriptObj, pName)
	prop.GetString(&pName, "HalfDeadScriptObj");
	COPY_SCRIPTNAME(m_HalfDeadScriptObj, pName)
}


void CRechargeStation::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	if(g_LevelStats.m_nDifficulty == 0)
		m_fMaxHealth *= 0.5f;
	else if(g_LevelStats.m_nDifficulty == 4)
		m_fMaxHealth *= 1.5f;

	g_RechargeBar.m_fMax = m_fMaxHealth;
	m_fHealth = m_fMaxHealth;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	m_bFindStargrave = true;

	DVector vMin(-32.0f, -96.0f, -32.0f);
	DVector vMax(32.0f, 96.0f, 32.0f);
	g_pServerDE->SetObjectDims(m_hObject, &vMin, &vMax);
	SetClipFlags(0x40);
	SetClipToFlags(0);
	m_bOn = false;
}


void CRechargeStation::Update()
{
	if(m_bFindStargrave == true)
		FindStargrave();

	if(m_nState == RECHARGE_IDLE)
		return;
	else if(m_nState == RECHARGE_DEAD)
		return;
	else if(m_nState == RECHARGE_ON)
		g_pServerDE->SetNextUpdate(m_hObject, 0.033f);
}


void CRechargeStation::Start()
{
	if(m_nState == RECHARGE_DEAD)
		return;

	m_nState = RECHARGE_ON;
	m_bOn = true;
	m_nBeam1 = StartBeam(m_hStargrave, "#lhand", &m_vEmitter1, BEAM_SPRITE, 0x4853);
	m_nBeam2 = StartBeam(m_hStargrave, "#rhand", &m_vEmitter2, BEAM_SPRITE, 0x4853);
}


void CRechargeStation::Stop()
{
	if(m_nState != RECHARGE_DEAD)
		m_nState = RECHARGE_IDLE;

	if(m_nBeam1 > -1)
	{
		StopBeam(m_nBeam1);
		m_nBeam1 = -1;
	}
	if(m_nBeam2 > -1)
	{
		StopBeam(m_nBeam2);
		m_nBeam2 = -1;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


void CRechargeStation::Unknown20(DamageInfo *pDamage)
{
	if(Unknown22() && m_nState != RECHARGE_DEAD)
	{
		float fOldHealth = m_fHealth;

		HOBJECT hAttacker = pDamage->m_hAttacker;
		if(CPlayerObj::FromHandle(hAttacker))
		{
			CStargrave *pStargrave = CStargrave::FromHandle(m_hStargrave.m_hObject);
			if(pStargrave)
				pStargrave->m_Unknown184 = g_pServerDE->GetTime();
		}

		m_fHealth -= pDamage->m_fDamage;
		if(m_fHealth <= 0.0f)
		{
			m_fHealth = 0.0f;
			Destroy();
		}
		else
		{
			DVector vDir;
			VEC_MULSCALAR(vDir, pDamage->m_vDir, -1.0f);
			StartSparks(m_hObject, BEAM_SPRITE, &pDamage->m_vPos, &vDir);
		}

		if(m_nState == RECHARGE_DEAD)
			HideDamageBar(&m_hObject);
		else
			ShowDamageBar(&m_hObject, m_fHealth, &g_RechargeBar);

		float fHalf = m_fMaxHealth * 0.5f;
		if(m_fHealth < fHalf && fOldHealth >= fHalf)
			RunScriptObject(m_HalfDeadScriptObj);
	}
}


void CRechargeStation::Destroy()
{
	m_nState = RECHARGE_DEAD;
	RunScriptObject(m_DeathScriptObj);
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


bool CRechargeStation::Unknown24()
{
	return m_nState == RECHARGE_DEAD;
}


void CRechargeStation::FindStargrave()
{
	ObjectList *pList = g_pServerDE->FindNamedObjects("CStargrave0");

	if(pList && pList->m_pFirstLink && pList->m_nInList > 0)
	{
		ObjectLink *pLink = pList->m_pFirstLink;
		while(pLink)
		{
			m_hStargrave.Set(pLink->m_hObject);
			CStargrave *pStargrave = CStargrave::FromHandle(m_hStargrave.m_hObject);
			if(pStargrave)
				pStargrave->AddStation(m_hObject);
			break;
		}
		g_pServerDE->RelinquishList(pList);
	}
	else
	{
		g_pServerDE->RelinquishList(pList);
		m_hStargrave.Clear();
	}
}


bool CRechargeStation::Unknown22()
{
	if(m_hStargrave)
	{
		CStargrave *pStargrave = CStargrave::FromHandle(m_hStargrave.m_hObject);
		if(pStargrave && pStargrave->m_nStage > 1)
			return true;
		return false;
	}

	return m_nState != RECHARGE_DEAD;
}
