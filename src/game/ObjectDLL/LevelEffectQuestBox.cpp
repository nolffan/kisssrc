// LevelEffectQuestBox.cpp -- CLevelEffectQuestBox, a box that gives an item to the player.
//
// object.lto 0x10040d80 to 0x10041560.

#include "LevelEffectQuestBox.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PickupItem.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"


BEGIN_CLASS(CLevelEffectQuestBox)
	ADD_STRINGPROP_FLAG(item_name, "", 0)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 20.0f, 12.0f, 20.0f, PF_HIDDEN | PF_DIMS)
	ADD_COLORPROP_FLAG(Color, 0.0f, 255.0f, 0.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CLevelEffectQuestBox, CBaseClass, NULL, NULL, 0)


#define MAX_BOX_FRAME_TIME		0.2f


CLevelEffectQuestBox::CLevelEffectQuestBox() : CBaseClass(OT_MODEL)
{
	m_bActive = true;
	m_bOpened = false;
	m_bItemFound = false;
}


CLevelEffectQuestBox::~CLevelEffectQuestBox()
{
}


void CLevelEffectQuestBox::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_BOXPHYSICS | FLAG_NOLIGHT;

		PropReader prop;
		prop.GetString32(m_ItemName, "item_name");
		pCreate->SetFilename("models\\pickups\\qbox.abc");
		pCreate->SetSkinName("skins\\pickups\\questbox.dtx");
	}
}


void CLevelEffectQuestBox::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		DVector vMin, vMax;
		HMODELANIM hCurAnim = GetCurAnim(m_hObject);
		GetDimsOfAnim(m_hObject, &vMin, &vMax, hCurAnim);
		g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 1);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 1);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x2000);
		SetNextUpdate(0.001f);
		HMODELANIM hAnim = GetAnim(m_hObject, "static");
		m_Anim.SetLooping(hAnim, this);
	}
}


void CLevelEffectQuestBox::Update()
{
	if(!m_bActive)
		return;

	m_Anim.Update(this);

	if(!m_bItemFound)
	{
		m_bItemFound = true;
		pickupItem_t *pItem = FindPickupItem(m_ItemName);
		if(!pItem)
		{
			PrintAll("Quest Box could not find item with name \"%s\"", m_ItemName.m_Text);
			m_bActive = false;
			return;
		}
		m_Item.Set(pItem->m_hObject);
		pItem->SetRespawnSequence(false);
	}

	SetNextUpdate(2.0f);

	if(m_bOpened == true)
	{
		float fTime = g_pServerDE->GetFrameTime();
		if(fTime > MAX_BOX_FRAME_TIME)
			fTime = MAX_BOX_FRAME_TIME;
		m_fOpenTime += fTime;
		if(m_fOpenTime < 3.0f)
			SetNextUpdate(0.1f);
		else
			m_bOpened = false;
	}
}


void CLevelEffectQuestBox::Unknown18(DDWORD p1)
{
	if(!m_bActive)
		return;

	CBaseClass *pObject = (CBaseClass*)p1;
	if(!pObject || m_bOpened == true)
		return;

	pickupItem_t *pItem = pickupItem_t::FromHandle(m_Item.m_hObject);
	if(!pItem)
		return;

	CPlayerObj *pPlayer = CPlayerObj::FromObject(pObject);
	if(pPlayer && pPlayer->CanTakeItem(pItem))
	{
		Open(pItem);
		m_bOpened = true;
		m_fOpenTime = 0.0f;
		SetNextUpdate(0.001f);
	}
}


// Puts the item in the level again at a position, with a velocity.
static bool ThrowItem(pickupItem_t *pItem, DVector *pPos, DVector *pVel)		// 0x10041380
{
	if(!pItem)
		return false;

	pItem->SetRespawnPos(pPos);
	pItem->SetRespawnSequence(false);
	pItem->Respawn();
	g_pServerDE->Physics()->SetVelocity(pItem->m_hObject, pVel);
	SetFlags(pItem->m_hObject, GetFlags(pItem->m_hObject) | FLAG_GRAVITY);
	return true;
}


void CLevelEffectQuestBox::Open(pickupItem_t *pItem)
{
	if(!pItem)
		return;

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	vPos.y += 14.0f;

	Rotation rot;
	g_pServerDE->GetObjectRotation(m_hObject, &rot);
	DVector vForward, vUp, vRight;
	rot.GetVectors(&vForward, &vUp, &vRight);

	// 63 degrees up from the front of the box.
	DVector vVel;
	float fCos = (float)cos((float)(MATH_PI * 0.35f));
	float fSin = (float)sin((float)(MATH_PI * 0.35f));
	vVel.x = vForward.x * fCos + vUp.x * fSin;
	vVel.y = vForward.y * fCos + vUp.y * fSin;
	vVel.z = vForward.z * fCos + vUp.z * fSin;
	VEC_MULSCALAR(vVel, vVel, 400.0f);
	ThrowItem(pItem, &vPos, &vVel);

	HMODELANIM hAnim = GetAnim(m_hObject, "Open");
	m_Anim.PlayOnce(hAnim, this);

	SoundInfo sound;
	sound.Play3D("sounds\\pickups\\questbox.wav", &vPos, 2, SOUNDRADIUS_SMALL, 0);
}


void CLevelEffectQuestBox::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_ItemName);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_Item);
	g_pServerDE->WriteToMessageByte(hWrite, m_bActive);
	g_pServerDE->WriteToMessageByte(hWrite, m_bItemFound);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpened);
	SaveFloat(hWrite, m_fOpenTime);
	m_Anim.Save(hWrite, dwParam);
}


void CLevelEffectQuestBox::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_ItemName.Set(g_pServerDE->ReadFromMessageString(hRead));
	HOBJECT hItem = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hItem);
	m_Item.Set(hItem);
	m_bActive = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bItemFound = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOpened = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fOpenTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Anim.Load(hRead, dwParam);
}
