// PickupItem.cpp -- see PickupItem.h
//
// cshell.dll 0x2007b660 to 0x2007e900.

#include <math.h>
#include <mbstring.h>
#include <string.h>
#include "PickupItem.h"
#include "ItemTypes.h"
#include "NetClient.h"
#include "Random.h"
#include "Sound.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#endif

#define NUM_SOURCES			4

static int				g_nSwirlPickups;							// 0x201bf830
static int				g_nFirePickups;								// 0x201bf834
static int				g_nTurnPickups;								// 0x201bf838
static int				g_nFountainPickups;							// 0x201bf83c
static int				g_nRingPickups;								// 0x201bf840

static PickupItem		*g_pSources[NUM_SOURCES];					// 0x201bf808

#define SWIRL_SOURCE		((SwirlPickup*)g_pSources[0])
#define FIRE_SOURCE			((FirePickup*)g_pSources[1])
#define FOUNTAIN_SOURCE		((FountainPickup*)g_pSources[2])
#define RING_SOURCE			((RingPickup*)g_pSources[3])

static PickupItemCreator	g_PickupItems;
static SfxRegister			g_RegisterPickupItems(SFX_PICKUPITEM, &g_PickupItems);


PickupItemCreator::PickupItemCreator()
{
	m_List.Create(MAX_PICKUPITEMS);
	memset(g_pSources, 0, sizeof(g_pSources));
	g_pSources[0] = new SwirlPickup(true);
	g_pSources[1] = new FirePickup(true);
	g_pSources[2] = new FountainPickup(true);
	g_pSources[3] = new RingPickup(true);
}


PickupItemCreator::~PickupItemCreator()
{
	m_List.DeleteAll();
	for(int i=0; i < NUM_SOURCES; i++)
	{
		if(g_pSources[i])
		{
			delete g_pSources[i];
			g_pSources[i] = 0;
		}
	}
}


void PickupItemCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	PickupItem *pItem;

	char nKind = g_pClientDE->ReadFromMessageByte(hMessage);
	DBYTE nNumber = g_pClientDE->ReadFromMessageByte(hMessage);
	DDWORD dwFlags = nNumber << 12;
	switch(nKind)
	{
		case PICKUPSFX_SWIRL:
			pItem = new SwirlPickup(false);
			break;
		case PICKUPSFX_FIRE:
			pItem = new FirePickup(false);
			break;
		case PICKUPSFX_FOUNTAIN:
			pItem = new FountainPickup(false);
			break;
		case PICKUPSFX_RING:
			pItem = new RingPickup(false);
			break;
		case PICKUPSFX_TURN:
			pItem = new TurnPickup;
			break;
		case PICKUPSFX_WEAPON:
			pItem = new WeaponPickup;
			break;
		case PICKUPSFX_ARMOR:
		{
			DBYTE nItem = g_pClientDE->ReadFromMessageByte(hMessage);
			pItem = new ArmorPickup(nItem);
			break;
		}
		default:
			return;
	}
	if(pItem && m_List.AddItem(pItem))
	{
		pItem->Attach(object, dwFlags);
		g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	}
}


void PickupItemCreator::Update(float fTime)
{
	int i;

	g_TickCounters.Start(g_nPickupItemTicks);
	for(i=0; i < NUM_SOURCES; i++)
	{
		if(g_pSources[i])
			g_pSources[i]->Update(fTime);
	}
	for(i=0; i < m_List.m_nItems; i++)
	{
		PickupItem *pItem = m_List.GetItem(i);
		if(pItem)
			pItem->Update(fTime);
	}
	g_TickCounters.Stop(g_nPickupItemTicks);
}


void PickupItemCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		PickupItem *pItem = m_List.GetItem(i);
		if(pItem && pItem->m_Object.m_hObject == object.m_hObject)
		{
			m_List.DeleteItem(i);
			return;
		}
	}
}


PickupItem::PickupItem()
{
	m_fAppearTime = 0.0f;
	m_bVisible = false;
	m_bAppearing = false;
	m_fMinTurn = MATH_PI;
	m_fAngle = 0.0f;
	m_bStill = false;
	m_nStillFrames = 0;
#ifdef KISSSRC_MODERN
	m_fStillTime = 0.0f;
#endif
	VEC_INIT(m_vPos);
	VEC_INIT(m_vLastPos);
}


PickupItem::~PickupItem()
{
}


