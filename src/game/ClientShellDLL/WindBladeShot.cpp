// WindBladeShot.cpp -- the missile weapon, and what the client shows with its missile.
//
// cshell.dll 0x20097950 to 0x20098ae0. The names are ours.

#include <stdlib.h>
#include <string.h>
#include "WindBladeShot.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "ExternalData.h"
#include "IndexFile.h"
#include "Random.h"

typedef char CheckWindBlade[sizeof(WindBladeClientWeapon) == 0x320 ? 1 : -1];
typedef char CheckWindPuff[sizeof(WindPuff) == 0x34 ? 1 : -1];
typedef char CheckWindBladeShot[sizeof(WindBladeShot) == 0xd5c ? 1 : -1];
typedef char CheckNodeSprite[sizeof(NodeSprite) == 0x44 ? 1 : -1];

#define MAX_PUFFS			32
#define RIBBON_TURN_SPEED	400.0f		// degrees in a second
#define USERFLAG_SPRITE		0x01		// of the missile: it has a sprite

float g_fWindBladeDamageRadius = 300.0f;	// 0x20112cf8: only WindBlade.cpp of the server uses the value
float g_fWindBladePushRadius = 600.0f;		// 0x20112cfc


WindBladeClientWeapon::WindBladeClientWeapon(CClientShell *pShell)
{
	m_pType = &g_WindBlade;
	SetShell(pShell);
	ShowMissiles(-1);
	g_ExternalData.GetFloat("Windblade", "DamageRadius", &g_fWindBladeDamageRadius);
	g_ExternalData.GetFloat("Windblade", "PushRadius", &g_fWindBladePushRadius);
}


WindBladeClientWeapon::~WindBladeClientWeapon()
{
}


void WindBladeClientWeapon::Unknown9()
{
	ShowMissiles(-1);
}


int WindBladeClientWeapon::OnOtherKey(int i, char **ppArgs, int nArgs)
{
	if(stricmp(ppArgs[i-1], "hide_missile") == 0)
		ShowMissiles(GetAmmo() - m_pType->m_nAmmoPerShot);
	return i;
}


void WindBladeClientWeapon::ShowMissiles(int nAmmo)
{
	char *pNodes[NUM_HAND_MISSILES] = {"missile5", "missile4", "missile3", "missile2", "missile1"};
	bool bHide[NUM_HAND_MISSILES] = {false, false, false, false, false};

	if(nAmmo < 0)
		nAmmo = GetAmmo();

	int nPerShot = m_pType->m_nAmmoPerShot;
	for(int n = nPerShot * NUM_HAND_MISSILES - nAmmo; n >= nPerShot; n -= nPerShot)
		bHide[n / nPerShot - 1] = true;

	for(int i=0; i < NUM_HAND_MISSILES; i++)
		m_Model.HideNode(pNodes[i], bHide[i]);
	m_nMissileAmmo = nAmmo;
}


WindBladeShot::WindBladeShot()
	: Shot(m_Object)
{
	m_pSprite = 0;
	m_bEnding = false;
	m_bHit = false;
	g_pClientDE->GetObjectPos(m_Object, &m_vPos);
}


WindBladeShot::~WindBladeShot()
{
	Clear();
	m_Ribbon.Remove();
}


void WindBladeShot::Clear()
{
	m_Puffs.DeleteAll();
	if(m_pSprite)
	{
		delete m_pSprite;
		m_pSprite = 0;
	}
}


void WindBladeShot::Init(va_list args)
{
}


bool WindBladeShot::Start(bool bServer)
{
	m_Puffs.Create(MAX_PUFFS);
	m_PuffTimer.Start(0.0001f);
	float fStep = 180.0f / m_Puffs.m_nMax;
	for(float f = 0.0f; f < 180.0f; f += fStep)
		AddPuff(f);
	return true;
}


bool WindBladeShot::CanRemove()
{
	m_bHit = true;
	m_Ribbon.Update(0.0f);
	m_Ribbon.Stop();
	m_bEnding = true;
	Clear();
	m_Ribbon.EndLife();
	return false;
}


void WindBladeShot::UpdateShot(float fTime)
{
	if(!m_bEnding)
	{
		UpdatePuffs(fTime);
		if(m_pSprite || (g_pClientDE->GetObjectUserFlags(m_hOwner.m_hObject) & USERFLAG_SPRITE))
			UpdateSprite(fTime);
	}
	UpdateRibbon(fTime);
}


void WindBladeShot::UpdatePuffs(float fTime)
{
	if(m_PuffTimer.IsDone(fTime))
	{
		for(int i=0; i < 2; i++)
			AddPuff(0.0f);
		m_PuffTimer.Start(0.00001f);
	}

	for(int i=0; i < m_Puffs.m_nItems; i++)
	{
		if(!m_Puffs.Get(i)->Update(fTime))
		{
			m_Puffs.DeleteItem(i);
			i--;
		}
	}
}


void WindBladeShot::AddPuff(float fAngle)
{
	if(m_Puffs.m_nItems < m_Puffs.m_nMax)
	{
		WindPuff *pPuff = new WindPuff(m_hOwner, fAngle);
		if(pPuff)
		{
			if(!m_Puffs.AddItem(pPuff))
				delete pPuff;
		}
	}
}


