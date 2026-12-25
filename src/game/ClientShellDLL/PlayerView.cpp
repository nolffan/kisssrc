// PlayerView.cpp -- a player as the clients see it: the parts of the body, the weapon and the name.
//
// cshell.dll 0x200bfed0 to 0x200c3020. The names are ours.

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "PlayerView.h"
#include "ClientShell.h"
#include "InputLock.h"
#include "MouseLook.h"
#include "NetClient.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "StrCopy.h"
#include "TrigTable.h"
#include "WeaponEffect.h"

// The model that has each node: 0 = the torso, 1 = the body of the server. 0x20116b18.
static int s_nNodeBodies[NUM_VIEW_PARTS] =
{
	0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0
};

#include "PlayerParts.h"

// What a part of the body becomes when the body breaks.
struct PlayerGib
{
	char			*m_pModel;			// +0x00
	char			*m_pSkin;			// +0x04
};

static PlayerGib s_PartGibs[NUM_VIEW_PARTS] =		// 0x20117418
{
	{"models/gibs/player_r_hand.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_r_forearm.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_l_hand.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_l_forearm.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_r_foot.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_r_calf.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_l_foot.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_l_calf.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_waist.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_r_thigh.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_l_thigh.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_breastplate.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_r_uparm.abc", "skins/player/gibs_playerbody.dtx"},
	{"models/gibs/player_l_uparm.abc", "skins/player/gibs_playerbody.dtx"},
	{0, "skins/player/gibs_playerbody.dtx"},
	{0, 0},
};

// The head of each character.
static PlayerGib s_HeadGibs[4] =					// 0x20117498
{
	{"models/player/starbearer/pablo_head.abc", "skins/player/headgib_pablo.dtx"},
	{"models/player/beastking/patrick_head.abc", "skins/player/headgib_patrick.dtx"},
	{"models/player/starbearer/andy_head.abc", "skins/player/headgib_andy.dtx"},
	{"models/player/starbearer/gabe_head.abc", "skins/player/headgib_gabe.dtx"},
};

#define NAME_LEN			0x20
#define TITLE_LEN			0x40
#define VIEW_SKIN_LEN		0x7f
#define TORSO_MAX_TURN		1.04719758f		// 60 degrees: how much the torso can turn before the legs
#define TORSO_TURN_SPEED	5.23598766f		// 300 degrees for each second
#define TORSO_PITCH			0.196349546f

// Pieces of a body or of a wall, which fall. The class belongs to another
// file: 0x2005eec0 to 0x2005fxxx is not written here. The names are ours.
class GibMgr
{
	public:

		// The first makes the object, the second takes one that is there.
		void		Add(char *pModel, char *pSkin, DVector *pPos, DVector *pDir, Rotation *pRot,
						int p6, float fSpeed, float fScale, float fBounce, float fTime, int p11);	// 0x2005ef50
		void		Add(HLOCALOBJ hObject, DVector *pDir, int p3, float fSpeed, float fScale,
						float fBounce, float fTime, int p8);					// 0x2005f010
};

extern GibMgr	g_GibMgr;				// 0x201a0ef8


// A weapon that has no effects.
class NoWeaponEffect : public WeaponEffect
{
	public:

						NoWeaponEffect(PlayerView *pView);	// 0x200bfef0
		virtual			~NoWeaponEffect();					// slot 0: 0x200bffa0, 0x200bffc0
		virtual void	Remove();							// slot 1: 0x200bff10
		virtual void	Start();							// slot 2: 0x200bff20
		virtual void	Stop();								// slot 3: 0x200bff30
		virtual void	StartAttack();						// slot 4: 0x200bff40
		virtual bool	StopAttack();						// slot 5: 0x200bff50
		virtual void	Update(float fTime);				// slot 6: 0x200bff60
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// slot 10: 0x200bff90
		virtual bool	Unknown11(int p1, int p2);			// slot 11: 0x200bff70
		virtual void	Unknown12(int p1, int p2);			// slot 12: 0x200bff80
};

static NoWeaponEffect	s_NoWeapon(0);		// 0x201c8850


NoWeaponEffect::NoWeaponEffect(PlayerView *pView) : WeaponEffect(pView)
{
}

void NoWeaponEffect::Remove()
{
}

void NoWeaponEffect::Start()
{
}

void NoWeaponEffect::Stop()
{
}

void NoWeaponEffect::StartAttack()
{
}

bool NoWeaponEffect::StopAttack()
{
	return false;
}

void NoWeaponEffect::Update(float fTime)
{
}

bool NoWeaponEffect::Unknown11(int p1, int p2)
{
	return false;
}

void NoWeaponEffect::Unknown12(int p1, int p2)
{
}

void NoWeaponEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
}

NoWeaponEffect::~NoWeaponEffect()
{
}


// ----------------------------------------------------------------------- //
//	PlayerView
// ----------------------------------------------------------------------- //

PlayerView::PlayerView()
{
	Init();
}


PlayerView::~PlayerView()
{
	Term();

	for(int i=0; i < NUM_VIEW_WEAPONS; i++)
	{
		if(m_pWeapons[i] && m_pWeapons[i] != &s_NoWeapon)
		{
			delete m_pWeapons[i];
			m_pWeapons[i] = 0;
		}
	}
	ClearWeapons();
}


void PlayerView::Init()
{
	m_nID = 0;
	m_fScore = 0.0f;
	m_Unknown08 = 0;
	VEC_SET(m_vColor, 0.5f, 0.5f, 0.5f);
	m_Name[0] = 0;
	m_Title[0] = 0;
	m_nCharacter = 0;
	m_nWeapon = 0;
	m_dwFlags = 0;
	m_Unknown1b8 = false;
	m_dwUserFlags = 0;
	memset(m_hParts, 0, sizeof(m_hParts));
	memset(m_Attachments, 0, sizeof(m_Attachments));
	m_hObject = 0;
	m_hTorso = 0;
	m_fTorsoYaw = 0.0f;
	m_nAnim = 0;
	m_bLoop = false;
	m_bNewAnim = false;
	m_bTurn = false;
	m_bDead = false;
	m_nColor = 0;
	m_bMask = false;
	m_bGone = false;
	ClearWeapons();
	m_Death.m_bSet = false;

	m_Lightning[0].SetMax(32);
	m_Lightning[0].SetColorMode(1);
	m_Lightning[0].SetSprite("sprites/beams/lightning.spr");
	m_Lightning[0].m_fScaleV = 10.0f;
	m_Lightning[1].SetMax(32);
	m_Lightning[1].SetColorMode(1);
	m_Lightning[1].SetSprite("sprites/beams/lightning.spr");
	m_Lightning[1].m_fScaleV = 10.0f;

	m_fAngle1 = 0.0f;
	m_fAngle2 = 0.0f;
	m_LightningColor.Set(240.0f/255.0f, 192.0f/255.0f, 0.0f, 0.15f);
	m_fPhase = 0.0f;
}