void PickupItem::Attach(ObjectRef object, DDWORD dwFlags)
{
	m_Object.m_hObject = object.m_hObject;
	m_fRed = 1.0f;
	m_fGreen = 1.0f;
	m_fBlue = 1.0f;
	if(dwFlags & PICKUPCOLOR_RED)
	{
		m_fRed = 1.0f;
		m_fGreen = 0.0f;
		m_fBlue = 0.0f;
	}
	else if(dwFlags & PICKUPCOLOR_BLUE)
	{
		m_fRed = 0.0f;
		m_fGreen = 0.0f;
		m_fBlue = 1.0f;
	}
	else if(dwFlags & PICKUPCOLOR_CYAN)
	{
		m_fRed = 0.5f;
		m_fGreen = 0.96f;
		m_fBlue = 0.964f;
	}
	else if(dwFlags & PICKUPCOLOR_GREEN)
	{
		m_fRed = 0.0f;
		m_fGreen = 1.0f;
		m_fBlue = 0.0f;
	}
	g_pClientDE->GetObjectPos(object.m_hObject, &m_vPos);
	m_vShownPos = m_vPos;
	if(m_bAppearing)
	{
		DVector vScale(0.0f, 0.0f, 0.0f);
		g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);
	}
}


void PickupItem::Appear(float fTime)
{
	DVector vScale;
	DRotation rot;

	m_fAppearTime += fTime;
	if(m_fAppearTime > 3.0f)
	{
		g_pClientDE->GetObjectPos(m_Object.m_hObject, &m_vPos);
		m_fAngle = 0.0f;
		m_bAppearing = false;
		return;
	}

	float fPart = m_fAppearTime * (1.0f / 3.0f);
	VEC_SET(vScale, fPart, fPart, fPart);
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);
	float fTurn = (float)sin(fPart * MATH_PI) * (MATH_PI * 4.0f);
	if(fPart > 0.5f && fTurn < m_fMinTurn)
		fTurn = m_fMinTurn;
	g_pClientDE->GetObjectRotation(m_Object.m_hObject, &rot);
	g_pClientDE->EulerRotateY(&rot, fTurn * fTime);
	g_pClientDE->SetObjectRotation(m_Object.m_hObject, &rot);
}


void PickupItem::Float(float fTime)
{
	m_fAngle += fTime * 2.2689f;
	if(m_fAngle > MATH_CIRCLE)
		m_fAngle -= MATH_CIRCLE;
	DVector vPos;
	vPos.x = m_vPos.x;
	vPos.y = m_vPos.y + (float)sin(m_fAngle) * 5.0f;
	vPos.z = m_vPos.z;
	g_pClientDE->SetObjectPos(m_Object.m_hObject, &vPos);
}


void PickupItem::Update(float fTime)
{
	DVector vPos, vDiff;

	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	VEC_SUB(vDiff, vPos, m_vShownPos);
	if(VEC_MAGSQR(vDiff) > 1.0f)
		m_vPos = vPos;

	bool bWasVisible = m_bVisible;
	DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject);
	m_bVisible = dwFlags & 1;
	if(m_bVisible && !bWasVisible)
	{
		m_fAngle = 0.0f;
		m_fAppearTime = 0.0f;
		if(dwFlags & 2)
			m_bAppearing = false;
		else
		{
			m_bAppearing = true;
			SoundInfo sound;
			sound.PlayVolume("sounds/pickups/itemspawn.wav", &vPos, 0, 1, 100, 0);
		}
		m_bStill = false;
	}

	if(m_bAppearing == true)
		Appear(fTime);
	if(!m_bStill)
	{
		DVector vNow;
		g_pClientDE->GetObjectPos(m_Object.m_hObject, &vNow);
		if(VEC_DISTSQR(vNow, m_vLastPos) < 0.1f)
		{
#ifdef KISSSRC_MODERN
			// The time of four frames at 30 frames in a second, and four
			// frames. (At a high frame rate, an item at the start of its
			// fall moves less than this distance in four frames.)
			m_fStillTime += fTime;
			if(++m_nStillFrames > 3 && m_fStillTime > 0.13f)
#else
			if(++m_nStillFrames > 3)
#endif
			{
				m_vPos = vNow;
				m_bStill = true;
			}
		}
		else
		{
#ifdef KISSSRC_MODERN
			m_vLastPos = vNow;
			m_nStillFrames = 0;
			m_fStillTime = 0.0f;
#else
			m_vLastPos = vNow;
			m_nStillFrames = 0;
#endif
		}
	}
	if(m_bStill == true)
		Float(fTime);
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &m_vShownPos);
}