void WindBladeShot::UpdateSprite(float fTime)
{
	if(!m_pSprite)
	{
		m_pSprite = new NodeSprite;
		if(m_pSprite)
		{
			m_pSprite->Setup(m_hOwner, SFX_NODESPRITE, g_pNodeIndices->FindFile("root"),
				g_pSpriteIndices->FindFile(g_WindBlade.m_pSprites[5]), 0.0f, 0.0f);
			m_pSprite->SetFadeOutTime(0.1f);
			m_pSprite->SetFadeInTime(0.1f);
			m_pSprite->SetAlpha(0.5f);
			DVector vScale(0.7f, 0.7f, 0.7f);
			g_pClientDE->SetObjectScale(m_pSprite->m_hObject, &vScale);
		}
	}
	if(m_pSprite)
		m_pSprite->Update(fTime);
}


void WindBladeShot::UpdateRibbon(float fTime)
{
	if(!m_Ribbon.m_Object)
	{
		m_Ribbon.m_pSource = this;
		m_Ribbon.m_pSprite = g_WindBlade.m_pSprites[2];
		m_Ribbon.m_fLife = 1.0f;
		m_Ribbon.Create();
		if(m_Ribbon.m_Object)
		{
			m_Ribbon.Start();
			m_Ribbon.m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 0.25f);
			m_Ribbon.m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 0.25f);
			m_Ribbon.m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
			m_Ribbon.m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
		}
		m_fTurn = (float)RandomInt(360);
	}

	if(!m_bEnding)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_hOwner, &vPos);
		DVector vLast = m_vPos;
		m_vMove = vPos - vLast;
		g_pClientDE->SetObjectPos(m_Ribbon.m_Object, &vPos);
	}

	Ribbon *pRibbon = &m_Ribbon;
	pRibbon->Update(fTime);
	if(!m_Ribbon.m_bActive)
	{
		pRibbon->Remove();
		m_bDone = true;
	}

	m_fTurn += fTime * RIBBON_TURN_SPEED;
	if(m_fTurn >= 360.0f)
		m_fTurn -= 360.0f;

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("mike_debug_weapon");
	if(hVar && g_pCommonLT->GetVarValueFloat(hVar) != 0.0f)
	{
		ConsolePrintf("collecting points: %d", (char)m_Ribbon.m_bEmit);
		ConsolePrintf("missile removed: %d", (char)m_bEnding);
	}
}


void WindBladeShot::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	Rotation rRot;
	g_pClientDE->GetObjectRotation(m_hOwner, &rRot);
	g_pClientDE->EulerRotateZ(&rRot, DEG_TO_RAD(m_fTurn));

	DVector vForward, vUp, vRight, vPos;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	g_pClientDE->GetObjectPos(m_hOwner, &vPos);
	if(m_bHit)
		vPos += m_vMove * g_pClientDE->GetFrameTime();
	else
	{
		m_vPos = vPos;
		vPos -= vForward * 12.0f;
	}
	*pPos1 = vPos + vRight * 4.0f;
	*pPos2 = vPos - vRight * 4.0f;
}


WindPuff::WindPuff(ObjectRef hMissile, float fAngle)
{
	m_hMissile = hMissile.m_hObject;

	ObjectCreateStruct create;
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | 0x10 | FLAG_NOLIGHT;
	strcpy(create.m_Filename, g_WindBlade.m_pSprites[1]);
	m_hObject = MakeObject(&create);
	if(m_hObject)
	{
		m_fAngle = fAngle;
		m_fTurn = (float)RandomInt(360);
		m_Unknown10 = false;
		m_Unknown30 = 0.4f;
		g_pClientDE->SetObjectColor(m_hObject, 0.0f, 0.0f, 1.0f, 1.0f);
	}
}


WindPuff::~WindPuff()
{
	if(g_pObjectHook)
		g_pObjectHook->OnDelete(m_hObject);
	g_pClientDE->DeleteObject(m_hObject);
}


bool WindPuff::Update(float fTime)
{
	m_fAngle += fTime * 75.0f;
	if(m_fAngle > 180.0f)
		m_fAngle = 180.0f;
	float fPart = m_fAngle * (1.0f/180.0f);

	Rotation rRot;
	DVector vDir;
	g_pClientDE->GetObjectRotation(m_hMissile, &rRot);
	rRot.GetForward(&vDir);
	m_fTurn += fTime * 600.0f;
	g_pClientDE->EulerRotateZ(&rRot, DEG_TO_RAD(m_fTurn));
	g_pClientDE->EulerRotateY(&rRot, DEG_TO_RAD(m_fAngle));
	g_pClientDE->SetObjectRotation(m_hObject, &rRot);

	DVector vForward, vMissile, vPos;
	rRot.GetForward(&vForward);
	g_pClientDE->GetObjectPos(m_hMissile, &vMissile);
	float fRadius = (1.0f - (1.0f - fPart) * fPart * 4.0f) * 8.0f + 4.0f;
	vPos = vMissile + vForward * fRadius;
	g_pClientDE->SetObjectPos(m_hObject, &vPos);

	{
		float c[4];
		g_pClientDE->GetObjectColor(m_hObject, &c[0], &c[1], &c[2], &c[3]);
		c[3] = 1.0f;
		g_pClientDE->SetObjectColor(m_hObject, c[0], c[1], c[2], c[3]);
	}
	{
		DVector vScale(0.03f, 0.03f, 0.03f);
		g_pClientDE->SetObjectScale(m_hObject, &vScale);
	}
	if(fPart == 1.0f)
		return false;
	return true;
}