void PlayerView::ClearWeapons()
{
	m_pWeapons[0] = &s_NoWeapon;
	m_pWeapons[3] = &s_NoWeapon;
	m_pWeapons[1] = &s_NoWeapon;
	m_pWeapons[2] = &s_NoWeapon;
	m_pWeapons[4] = &s_NoWeapon;
	m_pWeapons[5] = &s_NoWeapon;
	m_pWeapons[6] = &s_NoWeapon;
	m_pWeapons[7] = &s_NoWeapon;
	m_pWeapons[8] = &s_NoWeapon;
	m_pWeapons[9] = &s_NoWeapon;
	m_pWeapons[10] = &s_NoWeapon;
	m_pWeapons[11] = &s_NoWeapon;
	m_pWeapons[12] = &s_NoWeapon;
}


// The player of this client has other weapons.
void PlayerView::CreateWeapons()
{
	DBYTE nOwnID = g_NetClient.m_nID;
	if(m_nID != nOwnID && g_pClientShell->IsNetClient())
	{
		m_pWeapons[3] = new ThornBladeEffect(this);
		m_pWeapons[2] = new PunisherEffect(this);
		m_pWeapons[4] = new TwisterEffect(this);
		m_pWeapons[1] = new BeastClawsEffect(this);
		m_pWeapons[6] = new MagmaCannonEffect(this);
		m_pWeapons[7] = new ZeroCannonEffect(this);
		m_pWeapons[9] = new DracoEffect(this);
		m_pWeapons[12] = new StargazeEffect(this);
		m_pWeapons[5] = new ScourgeEffect(this);
		m_pWeapons[0] = new FistsEffect(this);
		m_pWeapons[8] = new WindBladeEffect(this);
		m_pWeapons[10] = new GalaxionEffect(this);
		m_pWeapons[11] = new SpiritLanceEffect(this);
	}
	else
		ClearWeapons();
}