SwirlPickup::SwirlPickup(bool bSource)
{
	m_bSource = bSource;
	g_nSwirlPickups++;
}


SwirlPickup::~SwirlPickup()
{
	g_nSwirlPickups--;
	for(int i=0; i < NUM_SWIRLPARTS; i++)
		m_Parts[i].Remove();
}


void SwirlPickup::Update(float fTime)
{
	int i;

	PickupItem::Update(fTime);
	Turn(fTime);
	for(i=0; i < 2; i++)
	{
		SwirlPart *pPart = GetFreePart();
		if(pPart)
			pPart->Create(this, m_bSource, pPart - m_Parts);
	}
	for(i=0; i < NUM_SWIRLPARTS; i++)
	{
		if(m_Parts[i].m_bUsed)
		{
			if(!m_Parts[i].Update(fTime))
				m_Parts[i].Remove();
		}
	}
}


SwirlPart::~SwirlPart()
{
}


void SwirlPart::Create(PickupItem *pItem, bool bSource, int nIndex)
{
	DVector vScale;

	m_bSource = bSource;
	m_pItem = pItem;
	m_nIndex = nIndex;

	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = 0x218;
	if(!bSource)
		create.m_Flags = 0x219;
	_mbscpy((unsigned char*)create.m_Filename, (unsigned char*)"sprites/weapons/zerocannon/zerofreeze.spr");
	m_Object.m_hObject = MakeObject(&create);
	if(m_bSource)
	{
		m_fPitch = 90.0f;
		m_fYaw = (float)RandomInt(360);
		m_fSpeed = Random(25.0f, 200.0f);
	}
	VEC_SET(vScale, 0.2f, 0.2f, 0.2f);
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);
	m_bUsed = true;
}


void SwirlPart::Remove()
{
	DeleteObjectRef(m_Object);
	m_bUsed = false;
}


bool SwirlPart::Update(float fTime)
{
	DVector vPos, vSum, vNew;

	if(m_bSource)
		return Move(fTime);

	SwirlPart *pFrom = &SWIRL_SOURCE->m_Parts[m_nIndex];
	if(!pFrom)
		return false;
	if(!pFrom->m_Object.m_hObject)
		return false;
	if(!pFrom->m_bUsed)
		return false;
	g_pClientDE->GetObjectPos(m_pItem->m_Object.m_hObject, &vPos);
	VEC_ADD(vSum, vPos, pFrom->m_vOffset);
	vNew = vSum;
	g_pClientDE->SetObjectPos(m_Object.m_hObject, &vNew);
	g_pClientDE->SetObjectRotation(m_Object.m_hObject, &pFrom->m_Rot);
	g_pClientDE->SetObjectColor(m_Object.m_hObject, m_pItem->GetRed(), m_pItem->GetGreen(), m_pItem->GetBlue(), pFrom->GetAlpha());
	return true;
}


bool SwirlPart::Move(float fTime)
{
	DVector vDir;

	Rotation *pRot = &m_Rot;
	pRot->m_Vec.x = pRot->m_Vec.y = pRot->m_Vec.z = 0.0f;
	pRot->m_Spin = 1.0f;
	m_fYaw += fTime * 160.0f;
	g_pClientDE->EulerRotateY(&m_Rot, DEG_TO_RAD(m_fYaw));
	m_fPitch -= fTime * m_fSpeed;
	g_pClientDE->EulerRotateX(&m_Rot, DEG_TO_RAD(m_fPitch));
	m_Rot.GetForward(&vDir);
	m_vOffset = vDir * 20.0f;
	if(m_fPitch <= -90.0f)
		return false;
	m_fAlpha = (0.9f - (float)((90.0f - m_fPitch) * (1.0f / 180.0f)) * 0.9f) * 0.15f;
	return true;
}


TurnPickup::TurnPickup()
{
	g_nTurnPickups++;
}


TurnPickup::~TurnPickup()
{
	g_nTurnPickups--;
}


void TurnPickup::Update(float fTime)
{
	PickupItem::Update(fTime);
	Turn(fTime);
}


FirePickup::FirePickup(bool bSource)
{
	g_nFirePickups++;
	m_bSource = bSource;
	m_Timer.Start(0.001f);
}


FirePickup::~FirePickup()
{
	g_nFirePickups--;
	for(int i=0; i < NUM_FIREPARTS; i++)
		m_Parts[i].Remove();
}


void FirePickup::Attach(ObjectRef object, DDWORD dwFlags)
{
	PickupItem::Attach(object, dwFlags);
	if(g_pClientDE)
	{
		if(strstr((char*)g_pClientDE->GetModelUnknown_0xc(object.m_hObject), "AMMO_MED"))
		{
			m_fSize = 1.5f;
			return;
		}
		if(strstr((char*)g_pClientDE->GetModelUnknown_0xc(object.m_hObject), "AMMO_LARGE"))
		{
			m_fSize = 2.0f;
			return;
		}
	}
	m_fSize = 1.0f;
}


void FirePickup::Update(float fTime)
{
	int i;

	PickupItem::Update(fTime);
	Turn(fTime);
	if(m_Timer.IsDone(fTime))
	{
		for(i=0; i < 2; i++)
		{
			FirePart *pPart = GetFreePart();
			if(pPart)
				pPart->Create(this, m_bSource, pPart - m_Parts, m_fSize);
		}
		m_Timer.Start(0.1f);
	}
	for(i=0; i < NUM_FIREPARTS; i++)
	{
		if(m_Parts[i].m_bUsed)
		{
			if(!m_Parts[i].Update(fTime))
				m_Parts[i].Remove();
		}
	}
}


FirePart::~FirePart()
{
}


void FirePart::Create(PickupItem *pItem, bool bSource, int nIndex, float fSize)
{
	m_pItem = pItem;
	m_bSource = bSource;
	m_nIndex = nIndex;
	m_fSize = fSize;

	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = 0x10;
	if(!bSource)
		create.m_Flags = 0x11;
	if(RandomInt(4) == 0)
		create.m_Flags |= FLAG_ROTATEABLESPRITE;
	_mbscpy((unsigned char*)create.m_Filename, (unsigned char*)"sprites/particles/torchtest2.spr");
	m_Object.m_hObject = MakeObject(&create);
	if(bSource)
	{
		g_pClientDE->EulerRotateY(&m_Rot, (float)RandomInt(360));
		m_vOffset.x = 0.0f;
		m_vOffset.y = 0.0f;
		m_vOffset.z = 0.0f;
		m_vOffset.x += Random(-4.0f, 4.0f);
		m_vOffset.y += Random(-4.0f, 4.0f);
		m_vOffset.z += Random(-4.0f, 4.0f);
		m_Timer.Start(1.0f);
	}
	m_bUsed = true;
}


void FirePart::Remove()
{
	DeleteObjectRef(m_Object);
	m_bUsed = false;
}


bool FirePart::Update(float fTime)
{
	DVector vPos, vSum, vNew;

	if(m_bSource)
		return Move(fTime);

	FirePart *pFrom = &FIRE_SOURCE->m_Parts[m_nIndex];
	if(!pFrom)
		return false;
	if(!pFrom->m_Object.m_hObject)
		return false;
	if(!pFrom->m_bUsed)
		return false;
	g_pClientDE->GetObjectPos(m_pItem->m_Object.m_hObject, &vPos);
	VEC_ADD(vSum, vPos, pFrom->m_vOffset);
	vNew = vSum;
	vNew.y += m_fSize - 1.0f;
	g_pClientDE->SetObjectPos(m_Object.m_hObject, &vNew);
	g_pClientDE->SetObjectRotation(m_Object.m_hObject, &pFrom->m_Rot);
	float fScale = pFrom->m_fScale * m_fSize;
	VEC_SET(vSum, fScale, fScale, fScale);
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vSum);
	g_pClientDE->SetObjectColor(m_Object.m_hObject, m_pItem->GetRed(), m_pItem->GetGreen(), m_pItem->GetBlue(), pFrom->GetAlpha());
	return true;
}


bool FirePart::Move(float fTime)
{
	if(m_Timer.IsDone(fTime))
		return false;
	float fLeft = 1.0f - m_Timer.GetFraction();
	m_fScale = fLeft * 0.2f + 0.01f;
	if(g_pClientDE->GetObjectFlags(m_Object.m_hObject) & FLAG_ROTATEABLESPRITE)
		g_pClientDE->EulerRotateY(&m_Rot, fTime * 100.0f);
	m_fAlpha = fLeft * 0.9f;
	m_vOffset.y += fTime * 50.0f;
	return true;
}