void PlayerView::StopWeapons()
{
	for(int i=0; i < NUM_VIEW_WEAPONS; i++)
	{
		if(m_pWeapons[i] && m_pWeapons[i] != &s_NoWeapon)
		{
			m_pWeapons[i]->StopAttack();
			m_pWeapons[i]->Stop();
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PlayerView::Copy   [0x200c05d0]
//
//	NOTE:		RETAIL BUG: the title gets the name, and the copy of the
//				attachments has the number of parts: it writes over the next
//				members, which are copied again later. Nothing calls it.
// ----------------------------------------------------------------------- //

void PlayerView::Copy(PlayerView *pOther)
{
	m_nID = pOther->m_nID;
	m_fScore = pOther->m_fScore;
	m_Unknown08 = pOther->m_Unknown08;
	m_nCharacter = pOther->m_nCharacter;
	m_nWeapon = pOther->m_nWeapon;
	m_dwFlags = pOther->m_dwFlags;
	m_nColor = pOther->m_nColor;
	m_dwUserFlags = pOther->m_dwUserFlags;
	VEC_COPY(m_vColor, pOther->m_vColor);
	strncpy(m_Name, pOther->m_Name, NAME_LEN);
	m_Name[NAME_LEN] = 0;
	strncpy(m_Title, pOther->m_Name, TITLE_LEN);
	m_Title[TITLE_LEN] = 0;
	memcpy(m_hParts, pOther->m_hParts, sizeof(m_hParts));
	memcpy(m_Attachments, pOther->m_Attachments, NUM_VIEW_PARTS * sizeof(ViewAttachment));
	m_hObject = pOther->m_hObject;
	m_hTorso = pOther->m_hTorso;
	ROT_COPY(m_rWaist, pOther->m_rWaist);
	VEC_COPY(m_vPos, pOther->m_vPos);
	VEC_COPY(m_vUp, pOther->m_vUp);
	VEC_COPY(m_vRight, pOther->m_vRight);
	VEC_COPY(m_vForward, pOther->m_vForward);
	m_fPitch = pOther->m_fPitch;
	m_fYaw = pOther->m_fYaw;
	m_fTorsoYaw = pOther->m_fTorsoYaw;
	m_nAnim = pOther->m_nAnim;
	m_bLoop = pOther->m_bLoop;
	m_bTurn = pOther->m_bTurn;
	m_bNewAnim = pOther->m_bNewAnim;
	m_Unknown169 = pOther->m_Unknown169;
	m_bDead = pOther->m_bDead;
	m_bMask = pOther->m_bMask;
	m_Death = pOther->m_Death;
	m_Unknown1b8 = pOther->m_Unknown1b8;
	m_bGone = pOther->m_bGone;
	memcpy(m_pWeapons, pOther->m_pWeapons, sizeof(m_pWeapons));
}


void PlayerView::SetFlags(DDWORD dwNew, DDWORD dwOld, bool bNew)
{
	int nOldWeapon = ((int)dwOld >> VIEWFLAG_WEAPONSHIFT) & VIEWFLAG_WEAPONMASK;
	int nNewWeapon = ((int)dwNew >> VIEWFLAG_WEAPONSHIFT) & VIEWFLAG_WEAPONMASK;
	DDWORD dwOldArmor = dwOld & VIEWFLAG_ARMOR;
	DDWORD dwNewArmor = dwNew & VIEWFLAG_ARMOR;

	if(bNew == true && m_hTorso)
	{
		g_pClientDE->DeleteObject(m_hTorso);
		m_hTorso = 0;
	}

	if(!m_hTorso)
	{
		if(!g_pClientShell->IsNetClient())
		{
			if(m_nCharacter == 0)
				m_hTorso = CreatePart("models/player/starbearer/pablo_torso.abc", "skins/player/starbearer/pablo.dtx", true);
			else if(m_nCharacter == 1)
				m_hTorso = CreatePart("models/player/beastking/patrick_torso.abc", "skins/player/beastking/patrick.dtx", true);
			else if(m_nCharacter == 2)
				m_hTorso = CreatePart("models/player/celestial/andy_torso.abc", "skins/player/celestial/andy.dtx", true);
			else if(m_nCharacter == 3)
				m_hTorso = CreatePart("models/player/demon/gabe_torso.abc", "skins/player/demon/gabe.dtx", true);
		}
		else
		{
			if(m_nCharacter == 0)
				m_hTorso = CreatePart("models/player/starbearer/pablo_torso.abc", "skins/player/starbearer/pablo_m.dtx", true);
			else if(m_nCharacter == 1)
				m_hTorso = CreatePart("models/player/beastking/patrick_torso.abc", "skins/player/beastking/patrick_m.dtx", true);
			else if(m_nCharacter == 2)
				m_hTorso = CreatePart("models/player/celestial/andy_torso.abc", "skins/player/celestial/andy_m.dtx", true);
			else if(m_nCharacter == 3)
				m_hTorso = CreatePart("models/player/demon/gabe_torso.abc", "skins/player/demon/gabe_m.dtx", true);
		}

		HideNodes(0, true);
		g_pClientDE->SetModelNodeHideStatus(m_hTorso, "head", true);
		g_pClientDE->SetObjectClientFlags(m_hTorso, 2);
	}

	UpdateArmor(dwNewArmor, dwOldArmor);
	UpdateWeapon(nNewWeapon, nOldWeapon, dwNewArmor, dwOldArmor);
	m_dwFlags = dwNewArmor;
}


void PlayerView::UpdateArmor(DDWORD dwNew, DDWORD dwOld)
{
	if((dwNew & VIEWFLAG_ARMOR_FEET) && !(dwOld & VIEWFLAG_ARMOR_FEET))
	{
		AddArmor(1);
		DVector vOffset;
		VEC_SET(vOffset, 0.0f, 0.0f, 0.0f);
		g_pClientDE->SetModelUnknown_0x1a0(m_hObject, &vOffset);
	}
	else if(!(dwNew & VIEWFLAG_ARMOR_FEET) && (dwOld & VIEWFLAG_ARMOR_FEET))
	{
		RemoveArmor(1);
		DVector vOffset;
		VEC_SET(vOffset, 0.0f, -6.0f, 0.0f);
		g_pClientDE->SetModelUnknown_0x1a0(m_hObject, &vOffset);
	}

	if((dwNew & VIEWFLAG_ARMOR_HIPS) && !(dwOld & VIEWFLAG_ARMOR_HIPS))
		AddArmor(2);
	else if(!(dwNew & VIEWFLAG_ARMOR_HIPS) && (dwOld & VIEWFLAG_ARMOR_HIPS))
		RemoveArmor(2);

	if((dwNew & VIEWFLAG_ARMOR_TORSO) && !(dwOld & VIEWFLAG_ARMOR_TORSO))
		AddArmor(3);
	else if(!(dwNew & VIEWFLAG_ARMOR_TORSO) && (dwOld & VIEWFLAG_ARMOR_TORSO))
		RemoveArmor(3);

	if((dwNew & VIEWFLAG_ARMOR_SHOULDERS) && !(dwOld & VIEWFLAG_ARMOR_SHOULDERS))
		AddArmor(4);
	else if(!(dwNew & VIEWFLAG_ARMOR_SHOULDERS) && (dwOld & VIEWFLAG_ARMOR_SHOULDERS))
		RemoveArmor(4);

	if((dwNew & VIEWFLAG_ARMOR_HEAD) && !(dwOld & VIEWFLAG_ARMOR_HEAD))
		AddArmor(5);
	else if(!(dwNew & VIEWFLAG_ARMOR_HEAD) && (dwOld & VIEWFLAG_ARMOR_HEAD))
		RemoveArmor(5);

	if(m_nCharacter == 0)
		UpdateStarbearer(dwNew, dwOld);
	else if(m_nCharacter == 1)
		UpdateBeastKing(dwNew, dwOld);
	else if(m_nCharacter == 2)
		UpdateCelestial(dwNew, dwOld);
	else if(m_nCharacter == 3)
		UpdateDemon(dwNew, dwOld);
}


// The full name of a skin. A name without an extension gets the end of pFormat.
static inline void MakeSkinName(char *pDest, char *pSkin, char *pFormat)
{
	if(pSkin[strlen(pSkin) - 4] != '.')
		sprintf(pDest, pFormat, pSkin);
	else
		CopyPathName(pDest, pSkin);
}


void PlayerView::AddArmor(int nPart)
{
	if(nPart < 0 || nPart >= 7)
		return;

	PlayerPart *pPart = s_PlayerParts[nPart];
	for(int i=0; pPart[i].m_nNode != PART_END; i++)
	{
		int nNode = pPart[i].m_nNode;
		if(m_hParts[nNode])
		{
			g_pClientDE->DeleteObject(m_hParts[nNode]);
			m_hParts[nNode] = 0;
		}

		HLOCALOBJ hBody = s_nNodeBodies[nNode] == 0 ? m_hTorso : m_hObject;
		if(!pPart[i].m_Models)
			g_pClientDE->SetModelNodeHideStatus(hBody, g_PartNodes[nNode], true);
		else
		{
			char skin[VIEW_SKIN_LEN];

			g_pClientDE->SetModelNodeHideStatus(hBody, g_PartNodes[nNode], pPart[i].m_bHideNode);
			if(g_pClientShell->IsNetClient() == true || m_bMask == true)
				MakeSkinName(skin, pPart[i].m_Skins[m_nCharacter], "%s_m.dtx");
			else
				MakeSkinName(skin, pPart[i].m_Skins[m_nCharacter], "%s.dtx");

			HLOCALOBJ hPart = CreatePart(pPart[i].m_Models[m_nCharacter], skin, true);
			m_hParts[nNode] = hPart;

			DVector vScale;
			VEC_SET(vScale, pPart[i].m_Scale[0], pPart[i].m_Scale[1], pPart[i].m_Scale[2]);
			g_pClientDE->SetObjectScale(hPart, &vScale);
		}
	}
}


void PlayerView::RemoveArmor(int nPart)
{
	if(nPart < 0 || nPart >= 7)
		return;

	PlayerPart *pPart = s_PlayerParts[nPart];
	if(!pPart)
		return;

	for(int i=0; pPart[i].m_nNode != PART_END; i++)
	{
		int nNode = pPart[i].m_nNode;
		if(m_hParts[nNode])
		{
			g_pClientDE->DeleteObject(m_hParts[nNode]);
			m_hParts[nNode] = 0;
		}
		g_pClientDE->SetModelNodeHideStatus(s_nNodeBodies[nNode] == 0 ? m_hTorso : m_hObject, g_PartNodes[nNode], false);
	}
}


void PlayerView::RemoveAll()
{
	int i;
	for(i=0; i < 7; i++)
		RemoveArmor(i);

	PlayerAttachment *pInfo = 0;
	switch(m_nCharacter)
	{
		case 0:
			pInfo = s_StarbearerAttachments;
			break;
		case 1:
			pInfo = s_BeastKingAttachments;
			break;
		case 2:
			pInfo = s_CelestialAttachments;
			break;
		case 3:
			pInfo = s_DemonAttachments;
			break;
	}
	if(pInfo)
	{
		for(i=0; pInfo[i].m_nNode != PART_END; i++)
			RemoveAttachment(&pInfo[i], 0);
	}

	for(i=0; i < NUM_VIEW_WEAPONS; i++)
		RemoveWeapon(i);
}


void PlayerView::UpdateAttachments(DDWORD dwNew, DDWORD dwOld, PlayerAttachment *pTable)
{
	for(int i=0; pTable[i].m_nNode != PART_END; i++)
	{
		if(!pTable[i].m_dwShowFlag)
		{
			DDWORD dwFlag = pTable[i].m_dwHideFlag;
			bool bHide = (dwFlag & dwNew) && !(dwOld & dwFlag);

			if((!(dwFlag & dwNew) && (dwOld & dwFlag)) ||
				(!m_Attachments[pTable[i].m_nSlot].m_hObject && (dwFlag & dwNew) != dwFlag))
				AddAttachment(&pTable[i]);
			else if(bHide == true)
				RemoveAttachment(&pTable[i], dwNew);
		}
		else
		{
			DDWORD dwFlag = pTable[i].m_dwShowFlag;
			bool bShow = (dwFlag & dwNew) && !(dwOld & dwFlag);
			bool bHide = !(dwFlag & dwNew) && (dwOld & dwFlag);

			if(bShow == true)
				AddAttachment(&pTable[i]);
			else if(bHide == true)
				RemoveAttachment(&pTable[i], dwNew);
		}
	}
}


void PlayerView::UpdateStarbearer(DDWORD dwNew, DDWORD dwOld)
{
	UpdateAttachments(dwNew, dwOld, s_StarbearerAttachments);
}


void PlayerView::UpdateBeastKing(DDWORD dwNew, DDWORD dwOld)
{
	UpdateAttachments(dwNew, dwOld, s_BeastKingAttachments);
}


void PlayerView::UpdateCelestial(DDWORD dwNew, DDWORD dwOld)
{
	UpdateAttachments(dwNew, dwOld, s_CelestialAttachments);
}


void PlayerView::UpdateDemon(DDWORD dwNew, DDWORD dwOld)
{
	UpdateAttachments(dwNew, dwOld, s_DemonAttachments);
}


void PlayerView::AddAttachment(PlayerAttachment *pInfo)
{
	if(!pInfo)
		return;

	int nSlot = pInfo->m_nSlot;
	int nNode = pInfo->m_nNode;
	if(m_Attachments[nSlot].m_hObject)
	{
		g_pClientDE->DeleteObject(m_Attachments[nSlot].m_hObject);
		m_Attachments[nSlot].m_hObject = 0;
	}
	if(!pInfo->m_pModel)
		return;

	HLOCALOBJ hBody = s_nNodeBodies[nNode] == 0 ? m_hTorso : m_hObject;
	if(pInfo->m_bHideNode == true)
		g_pClientDE->SetModelNodeHideStatus(hBody, g_PartNodes[nNode], true);

	char skin[VIEW_SKIN_LEN];
	if(g_pClientShell->IsNetClient() == true || m_bMask == true)
		MakeSkinName(skin, pInfo->m_pSkin, "%s_m.dtx");
	else
		MakeSkinName(skin, pInfo->m_pSkin, "%s.dtx");

	m_Attachments[nSlot].m_hObject = CreatePart(pInfo->m_pModel, skin, true);
	m_Attachments[nSlot].m_nNode = nNode;
	m_Attachments[nSlot].m_bCopyAnim = pInfo->m_bCopyAnim;

	DVector vScale;
	VEC_SET(vScale, pInfo->m_Scale[0], pInfo->m_Scale[1], pInfo->m_Scale[2]);
	g_pClientDE->SetObjectScale(m_Attachments[nSlot].m_hObject, &vScale);
}


void PlayerView::RemoveAttachment(PlayerAttachment *pInfo, DDWORD dwFlags)
{
	if(!pInfo)
		return;

	HLOCALOBJ *pObject = &m_Attachments[pInfo->m_nSlot].m_hObject;
	if(*pObject)
	{
		g_pClientDE->DeleteObject(*pObject);
		*pObject = 0;
	}

	if(pInfo->m_bHideNode == true)
	{
		if(!pInfo->m_dwHideFlag || (pInfo->m_dwHideFlag & dwFlags) != pInfo->m_dwHideFlag)
			g_pClientDE->SetModelNodeHideStatus(s_nNodeBodies[pInfo->m_nNode] == 0 ? m_hTorso : m_hObject, g_PartNodes[pInfo->m_nNode], false);
	}
}


// The armor of the hands and the weapon use the same nodes.
void PlayerView::UpdateWeapon(int nNew, int nOld, DDWORD dwNew, DDWORD dwOld)
{
	bool bHands = false;

	if((dwNew & VIEWFLAG_ARMOR_HANDS) && !(dwOld & VIEWFLAG_ARMOR_HANDS))
	{
		AddArmor(0);
		bHands = true;
	}
	else if(!(dwNew & VIEWFLAG_ARMOR_HANDS) && (dwOld & VIEWFLAG_ARMOR_HANDS))
	{
		RemoveArmor(0);
		bHands = true;
	}

	bool bWeapon = false;
	if(nNew != nOld)
		bWeapon = true;

	if(bHands || bWeapon)
	{
		RemoveWeapon(nOld);
		if(bWeapon == true && !bHands)
		{
			if(dwNew & VIEWFLAG_ARMOR_HANDS)
				AddArmor(0);
			else
				RemoveArmor(0);
		}
		AddWeapon(nNew);
	}
}


void PlayerView::RemoveWeapon(int nWeapon)
{
	if(nWeapon < 0 || nWeapon >= NUM_VIEW_WEAPONS)
		return;

	if(m_pWeapons[nWeapon])
		m_pWeapons[nWeapon]->Stop();

	PlayerWeaponModel *pModel = s_WeaponModels[nWeapon];
	for(int i=0; pModel[i].m_nNode != PART_END; i++)
	{
		int nNode = pModel[i].m_nNode;
		if(m_hParts[nNode])
		{
			g_pClientDE->DeleteObject(m_hParts[nNode]);
			m_hParts[nNode] = 0;
		}
		g_pClientDE->SetModelNodeHideStatus(s_nNodeBodies[nNode] == 0 ? m_hTorso : m_hObject, g_PartNodes[nNode], false);
	}

	if(m_pWeapons[nWeapon])
		m_pWeapons[nWeapon]->Clear();
}


void PlayerView::AddWeapon(int nWeapon)
{
	if(nWeapon < 0 || nWeapon >= NUM_VIEW_WEAPONS)
		return;

	m_nWeapon = nWeapon;
	PlayerWeaponModel *pModel = s_WeaponModels[nWeapon];
	if(m_pWeapons[nWeapon])
		m_pWeapons[nWeapon]->Clear();
	if(m_pWeapons[nWeapon])
		m_pWeapons[nWeapon]->SetObject(m_hObject);

	for(int i=0; pModel[i].m_nNode != PART_END; i++)
	{
		int nNode = pModel[i].m_nNode;
		if(m_hParts[nNode])
		{
			g_pClientDE->DeleteObject(m_hParts[nNode]);
			m_hParts[nNode] = 0;
		}

		HLOCALOBJ hBody = s_nNodeBodies[nNode] == 0 ? m_hTorso : m_hObject;
		if(!pModel[i].m_pModel)
			g_pClientDE->SetModelNodeHideStatus(hBody, g_PartNodes[nNode], true);
		else
		{
			g_pClientDE->SetModelNodeHideStatus(hBody, g_PartNodes[nNode], !pModel[i].m_bKeepNode);
			m_hParts[nNode] = CreatePart(pModel[i].m_pModel, pModel[i].m_pSkin, false);
		}
	}

	if(m_pWeapons[nWeapon])
	{
		m_pWeapons[nWeapon]->SetParts(m_hParts);
		m_pWeapons[nWeapon]->Start();
	}
}


void PlayerView::Update()
{
	ReadState();
	PlaceTorso();

	int i;
	for(i=0; i < NUM_VIEW_PARTS; i++)
	{
		if(m_hParts[i])
		{
			DVector vPos;
			Rotation rRot;
			g_pClientDE->GetModelNodeTransform(s_nNodeBodies[i] == 0 ? m_hTorso : m_hObject, g_PartNodes[i], &vPos, &rRot);
			if(i == PART_HEAD)
				PlaceHead(m_hParts[PART_HEAD], &vPos, &rRot);
			else
				g_pClientDE->SetObjectPosAndRotation(m_hParts[i], &vPos, &rRot);
		}
	}

	HMODELANIM hAnim = (HMODELANIM)-1;
	DBOOL bLoop = false;
	for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
	{
		if(m_Attachments[i].m_hObject)
		{
			int nNode = m_Attachments[i].m_nNode;
			HLOCALOBJ hBody = s_nNodeBodies[nNode] == 0 ? m_hTorso : m_hObject;

			if(m_Attachments[i].m_bCopyAnim == true)
			{
				if(hAnim == (HMODELANIM)-1)
				{
					hAnim = g_pClientDE->GetModelAnimation(hBody);
					bLoop = g_pClientDE->GetModelLooping(hBody);
				}
				if(g_pClientDE->GetModelAnimation(m_Attachments[i].m_hObject) != hAnim)
				{
					g_pClientDE->SetModelAnimation(m_Attachments[i].m_hObject, hAnim);
					g_pClientDE->SetModelLooping(m_Attachments[i].m_hObject, bLoop);
				}
			}

			DVector vPos;
			Rotation rRot;
			g_pClientDE->GetModelNodeTransform(hBody, g_PartNodes[nNode], &vPos, &rRot);
			if(nNode == PART_HEAD)
				PlaceHead(m_Attachments[i].m_hObject, &vPos, &rRot);
			else
				g_pClientDE->SetObjectPosAndRotation(m_Attachments[i].m_hObject, &vPos, &rRot);
		}
	}

	// In this type of game, the head shows the score.
	GameInfo *pGame = &g_NetClient.m_Game;
	if(pGame && g_pClientShell->IsNetClient() && pGame->m_nType == GAMETYPE_CONQUER)
	{
		float fHigh = -99999.0f;
		float fLow = 99999.0f;
		for(PlayerViewItem *pItem = g_NetClient.m_Views.m_pFirst; pItem; pItem = pItem->m_pNext)
		{
			PlayerView *pView = &pItem->m_View;
			if(pView)
			{
				if(pView->m_fScore > fHigh)
					fHigh = pView->m_fScore;
				if(pView->m_fScore < fLow)
					fLow = pView->m_fScore;
			}
		}

		float fScale = 1.0f;
		if(m_fScore == fHigh)
			fScale = 2.0f;
		else if(m_fScore == fLow)
			fScale = 0.5f;

		float fHead = 1.0f;
		if(fScale != 1.0f)
		{
			switch(m_nCharacter)
			{
				case 0:
					fHead = 0.95f;
					break;
				case 1:
					fHead = 1.05f;
					break;
				case 2:
					fHead = 0.95f;
					break;
				case 3:
					fHead = 0.95f;
					break;
			}
		}

		fScale *= fHead;
		DVector vScale(fScale, fScale, fScale);
		g_pClientDE->SetObjectScale(m_Attachments[0].m_hObject, &vScale);
		DVector vHead = vScale;
		g_pClientDE->SetObjectScale(m_hParts[PART_HEAD], &vHead);
	}

	if(m_pWeapons[m_nWeapon])
		m_pWeapons[m_nWeapon]->Update(g_pClientDE->GetFrameTime());

	if(this != g_NetClient.m_Views.Find(g_NetClient.m_nID))
		UpdateLightning(g_pClientDE->GetFrameTime(), (g_pClientDE->GetObjectUserFlags2(m_hObject) >> 25) & 1);
}


HLOCALOBJ PlayerView::CreatePart(char *pModel, char *pSkin, bool bColor)
{
	ObjectCreate create((DBYTE)OT_MODEL);

	create.SetFilename(pModel);
	create.SetSkinName(pSkin);
	*create.m_pFlags = 0x488;
	if((g_pClientShell->m_bHidePlayer == true || m_nID != g_NetClient.m_nID) && !m_bGone)
		*create.m_pFlags |= FLAG_VISIBLE;
	if(bColor == true && (g_pClientShell->IsNetClient() == true || m_bMask == true))
		*create.m_pFlags |= FLAG_MODELTINT;

	HLOCALOBJ hObject = CreateObject(&create);
	if(bColor == true && (g_pClientShell->IsNetClient() == true || m_bMask == true))
		g_pClientDE->SetObjectColor(hObject, m_vColor.x, m_vColor.y, m_vColor.z, 1.0f);
	return hObject;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PlayerView::ShowNodes   [0x200c1b50]
//
//	NOTE:		RETAIL BUG: the two loops read one item after the end of the tables.
// ----------------------------------------------------------------------- //

void PlayerView::ShowNodes()
{
	int i;
	for(i=0; i <= NUM_VIEW_PARTS; i++)
	{
		if(s_nNodeBodies[i] == 1)
			g_pClientDE->SetModelNodeHideStatus(m_hObject, g_PartNodes[i], false);
	}
	for(i=0; i <= NUM_VIEW_PARTS; i++)
	{
		if(s_nNodeBodies[i] == 0 && i != PART_HEAD)
			g_pClientDE->SetModelNodeHideStatus(m_hTorso, g_PartNodes[i], false);
	}
}


// Changes only the flag FLAG_VISIBLE.
#define SHOW_OBJECT(hObject, bShow)													\
{																					\
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hObject);							\
	if(bShow == true)																\
		dwFlags |= FLAG_VISIBLE;													\
	else																			\
		dwFlags &= ~FLAG_VISIBLE;													\
	g_pClientDE->SetObjectFlags(hObject, dwFlags);									\
}


void PlayerView::Show(bool bShow)
{
	int i;
	for(i=0; i < NUM_VIEW_PARTS; i++)
	{
		if(m_hParts[i])
			SHOW_OBJECT(m_hParts[i], bShow);
	}
	for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
	{
		if(m_Attachments[i].m_hObject)
			SHOW_OBJECT(m_Attachments[i].m_hObject, bShow);
	}
	SHOW_OBJECT(m_hTorso, bShow);
}


void PlayerView::Term()
{
	int i;
	for(i=0; i < NUM_VIEW_PARTS; i++)
	{
		if(m_hParts[i])
		{
			g_pClientDE->DeleteObject(m_hParts[i]);
			m_hParts[i] = 0;
		}
	}
	for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
	{
		if(m_Attachments[i].m_hObject)
		{
			g_pClientDE->DeleteObject(m_Attachments[i].m_hObject);
			m_Attachments[i].m_hObject = 0;
		}
	}

	StopWeapons();
	if(g_pClientDE && m_hTorso)
		g_pClientDE->DeleteObject(m_hTorso);
	m_hTorso = 0;
	m_nWeapon = 0;
	m_dwFlags = 0;
	m_dwUserFlags = 0;
	m_Lightning[0].Clear();
	m_Lightning[1].Clear();
}


void PlayerView::HideNodes(int nBody, bool bHide)
{
	HLOCALOBJ hBody = nBody == 1 ? m_hTorso : m_hObject;

	for(int i=0; i < NUM_VIEW_PARTS; i++)
	{
		if(s_nNodeBodies[i] == nBody)
			g_pClientDE->SetModelNodeHideStatus(hBody, g_PartNodes[i], bHide);
	}
}


void PlayerView::SetAngles(float fYaw, float fPitch)
{
	m_fYaw = fYaw;
	m_fPitch = fPitch;
	m_fTorsoYaw = fYaw;
	SetLookAngles(fYaw, fPitch);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PlayerView::ReadState   [0x200c1dd0]
//	PURPOSE:	The place of the waist, and the state that the server puts in
//				the user flags of the object
// ----------------------------------------------------------------------- //

void PlayerView::ReadState()
{
	g_pClientDE->GetModelNodeTransform(m_hObject, "Waist", &m_vPos, &m_rWaist);
	g_pClientDE->GetRotationVectors(&m_rWaist, &m_vUp, &m_vRight, &m_vForward);
	m_vPos += m_vUp * 5.0f;

	DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(m_hObject);
	bool bOldDead = m_bDead;
	m_bDead = (dwFlags >> 18) & 1;

	if(bOldDead && !m_bDead)
	{
		if(m_pWeapons[m_nWeapon])
			m_pWeapons[m_nWeapon]->Start();
	}

	if(!m_bDead)
	{
		m_fPitch = (float)(signed char)dwFlags * (MATH_HALFPI/127.0f) * -1.0f;
		m_fYaw = (float)(int)((dwFlags >> 8) & 0xff) * (MATH_CIRCLE/255.0f);
	}
	else if(!bOldDead)
	{
		m_Death.m_fPitch = m_fPitch;
		m_Death.m_fYaw = m_fYaw;
		m_Death.m_nCharacter = m_nCharacter;

		HMODELANIM hAnim = g_pClientDE->GetAnimIndex(m_hTorso, "DeathA");
		if(!m_Death.m_bSet)
		{
			m_Death.m_hAnim = hAnim;
			m_Death.m_nAnim = m_nAnim;
		}
		m_Death.m_bSet = true;

		if(m_pWeapons[m_nWeapon])
			m_pWeapons[m_nWeapon]->Stop();
		g_pClientDE->SetModelAnimation(m_hTorso, hAnim);
		g_pClientDE->SetModelLooping(m_hTorso, false);
	}
	m_bTurn = (dwFlags >> 20) & 1;
}


void PlayerView::PlaceDeadTorso()
{
	g_pClientDE->SetObjectPosAndRotation(m_hTorso, &m_vPos, &m_rWaist);
	g_pClientDE->SetModelAnimation(m_hTorso, m_nAnim);
	g_pClientDE->SetModelLooping(m_hTorso, m_bLoop);
}


// Gives an angle from 0 to a full circle.
static float WrapAngle(float fAngle)								// 0x200c23c0
{
	if(fAngle > MATH_CIRCLE)
		return fAngle - (float)floor(fAngle * (1.0f/MATH_CIRCLE)) * MATH_CIRCLE;
	if(fAngle < 0.0f)
		return fAngle - ((float)floor(fAngle * (1.0f/MATH_CIRCLE)) - 1.0f) * MATH_CIRCLE;
	return fAngle;
}


static inline float WrapAngleInline(float fAngle)
{
	if(fAngle > MATH_CIRCLE)
		fAngle -= (float)floor(fAngle * (1.0f/MATH_CIRCLE)) * MATH_CIRCLE;
	else if(fAngle < 0.0f)
		fAngle -= ((float)floor(fAngle * (1.0f/MATH_CIRCLE)) - 1.0f) * MATH_CIRCLE;
	return fAngle;
}


// The smallest angle from fFrom to fTo, and its direction.
static inline float GetTurn(float fFrom, float fTo, float *pSign)
{
	float fTurn;

	if(fFrom < fTo)
	{
		fTurn = fTo - fFrom;
		if(fTurn < MATH_PI)
			*pSign = 1.0f;
		else
		{
			fTurn = (float)fabs(fTurn - MATH_CIRCLE);
			*pSign = -1.0f;
		}
	}
	else
	{
		fTurn = fFrom - fTo;
		if(fTurn > MATH_PI)
		{
			fTurn = (float)fabs(fTurn - MATH_CIRCLE);
			*pSign = 1.0f;
		}
		else
			*pSign = -1.0f;
	}
	return fTurn;
}


void PlayerView::PlaceTorso()
{
	if(g_InputLock.m_dwLocks[IT_COMMANDS])
	{
		PlaceLockedTorso();
		return;
	}
	if(m_bDead == true)
	{
		PlaceDeadTorso();
		return;
	}

	Rotation rRot;
	float fSign;
	float fTorso = WrapAngleInline(m_fTorsoYaw);
	float fYaw = WrapAngle(m_fYaw);
	float fTurn = GetTurn(fTorso, fYaw, &fSign);
	if(fTurn > TORSO_MAX_TURN)
		fTorso += (fTurn - TORSO_MAX_TURN) * fSign;
	m_fTorsoYaw = fTorso;

	if(m_bTurn == true)
	{
		fTorso = WrapAngle(fTorso);
		fYaw = WrapAngle(m_fYaw);
		fTurn = GetTurn(fTorso, fYaw, &fSign);

		float fStep = g_pClientDE->GetFrameTime() * TORSO_TURN_SPEED;
		if(fStep >= fTurn)
			m_fTorsoYaw = m_fYaw;
		else
			m_fTorsoYaw += fSign * fStep;
	}

	rRot.SetAxis(&m_vUp, m_fTorsoYaw);

	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);

	float fPart = 0.5f;
	if(m_fPitch <= 0.0f)
		fPart = ((float)sin(fabs(m_fPitch) / MATH_HALFPI * MATH_HALFPI) + 1.0f) * 0.5f;
	rRot.RotateAroundAxis(&vRight, fPart * m_fPitch + TORSO_PITCH);
	g_pClientDE->SetObjectPosAndRotation(m_hTorso, &m_vPos, &rRot);

	if((D_WORD)g_pClientDE->GetModelAnimation(m_hTorso) != m_nAnim || m_bNewAnim == true)
	{
		WeaponEffect *pWeapon = m_pWeapons[m_nWeapon];
		if(pWeapon)
		{
			if(m_Unknown169 == true)
				pWeapon->StartAttack();
			else
				pWeapon->StopAttack();
		}
		if(m_bNewAnim == true)
			m_bNewAnim = false;
		g_pClientDE->SetModelAnimation(m_hTorso, m_nAnim);
		g_pClientDE->SetModelLooping(m_hTorso, m_bLoop);
	}
}


void PlayerView::PlaceHead(HLOCALOBJ hHead, DVector *pPos, DRotation *pRot)
{
	if(g_InputLock.m_dwLocks[IT_COMMANDS])
	{
		PlaceLockedHead(hHead, pPos, pRot);
		return;
	}

	float fPart = (float)cos(fabs(m_fPitch) / MATH_HALFPI * MATH_HALFPI) * 0.75f + 1.0f;
	if(!m_bDead)
	{
		DVector vForward, vUp, vRight;
		((Rotation*)pRot)->GetVectors(&vForward, &vUp, &vRight);

		Rotation rRot;
		rRot.SetAxis(&m_vUp, m_fYaw);
		rRot.RotateAroundAxis(&vRight, fPart * m_fPitch);
		g_pClientDE->SetObjectPosAndRotation(hHead, pPos, &rRot);
	}
	else
		g_pClientDE->SetObjectPosAndRotation(hHead, pPos, pRot);
}


void PlayerView::PlaceLockedTorso()
{
	g_pClientDE->SetObjectPosAndRotation(m_hTorso, &m_vPos, &m_rWaist);

	if((D_WORD)g_pClientDE->GetModelAnimation(m_hTorso) != m_nAnim || m_bNewAnim == true)
	{
		m_bNewAnim = false;
		g_pClientDE->SetModelAnimation(m_hTorso, m_nAnim);
		g_pClientDE->SetModelLooping(m_hTorso, m_bLoop);
	}
}


void PlayerView::PlaceLockedHead(HLOCALOBJ hHead, DVector *pPos, DRotation *pRot)
{
	g_pClientDE->SetObjectPosAndRotation(hHead, pPos, pRot);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PlayerView::OnModelKey   [0x200c2600]
//
//	NOTE:		RETAIL BUG: the test of the number of the weapon is always
//				true, because it has an "or".
// ----------------------------------------------------------------------- //

void PlayerView::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(!pViews)
		return;

	for(PlayerViewItem *pItem = pViews->m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		PlayerView *pView = &pItem->m_View;
		if(hObject == pView->m_hTorso && m_pWeapons[m_nWeapon])
		{
			if(pView->m_nWeapon >= 0 || pView->m_nWeapon < NUM_VIEW_WEAPONS)
				pView->m_pWeapons[pView->m_nWeapon]->OnModelKey(hObject, pArgs);
		}
	}
}


void PlayerView::PlayAnim(D_WORD nAnim, bool bLoop, bool bRestart, bool bMask)
{
	m_nAnim = nAnim;
	m_bLoop = bLoop;
	m_bNewAnim = bRestart;
	m_Unknown169 = bMask;

	if(m_bDead == true)
	{
		m_Death.m_bSet = true;
		m_Death.m_nAnim = nAnim;
		m_Death.m_hAnim = g_pClientDE->GetModelAnimation(m_hObject);
	}
	else
		m_Death.m_bSet = false;
}


void PlayerView::UpdateColor(DVector *pColor)
{
	int i;
	for(i=0; i < NUM_VIEW_PARTS; i++)
	{
		if(m_hParts[i] && (g_pClientDE->GetObjectFlags(m_hParts[i]) & FLAG_MODELTINT))
			g_pClientDE->SetObjectColor(m_hParts[i], m_vColor.x, m_vColor.y, m_vColor.z, 1.0f);
	}
	for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
	{
		if(m_Attachments[i].m_hObject && (g_pClientDE->GetObjectFlags(m_Attachments[i].m_hObject) & FLAG_MODELTINT))
			g_pClientDE->SetObjectColor(m_Attachments[i].m_hObject, m_vColor.x, m_vColor.y, m_vColor.z, 1.0f);
	}
}


void PlayerView::StopEffects()
{
	if(m_pWeapons[m_nWeapon])
		m_pWeapons[m_nWeapon]->Stop();
}


// The direction from the center of the body to a part, and a speed.
static void GetGibSpeed(DVector *pPos, DVector *pCenter, DVector *pDir, float *pSpeed)		// 0x200c27b0
{
	VEC_SUB(*pDir, *pPos, *pCenter);
	*pDir *= 1.0f / pDir->Mag();
	*pSpeed = Random(100.0f, 550.0f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PlayerView::Gib   [0x200c2830]
//
//	NOTE:		RETAIL BUG: for a part without an object, it asks for the node
//				of the object of the part, which is NULL.
// ----------------------------------------------------------------------- //

void PlayerView::Gib()
{
	int nDone = 0;
	m_bGone = true;
	int nGibs = RandomInt(3, 10);

	DVector vScale, vCenter, vPos, vDir;
	float fSpeed;
	g_pClientDE->GetObjectScale(m_hObject, &vScale);
	float fScale = vScale.x;
	g_pClientDE->GetObjectPos(m_hObject, &vCenter);

	bool bUsed[NUM_VIEW_PARTS];
	memset(bUsed, 0, sizeof(bUsed));
	bUsed[PART_TORSO2] = true;

	int i;
	for(i=0; i < NUM_VIEW_PARTS; i++)
	{
		if(m_hParts[i])
		{
			g_pClientDE->GetObjectPos(m_hParts[i], &vPos);
			GetGibSpeed(&vPos, &vCenter, &vDir, &fSpeed);
			g_pClientDE->SetObjectFlags(m_hParts[i], g_pClientDE->GetObjectFlags(m_hParts[i]) | FLAG_GRAVITY);
			g_GibMgr.Add(m_hParts[i], &vDir, 0, fSpeed, 1.0f, 0.85f, 5.0f, 0);
			m_hParts[i] = 0;
			nDone++;
			bUsed[i] = true;
			if(nDone >= nGibs)
				break;
		}
	}

	for(; nDone < nGibs; nDone++)
	{
		int nPart = RandomInt(0, NUM_VIEW_PARTS-1);
		if(bUsed[nPart] == true)
		{
			do
			{
				nPart++;
				if(nPart >= NUM_VIEW_PARTS)
					nPart = 0;
			}
			while(bUsed[nPart]);
		}

		Rotation rRot;
		g_pClientDE->GetModelNodeTransform(m_hParts[nPart], g_PartNodes[nPart], &vPos, &rRot);
		GetGibSpeed(&vPos, &vCenter, &vDir, &fSpeed);

		char *pModel = s_PartGibs[nPart].m_pModel;
		char *pSkin = s_PartGibs[nPart].m_pSkin;
		if(!pModel)
		{
			pModel = s_HeadGibs[m_nCharacter].m_pModel;
			pSkin = s_HeadGibs[m_nCharacter].m_pSkin;
		}
		g_GibMgr.Add(pModel, pSkin, &vPos, &vDir, &rRot, 0, fSpeed, fScale, 0.85f, 5.0f, 0);
	}

	RemoveAll();
	Show(false);
}


// Makes one cylinder of lightning from pEnd to pStart.
static inline void MakeLightning(PolyStrip *pStrip, StripColor *pColor, StripRing *pStart, StripRing *pEnd)
{
	pStrip->m_Corners[0].m_Color = *pColor;
	pStrip->m_Corners[1].m_Color = *pColor;
	pStrip->m_Corners[2].m_Color = *pColor;
	pStrip->m_Corners[3].m_Color = *pColor;
	pStrip->AddCylinder(pStart, pEnd);

	HLOCALOBJ hStrip = pStrip->m_hStrip;
	g_pClientDE->SetObjectFlags(hStrip, g_pClientDE->GetObjectFlags(hStrip) | 0x10);
}


// Two cylinders of lightning around the head.
bool PlayerView::UpdateLightning(float fTime, bool bOn)
{
	DVector vTorso;
	g_pClientDE->GetObjectPos(m_hTorso, &vTorso);

	if(!bOn)
	{
		m_fPhase = 0.0f;
		m_Lightning[0].Clear();
		m_Lightning[1].Clear();
		return true;
	}

	HLOCALOBJ hHead = m_hParts[PART_HEAD];
	if(!hHead)
	{
		int i;
		for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
		{
			if(m_Attachments[i].m_nNode == PART_HEAD)
				break;
		}
		if(i == NUM_VIEW_ATTACHMENTS)
			return true;
		hHead = m_Attachments[i].m_hObject;
		if(!hHead)
			return true;
	}

	DVector vHead;
	g_pClientDE->GetObjectPos(hHead, &vHead);
	Rotation rRot;
	g_pClientDE->GetObjectRotation(hHead, &rRot);
	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	vUp = g_vUp;

	float fSize = SinDegrees(m_fPhase) * 30.0f;
	float fTurn = fTime * 128.0f;
	m_fPhase += fTurn;
	if(m_fPhase >= 90.0f)
		m_fPhase -= 90.0f;

	StripRing start;
	StripRing end;

	m_fAngle1 += fTurn;
	if(m_fAngle1 >= 360.0f)
		m_fAngle1 -= 360.0f;
	start.Set(vHead + vUp * 36.0f, vUp, fSize, fSize, m_fAngle1);
	end = start;
	end.m_vCenter = vHead - vUp * 40.0f;
	m_Lightning[0].DeleteAll();
	m_LightningColor.m_Color[3] = 1.0f - (float)fabs(fSize * (1.0f/30.0f));
	MakeLightning(&m_Lightning[0], &m_LightningColor, &start, &end);

	m_fAngle2 -= fTime * 64.0f;
	if(m_fAngle2 < 0.0f)
		m_fAngle2 += 360.0f;
	start.m_fAngle = m_fAngle2;
	start.m_fHeight *= 0.95f;
	start.m_fWidth *= 0.95f;
	end = start;
	end.m_vCenter = vHead - vUp * 40.0f;
	m_Lightning[1].DeleteAll();
	MakeLightning(&m_Lightning[1], &m_LightningColor, &start, &end);
	return true;
}