FountainPickup::FountainPickup(bool bSource)
{
	g_nFountainPickups++;
	m_bSource = bSource;
	m_Timer.Start(0.001f);
}


FountainPickup::~FountainPickup()
{
	g_nFountainPickups--;
	for(int i=0; i < NUM_FOUNTAINPARTS; i++)
		m_Parts[i].Remove();
}


void FountainPickup::Update(float fTime)
{
	int i;

	PickupItem::Update(fTime);
	Turn(fTime);
	if(m_Timer.IsDone(fTime))
	{
		for(i=0; i < 2; i++)
		{
			FountainPart *pPart = GetFreePart();
			if(pPart)
				pPart->Create(this, m_bSource, pPart - m_Parts);
		}
		m_Timer.Start(0.1f);
	}
	for(i=0; i < NUM_FOUNTAINPARTS; i++)
	{
		if(m_Parts[i].m_bUsed)
		{
			if(!m_Parts[i].Update(fTime))
				m_Parts[i].Remove();
		}
	}
}


FountainPart::~FountainPart()
{
}


void FountainPart::Create(PickupItem *pItem, bool bSource, int nIndex)
{
	m_bSource = bSource;
	m_pItem = pItem;
	m_nIndex = nIndex;
	m_bUsed = true;

	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = 0x10;
	if(!bSource)
		create.m_Flags = 0x11;
	if(RandomInt(4) == 0)
		create.m_Flags |= FLAG_ROTATEABLESPRITE;
	_mbscpy((unsigned char*)create.m_Filename, (unsigned char*)"sprites/particles/torchtest2.spr");
	m_Object.m_hObject = MakeObject(&create);
	if(bSource)
	{
		m_vOffset.x = 0.0f;
		m_vOffset.y = 0.0f;
		m_vOffset.z = 0.0f;
		m_vOffset.x += Random(-4.0f, 4.0f);
		m_vOffset.y += Random(-4.0f, 4.0f);
		m_vOffset.z += Random(-4.0f, 4.0f);
		g_pClientDE->EulerRotateY(&m_Rot, (float)RandomInt(360));
		m_Timer.Start(1.0f);
		m_fRise = 50.0f - (float)RandomInt(5);
		m_fYaw = (float)RandomInt(360);
	}
}


void FountainPart::Remove()
{
	DeleteObjectRef(m_Object);
	m_bUsed = false;
}


bool FountainPart::Update(float fTime)
{
	DVector vPos, vSum, vNew;

	if(m_bSource)
		return Move(fTime);

	FountainPart *pFrom = &FOUNTAIN_SOURCE->m_Parts[m_nIndex];
	if(!pFrom)
		return false;
	if(!pFrom->m_bUsed)
		return false;
	g_pClientDE->GetObjectPos(m_pItem->m_Object.m_hObject, &vPos);
	VEC_ADD(vSum, vPos, pFrom->m_vOffset);
	vNew = vSum;
	g_pClientDE->SetObjectPos(m_Object.m_hObject, &vNew);
	g_pClientDE->SetObjectRotation(m_Object.m_hObject, &pFrom->m_Rot);
	float fScale = pFrom->GetScale();
	VEC_SET(vSum, fScale, fScale, fScale);
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vSum);
	g_pClientDE->SetObjectColor(m_Object.m_hObject, m_pItem->GetRed(), m_pItem->GetGreen(), m_pItem->GetBlue(), pFrom->GetAlpha());
	return true;
}


bool FountainPart::Move(float fTime)
{
	DVector vDir;

	if(m_Timer.IsDone(fTime))
		return false;
	float fLeft = 1.0f - m_Timer.GetFraction();
	m_fScale = fLeft * 0.15f + 0.05f;
	if(g_pClientDE->GetObjectFlags(m_Object.m_hObject) & FLAG_ROTATEABLESPRITE)
		g_pClientDE->EulerRotateY(&m_Rot, fTime * 100.0f);

	Rotation rot;
	g_pClientDE->EulerRotateY(&rot, DEG_TO_RAD(m_fYaw));
	rot.GetForward(&vDir);
	m_fYaw += fTime * 200.0f;
	if(m_fYaw >= 360.0f)
		m_fYaw -= 360.0f;
	fLeft *= fLeft;
	m_fAlpha = 0.9f - fLeft * 0.9f;
	m_vOffset.Init();
	m_vOffset.y += m_fRise;
	m_fRise -= fTime * 50.0f;
	fLeft *= 250.0f;
	DVector vMove;
	VEC_MULSCALAR(vMove, vDir, fTime);
	VEC_MULSCALAR(vMove, vMove, fLeft);
	VEC_ADD(m_vOffset, m_vOffset, vMove);
	return true;
}


RingPickup::RingPickup(bool bSource)
{
	m_bSource = bSource;
	g_nRingPickups++;
	m_Timer.Start(0.001f);
	m_fPitch = Random(-90.0f, 90.0f);
}


RingPickup::~RingPickup()
{
	g_nRingPickups--;
	for(int i=0; i < NUM_RINGPARTS; i++)
		m_Parts[i].Remove();
}


void RingPickup::Update(float fTime)
{
	int i;

	PickupItem::Update(fTime);
	Turn(fTime);
	if(m_Timer.IsDone(fTime))
	{
		for(i=0; i < NUM_RINGPARTS; i++)
		{
			if(!m_Parts[i].m_bUsed)
				m_Parts[i].Create(this, m_bSource, i, m_fPitch, i * 22.5f);
		}
		m_Timer.Start(0.1f);
	}
	for(i=0; i < NUM_RINGPARTS; i++)
	{
		if(m_Parts[i].m_bUsed)
		{
			if(!m_Parts[i].Update(fTime))
				m_Parts[i].Remove();
		}
	}
	m_fPitch = 90.0f;
}


RingPart::~RingPart()
{
}


void RingPart::Create(PickupItem *pItem, bool bSource, int nIndex, float fPitch, float fYaw)
{
	DVector vScale;

	m_bSource = bSource;
	m_pItem = pItem;
	m_fPitch = fPitch;
	m_nIndex = nIndex;
	m_fYaw = fYaw;
	m_bUsed = true;

	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = 0x18;
	if(!bSource)
		create.m_Flags = 0x19;
	_mbscpy((unsigned char*)create.m_Filename, (unsigned char*)"sprites/weapons/zerocannon/zerofreeze.spr");
	m_Object.m_hObject = MakeObject(&create);
	VEC_SET(vScale, 0.1f, 0.1f, 0.1f);
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);
	m_fSpeed = 200.0f;
	m_Unknown44 = 1.0f;
}


void RingPart::Remove()
{
	if(m_Object.m_hObject)
	{
		DeleteObjectRef(m_Object);
		m_Object.m_hObject = 0;
	}
	m_bUsed = false;
}


bool RingPart::Update(float fTime)
{
	DVector vPos, vSum, vNew;

	if(m_bSource)
		return Move(fTime);

	RingPart *pFrom = &RING_SOURCE->m_Parts[m_nIndex];
	if(!pFrom)
		return false;
	if(!pFrom->m_Object.m_hObject)
		return false;
	if(!pFrom->m_bUsed)
		return false;
	g_pClientDE->GetObjectPos(m_pItem->m_Object.m_hObject, &vPos);
	VEC_ADD(vSum, vPos, pFrom->m_vOffset);
	vNew = vSum;
	g_pClientDE->SetObjectPos(m_Object.m_hObject, &vNew);
	g_pClientDE->SetObjectRotation(m_Object.m_hObject, &pFrom->m_Rot);
	g_pClientDE->SetObjectColor(m_Object.m_hObject, m_pItem->GetRed(), m_pItem->GetGreen(), m_pItem->GetBlue(), pFrom->GetAlpha());
	return true;
}


bool RingPart::Move(float fTime)
{
	DVector vDir;

	Rotation *pRot = &m_Rot;
	pRot->m_Vec.x = pRot->m_Vec.y = pRot->m_Vec.z = 0.0f;
	pRot->m_Spin = 1.0f;
	m_fYaw += fTime * 450.0f;
	g_pClientDE->EulerRotateY(&m_Rot, DEG_TO_RAD(m_fYaw));
	m_fPitch -= fTime * m_fSpeed;
	g_pClientDE->EulerRotateX(&m_Rot, DEG_TO_RAD(m_fPitch));
	m_Rot.GetForward(&vDir);
	m_vOffset = vDir * 20.0f;
	if(m_fPitch <= -90.0f)
		return false;
	m_fAlpha = (0.9f - (float)((90.0f - m_fPitch) * (1.0f / 180.0f)) * 0.9f) * 0.75f;
	return true;
}


static inline DDWORD GetCharacterColor(DDWORD dwFlags)
{
	switch(g_NetClient.m_nCharacter)
	{
		case 0:		return PICKUPCOLOR_BLUE;
		case 1:		return PICKUPCOLOR_GREEN;
		case 2:		return PICKUPCOLOR_CYAN;
		case 3:		return PICKUPCOLOR_RED;
	}
	return dwFlags;
}

// The model goes with the object of the server.
static inline void UpdatePickupModel(HLOCALOBJ hObject, HLOCALOBJ hModel)
{
	DVector vPos, vScale;

	if(g_pClientDE->GetObjectUserFlags(hObject) & 1)
		g_pClientDE->SetObjectFlags(hModel, g_pClientDE->GetObjectFlags(hModel) | FLAG_VISIBLE);
	else
		g_pClientDE->SetObjectFlags(hModel, g_pClientDE->GetObjectFlags(hModel) & ~FLAG_VISIBLE);
	g_pClientDE->GetObjectPos(hObject, &vPos);
	g_pClientDE->SetObjectPos(hModel, &vPos);
	Rotation rot;
	g_pClientDE->GetObjectRotation(hObject, &rot);
	g_pClientDE->SetObjectRotation(hModel, &rot);
	g_pClientDE->GetObjectScale(hObject, &vScale);
	g_pClientDE->SetObjectScale(hModel, &vScale);
}


ArmorPickup::ArmorPickup(int nItem)
{
	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	ArmorModel *pModel = &g_ArmorModels[g_NetClient.m_nCharacter][nItem - ITEM_GAUNTLETS];
	create.m_ObjectType = OT_MODEL;
	strcpy(create.m_Filename, pModel->m_pModel);
	strcpy(create.m_SkinName, pModel->m_pSkin);
	m_Model.m_hObject = MakeObject(&create);
	m_pSwirl = new SwirlPickup(false);
}


ArmorPickup::~ArmorPickup()
{
	if(m_pSwirl)
	{
		delete m_pSwirl;
		m_pSwirl = 0;
	}
	DeleteObjectRef(m_Model);
}


void ArmorPickup::Attach(ObjectRef object, DDWORD dwFlags)
{
	dwFlags = GetCharacterColor(dwFlags);
	PickupItem::Attach(object, dwFlags);
	if(m_pSwirl)
		m_pSwirl->Attach(object, dwFlags);
}


void ArmorPickup::Update(float fTime)
{
	UpdatePickupModel(m_Object.m_hObject, m_Model.m_hObject);
	if(m_pSwirl)
		m_pSwirl->Update(fTime);
}


// If the character is not correct, there is no model and m_pSwirl is not set.
WeaponPickup::WeaponPickup()
{
	int nItem;

	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	create.m_ObjectType = OT_MODEL;
	switch(g_NetClient.m_nCharacter)
	{
		case 0:
			nItem = ITEM_STARGAZE;
			break;
		case 1:
			nItem = ITEM_SPIRITLANCE;
			break;
		case 2:
			nItem = ITEM_GALAXION;
			break;
		case 3:
			nItem = ITEM_DRACO;
			break;
		default:
			return;
	}
	ItemType *pType = &g_ItemTypes[nItem];
	strcpy(create.m_Filename, pType->m_pModel);
	strcpy(create.m_SkinName, pType->m_pSkin);
	m_Model.m_hObject = MakeObject(&create);
	m_pSwirl = new SwirlPickup(false);
}


WeaponPickup::~WeaponPickup()
{
	if(m_pSwirl)
	{
		delete m_pSwirl;
		m_pSwirl = 0;
	}
	DeleteObjectRef(m_Model);
}


void WeaponPickup::Attach(ObjectRef object, DDWORD dwFlags)
{
	dwFlags = GetCharacterColor(dwFlags);
	PickupItem::Attach(object, dwFlags);
	if(m_pSwirl)
		m_pSwirl->Attach(object, dwFlags);
}


void WeaponPickup::Update(float fTime)
{
	UpdatePickupModel(m_Object.m_hObject, m_Model.m_hObject);
	if(m_pSwirl)
		m_pSwirl->Update(fTime);
}
