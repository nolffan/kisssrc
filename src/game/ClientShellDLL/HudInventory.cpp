// HudInventory.cpp -- the items that the player has, in a row at the top of the screen.
//
// cshell.dll 0x200a0f40 to 0x200a2e40. The names are ours.

#include <stdio.h>
#include <string.h>
#include "HudInventory.h"
#include "ClientShell.h"
#include "HudInfo.h"
#include "ItemTypes.h"
#include "PlayerDecls.h"
#include "Settings.h"
#include "StringTable.h"
#include "WeaponMgr.h"

typedef char CheckHudInventory[sizeof(HudInventory) == 0xbdc ? 1 : -1];

#define COMMAND_HUD_INVENTORY	0x48
#define MSG_USE_ITEM			0x5e

#define PLAYERSTATE_ALIVE		1

#define ITEMFLAG_INVENTORY_HIDE	(1<<0)		// the row does not show the item
#define ITEMFLAG_NOCOUNT		(1<<8)		// the row does not show the number

#define PLACE_CENTER			5
#define PLACE_ANGLE				16.875f		// between two places
#define HIDE_TIME				5.0f
#define MOVE_TIME				0.25f
#define ARROW_TIME				0.1f
#define SPIN_SPEED				80.0f
#define ROW_DISTANCE			250.0f
#define ROW_RADIUS				80.0f

#define BACKGROUND_SPRITE		"sprites/misc/hudinvbackground.spr"

enum
{
	SURFACE_LEFT		= 4,
	SURFACE_LEFT_ON,
	SURFACE_RIGHT,
	SURFACE_RIGHT_ON
};

static HudSurface s_InventorySurfaces[] =		// 0x20113638
{
	{"hud/inventory/inv_hotkey.pcx", 0},
	{"hud/inventory/inv_titlebar.pcx", 0},
	{"hud/inventory/inv_backdropa.pcx", 0},
	{"hud/inventory/inv_detail.pcx", 0},
	{"hud/inventory/hud_invleft_a.pcx", 0},
	{"hud/inventory/hud_invleft_b.pcx", 0},
	{"hud/inventory/hud_invright_a.pcx", 0},
	{"hud/inventory/hud_invright_b.pcx", 0},
	{0, 0}
};


HudInventory::HudInventory(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_InventorySurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(320, 1, HUDPOS_SCALEX);

	for(int i=0; i < NUM_INVENTORY_MODELS; i++)
	{
		m_Models[i].m_hModel.m_hObject = 0;
		m_Models[i].m_nItem = 0;
	}
	m_nItem = 0;
	m_nFrame = 999999;
	m_nMove = 0;
	m_fMove = 0.0f;
	m_nNumKeys = 0;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_REALLYCLOSE;
	m_hContainer = MakeObject(&create);
	if(m_hContainer)
	{
		DDWORD dwFlags = g_pClientDE->GetObjectFlags2(m_hContainer);
		g_pClientDE->SetObjectFlags2(m_hContainer, dwFlags | 8);
	}

	m_bAutoHide = g_pSettings->m_Group2220[0].IsSet();
	m_bOn = !m_bAutoHide;
	m_bInfo = false;
	m_nCommand = COMMAND_HUD_INVENTORY;
}


HudInventory::~HudInventory()
{
	FreeModels();
}


void HudInventory::GetSize(int *pWidth, int *pHeight)
{
	*pWidth = 288;
	*pHeight = 90;
}


void HudInventory::Command(char *pCommand, void *pData)
{
	if(stricmp(pCommand, "prev") == 0)
	{
		if(g_pClientShell->m_nPlayerState != PLAYERSTATE_ALIVE)
			return;
		if(m_bInfo)
		{
			HudItem *pInfo = m_pMgr->m_pItems[HUD_INFO];
			if(pInfo)
				pInfo->Command("prev_msg", 0);
			return;
		}

		m_HideTimer.Start(HIDE_TIME);
		if(!IsVisible())
			Command("toggle", 0);
		if(m_nMove)
		{
			if(m_nNumKeys < MAX_INVENTORY_KEYS)
			{
				m_nKeys[m_nNumKeys] = 1;
				m_nNumKeys++;
			}
			return;
		}

		m_fPrevTime = ARROW_TIME;
		InventoryNode *pNode = m_pShell->m_pInventory->Find(m_nItem);
		if(!pNode)
			return;
		pNode = GetPrev(pNode->m_nID, m_bWrap);
		if(!pNode)
			return;
		m_nNextItem = pNode->m_nID;
		m_MoveTimer.Start(MOVE_TIME);
		m_nMove = -1;
	}
	else if(stricmp(pCommand, "next") == 0)
	{
		if(g_pClientShell->m_nPlayerState != PLAYERSTATE_ALIVE)
			return;
		if(m_bInfo)
		{
			HudItem *pInfo = m_pMgr->m_pItems[HUD_INFO];
			if(pInfo)
				pInfo->Command("next_msg", 0);
			return;
		}

		m_HideTimer.Start(HIDE_TIME);
		if(!IsVisible())
			Command("toggle", 0);
		if(m_nMove)
		{
			if(m_nNumKeys < MAX_INVENTORY_KEYS)
			{
				m_nKeys[m_nNumKeys] = -1;
				m_nNumKeys++;
			}
			return;
		}

		m_fNextTime = ARROW_TIME;
		InventoryNode *pNode = m_pShell->m_pInventory->Find(m_nItem);
		if(!pNode)
			return;
		pNode = GetNext(pNode->m_nID, m_bWrap);
		if(!pNode)
			return;
		m_nNextItem = pNode->m_nID;
		m_MoveTimer.Start(MOVE_TIME);
		m_nMove = 1;
	}
	else if(stricmp(pCommand, "invitem_removed") == 0)
	{
		int nItem = (int)pData;
		HudItemModel *pModel = FindModel(nItem);
		if(!pModel)
			return;
		if(m_nItem == nItem)
		{
			InventoryNode *pNode = GetNext(nItem, true);
			m_nItem = pNode ? pNode->m_nID : 0;
		}
		FreeModel(pModel);
	}
	else if(stricmp(pCommand, "use") == 0)
	{
		if(m_Timer.IsActive())
			return;
		if(m_nMove)
			return;
		if(!IsVisible())
		{
			m_HideTimer.Start(HIDE_TIME);
			Command("toggle", (void*)1);
			return;
		}

		Rotation rCamera;
		DVector vCamera;
		m_pShell->GetCameraRotation(&rCamera);
		m_pShell->GetCameraPos(&vCamera);
		if(m_nItem == ITEM_PAMPHLET)
			g_PamphletViewer.Open();
		else if(m_nItem == ITEM_CRYSTALBALL)
			m_pMgr->m_pItems[HUD_INFO]->Command("toggle", 0);
		else if(m_nItem == ITEM_HAWKEYES)
			g_pClientShell->m_pWeaponMgr->m_Zoom.Toggle(70.0f, 0.25f);
		else
		{
			HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MSG_USE_ITEM);
			g_pClientDE->WriteToMessageByte(hWrite, m_nItem);
			g_pClientDE->WriteToMessageVector(hWrite, &vCamera);
			g_pClientDE->WriteToMessageRotation(hWrite, &rCamera);
			g_pClientDE->EndMessage(hWrite);
		}
	}
	else if(stricmp(pCommand, "autohide") == 0)
	{
		m_bAutoHide ^= 1;
		m_HideTimer.SetActive(false);
		Command("toggle", 0);
	}
	else if(stricmp(pCommand, "slide_done") == 0)
	{
		if(!IsVisible())
			FreeModels();
	}
	else
		HudItem::Command(pCommand, pData);
}


void HudInventory::Update(float fTime)
{
	int x = 0, y = 0;
	GetPos(&x, &y);
	m_Timer.Update(fTime);

	if(!m_pShell->m_pInventory->Find(m_nItem))
		m_nItem = 0;
	if(!m_nItem)
	{
		InventoryNode *pNode = GetFirst();
		if(pNode)
			m_nItem = pNode->m_nID;
	}

	HudInfo *pInfo = (HudInfo*)m_pMgr->m_pItems[HUD_INFO];
	if(pInfo)
		m_bInfo = (pInfo->m_bOn && !pInfo->m_ShowTimer.IsActive()) ? 1 : 0;
	else
		m_bInfo = false;

	if(!IsVisible())
		return;

	if(!m_nMove && m_nItem)
	{
		InventoryNode *pNode = m_pShell->m_pInventory->Find(m_nItem);
		DrawText(1, x, y, GetTableString((int)pNode->m_pName), HUDDRAW_CENTER);
	}
	Unknown1990();

	if(!m_bInfo)
	{
		int nPicture;
		if(m_fPrevTime >= 0.0f)
		{
			m_fPrevTime -= fTime;
			nPicture = SURFACE_LEFT_ON;
		}
		else
			nPicture = SURFACE_LEFT;
		HudSurface *pSurface = &m_pSurfaces[nPicture];
		DrawSurface(x - 144, y + 9, 0, nPicture);

		if(m_fNextTime >= 0.0f)
		{
			m_fNextTime -= fTime;
			nPicture = SURFACE_RIGHT_ON;
		}
		else
			nPicture = SURFACE_RIGHT;
		DrawSurface(x - pSurface->m_nWidth + 144, y + 9, 0, nPicture);
	}

	int nEnd = (m_nMove == 1) ? NUM_INVENTORY_PLACES : NUM_INVENTORY_PLACES-1;
	for(int i=(m_nMove == -1) ? 0 : 1; i < nEnd; i++)
	{
		HudItemPlace *pPlace = &m_Places[i];
		if(pPlace->m_pNode && pPlace->m_fScale >= 1.0f)
		{
			if(!(g_ItemTypes[pPlace->m_pNode->m_nID].m_Flags & ITEMFLAG_NOCOUNT))
				DrawNumber(1, (int)pPlace->m_fX, (int)pPlace->m_fY + 20, pPlace->m_pNode->m_nCount, HUDDRAW_CENTER);
		}
	}
}


void HudInventory::Unknown1990()
{
}


void HudInventory::Draw(float fTime)
{
	m_bWrap = false;
	UpdateMove(fTime);
	UpdatePlaces();
	DrawItems(fTime);
}


// Puts the items at the places: the center first, then one on each side.
void HudInventory::UpdatePlaces()
{
	if(g_nFrame == m_nFrame)
		return;

	Inventory *pInventory = m_pShell->m_pInventory;
	for(int i=0; i < NUM_INVENTORY_PLACES; i++)
	{
		m_Places[i].m_pNode = 0;
		m_Places[i].m_fScale = 1.0f;
	}

	InventoryNode *pNode = pInventory->Find(m_nItem);
	if(!pNode)
	{
		pNode = GetFirst();
		if(!pNode)
			return;
	}

	HudItemPlace *pCenter = &m_Places[PLACE_CENTER];
	pCenter->m_pNode = pNode;
	HudItemPlace *pLeft = pCenter;
	HudItemPlace *pRight = pCenter;
	InventoryNode *pPrev = pNode;
	InventoryNode *pNext = pNode;
	for(i=0; i < PLACE_CENTER; i++)
	{
		if(pNext)
			pNext = GetNext(pNext->m_nID, m_bWrap);
		else if(m_bWrap)
			break;
		if(pNext)
		{
			for(int j=0; j < NUM_INVENTORY_PLACES; j++)
			{
				if(m_Places[j].m_pNode == pNext)
					break;
			}
			if(j == NUM_INVENTORY_PLACES)
			{
				pRight++;
				pRight->m_pNode = pNext;
			}
		}

		if(pPrev)
			pPrev = GetPrev(pPrev->m_nID, m_bWrap);
		else if(m_bWrap)
			break;
		if(pPrev)
		{
			for(int j=0; j < NUM_INVENTORY_PLACES; j++)
			{
				if(m_Places[j].m_pNode == pPrev)
					break;
			}
			if(j == NUM_INVENTORY_PLACES)
			{
				pLeft--;
				pLeft->m_pNode = pPrev;
			}
		}
	}

	// During a move, the item at one end gets small and the item at the other
	// end gets large.
	if(m_MoveTimer.IsActive())
	{
		float fDone = m_MoveTimer.GetFraction();
		float fLeft = m_MoveTimer.GetFractionLeft();
		if(m_nMove == 1)
		{
			if(m_Places[1].m_pNode)
				m_Places[1].m_fScale = fLeft;
			if(m_Places[9].m_pNode)
				m_Places[10].m_fScale = fDone;
		}
		else
		{
			if(m_Places[9].m_pNode)
				m_Places[9].m_fScale = fLeft;
			if(m_Places[0].m_pNode)
				m_Places[0].m_fScale = fDone;
		}
	}
	m_nFrame = g_nFrame;
}


void HudInventory::UpdateMove(float fTime)
{
	if(!m_nMove)
		return;

	float fDone = m_MoveTimer.GetFraction(fTime);
	if(fDone < 1.0f)
	{
		m_fMove = m_nMove * fDone * PLACE_ANGLE;
		return;
	}

	// The model at the end of the row is not necessary now.
	HudItemModel *pModel;
	int i;
	switch(m_nMove)
	{
		case 1:
			for(i=0; i < PLACE_CENTER; i++)
			{
				if(m_Places[i].m_pNode && m_Places[i].m_pNode->m_nID)
				{
					pModel = FindModel(m_Places[i].m_pNode->m_nID);
					if(pModel)
						FreeModel(pModel);
					break;
				}
			}
			break;

		case -1:
			for(i=NUM_INVENTORY_PLACES-2; i > PLACE_CENTER; i--)
			{
				if(m_Places[i].m_pNode && m_Places[i].m_pNode->m_nID)
				{
					pModel = FindModel(m_Places[i].m_pNode->m_nID);
					if(pModel)
						FreeModel(pModel);
					break;
				}
			}
			break;
	}

	m_nItem = m_nNextItem;
	m_fMove = 0.0f;
	m_nMove = 0;

	// The keys that the player pushed during the move.
	while(m_nNumKeys)
	{
		if(m_nMove)
			break;
		if(m_nKeys[0] == 1)
			Command("prev", 0);
		else
			Command("next", 0);
		memcpy(&m_nKeys[0], &m_nKeys[1], sizeof(m_nKeys) - sizeof(int));
		m_nNumKeys--;
	}
}


void HudInventory::DrawItems(float fTime)
{
	int nWidth, nHeight;
	GetSize(&nWidth, &nHeight);
	int x = 0, y = 0;
	GetPos(&x, &y);

	DRect rect;
	rect.left = x - 125;
	rect.top = (int)m_fSlideY + y;
	rect.right = rect.left + 250;
	rect.bottom = rect.top + 73;
	ClipRect(&rect);

	HudView *pView = &m_pMgr->m_View;
	pView->Start(rect, DEG_TO_RAD(45.0f), true);
	pView->UpdateScale();
	pView->UpdateMatrix();

	DVector vCamera;
	g_pClientDE->GetObjectPos(pView->m_hCamera.m_hObject, &vCamera);
	Rotation rCamera;
	g_pClientDE->GetObjectRotation(pView->m_hCamera.m_hObject, &rCamera);
	DVector vForward, vUp, vRight;
	rCamera.GetVectors(&vForward, &vUp, &vRight);

	int nStart = 1;
	int nEnd = NUM_INVENTORY_PLACES-1;
	float fAngle = PLACE_ANGLE * -4.0f - m_fMove;
	if(m_nMove == 1)
		nEnd = NUM_INVENTORY_PLACES;
	else if(m_nMove == -1)
	{
		fAngle -= PLACE_ANGLE;
		nStart = 0;
	}
	DVector vPos;
	DVector vCenter = vCamera + vForward * ROW_DISTANCE;
	fAngle = -fAngle;

	for(int i=nStart; i < nEnd; i++, fAngle -= PLACE_ANGLE)
	{
		HudItemPlace *pPlace = &m_Places[i];
		ObjectRef object;
		HudItemModel *pModel;
		if(pPlace->m_pNode)
		{
			pModel = FindModel(pPlace->m_pNode->m_nID);
			if(!pModel)
			{
				pModel = CreateModel(pPlace->m_pNode->m_nID);
				if(!pModel)
					continue;
			}
			object.m_hObject = pModel->m_hModel.m_hObject;
		}
		else
		{
			pModel = CreateEmpty();
			if(!pModel)
				continue;
			object.m_hObject = 0;
		}

		Rotation rItem = rCamera;
		g_pClientDE->EulerRotateX(&rItem, DEG_TO_RAD(-10.0f));
		g_pClientDE->EulerRotateY(&rItem, DEG_TO_RAD(fAngle));
		DVector vItemForward, vItemUp, vItemRight;
		rItem.GetVectors(&vItemForward, &vItemUp, &vItemRight);
		vPos = vCenter + vUp * 12.0f - vItemForward * ROW_RADIUS;

		if(object.m_hObject)
		{
			g_pClientDE->SetObjectPos(object.m_hObject, &vPos);
			DVector vScale;
			vScale.x = vScale.y = vScale.z = pPlace->m_fScale;
			g_pClientDE->SetObjectScale(object.m_hObject, &vScale);
			float fBright = 1.0f;
			if(m_bInfo)
				fBright = 0.001f;
			g_pClientDE->SetObjectColor(object.m_hObject, fBright, fBright, fBright, 1.0f);
			pView->AddObject(object, true);

			DVector vView = vCamera;
			pView->Project(vPos, &pPlace->m_fX, &pPlace->m_fY, &vView);

			rItem = rCamera;
			g_pClientDE->EulerRotateY(&rItem, DEG_TO_RAD(fAngle + pModel->m_fAngle + 180.0f));
			g_pClientDE->SetObjectRotation(object.m_hObject, &rItem);

			if(pModel->m_nItem == m_nItem && !m_nMove)
			{
				pModel->m_fAngle += fTime * SPIN_SPEED;
				if(pModel->m_fAngle >= 360.0f)
					pModel->m_fAngle -= 360.0f;
			}
			else if(pModel->m_fAngle != 0.0f)
				pModel->m_fAngle = 0.0f;
		}

		StripQuad *pLine = pModel->m_Poly.m_pLine;
		if(!pLine)
			continue;

		pLine->m_Corners[0].m_vPos = vPos + vItemForward * 20.0f - vItemUp * 20.0f - vItemRight * 10.0f;
		pLine->m_Corners[1].m_vPos = vPos + vItemForward * 20.0f - vItemUp * 20.0f + vItemRight * 10.0f;
		pLine->m_Corners[2].m_vPos = vPos + vItemForward * 20.0f + vItemUp * 20.0f - vItemRight * 10.0f;
		pLine->m_Corners[3].m_vPos = vPos + vItemForward * 20.0f + vItemUp * 20.0f + vItemRight * 10.0f;
		float fAlpha = 0.5f;
		if(m_bInfo)
			fAlpha = 0.1f;
		pLine->m_Corners[0].m_Color.m_Color[3] = fAlpha;
		pLine->m_Corners[1].m_Color.m_Color[3] = fAlpha;
		pLine->m_Corners[2].m_Color.m_Color[3] = fAlpha;
		pLine->m_Corners[3].m_Color.m_Color[3] = fAlpha;
	}

	if(pView->m_pLight)
	{
		pView->m_pLight->SetColor(1.0f, 1.0f, 1.0f);
		pView->m_pLight->SetRadius(1000.0f);
	}
	pView->AddObject(m_hContainer, true);
	pView->UpdateLight(fTime);
	pView->Draw();
	pView->HideObjects();
	FreeEmpty();
}


// The first item that the row shows.
InventoryNode *HudInventory::GetFirst()
{
	InventoryNode *pNode = m_pShell->m_pInventory->m_pHead;
	if(pNode && (g_ItemTypes[pNode->m_nID].m_Flags & ITEMFLAG_INVENTORY_HIDE))
		return GetNext(pNode->m_nID, m_bWrap);
	return pNode;
}


InventoryNode *HudInventory::GetLast()
{
	InventoryNode *pNode = m_pShell->m_pInventory->m_pTail;
	if(pNode && (g_ItemTypes[pNode->m_nID].m_Flags & ITEMFLAG_INVENTORY_HIDE))
		return GetPrev(pNode->m_nID, m_bWrap);
	return pNode;
}


InventoryNode *HudInventory::GetNext(int nItem, bool bWrap)
{
	Inventory *pInventory = m_pShell->m_pInventory;
	InventoryNode *pStart = pInventory->Find(nItem);
	InventoryNode *pNode = pStart;
	if(!pStart)
		return 0;

	do
	{
		pNode = pNode->m_pNext;
		if(!pNode)
		{
			if(!bWrap)
				return 0;
			pNode = pInventory->m_pHead;
		}
	} while((g_ItemTypes[pNode->m_nID].m_Flags & ITEMFLAG_INVENTORY_HIDE) && pNode != pStart);
	if(pNode != pStart)
		return pNode;
	return 0;
}


InventoryNode *HudInventory::GetPrev(int nItem, bool bWrap)
{
	Inventory *pInventory = m_pShell->m_pInventory;
	InventoryNode *pStart = pInventory->Find(nItem);
	InventoryNode *pNode = pStart;
	if(!pStart)
		return 0;

	do
	{
		pNode = pNode->m_pPrev;
		if(!pNode)
		{
			if(!bWrap)
				return 0;
			pNode = pInventory->m_pTail;
		}
	} while((g_ItemTypes[pNode->m_nID].m_Flags & ITEMFLAG_INVENTORY_HIDE) && pNode != pStart);
	if(pNode != pStart)
		return pNode;
	return 0;
}


HudItemModel *HudInventory::FindModel(int nItem)
{
	for(int i=0; i < NUM_INVENTORY_MODELS; i++)
	{
		if(m_Models[i].m_nItem == nItem)
			break;
	}
	if(i == NUM_INVENTORY_MODELS)
		return 0;
	return &m_Models[i];
}


HudItemModel *HudInventory::CreateModel(int nItem)
{
	for(int i=0; i < NUM_INVENTORY_MODELS; i++)
	{
		if(m_Models[i].m_nItem == 0)
			break;
	}
	if(i == NUM_INVENTORY_MODELS)
		return 0;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_MODEL;
	create.m_Flags = FLAG_REALLYCLOSE;
	sprintf(create.m_Filename, "%s", g_ItemTypes[nItem].m_pModel);
	sprintf(create.m_SkinName, "%s", g_ItemTypes[nItem].m_pSkin);

	HudItemModel *pModel = &m_Models[i];
	pModel->m_hModel.m_hObject = MakeObject(&create);
	if(pModel->m_hModel.m_hObject)
	{
		DDWORD dwFlags = g_pClientDE->GetObjectFlags2(pModel->m_hModel.m_hObject);
		g_pClientDE->SetObjectFlags2(pModel->m_hModel.m_hObject, dwFlags | 8);
	}
	pModel->m_fAngle = 0.0f;
	pModel->m_nItem = nItem;
	pModel->m_Poly.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.Create(m_hContainer.m_hObject, BACKGROUND_SPRITE);
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(pModel->m_Poly.m_Container.m_hObject);
	g_pClientDE->SetObjectFlags(pModel->m_Poly.m_Container.m_hObject, dwFlags | FLAG_REALLYCLOSE);
	if(pModel->m_hModel.m_hObject)
		g_pClientDE->SetModelLooping(pModel->m_hModel.m_hObject, DFALSE);
	pModel->m_hUnknown04.m_hObject = 0;
	return pModel;
}


void HudInventory::FreeModel(HudItemModel *pModel)
{
	DELETE_OBJECT(pModel->m_hModel);
	pModel->m_nItem = 0;
	pModel->m_Poly.Remove();
	DELETE_OBJECT(pModel->m_hUnknown04);
}


void HudInventory::FreeModels()
{
	for(int i=0; i < NUM_INVENTORY_MODELS; i++)
		FreeModel(&m_Models[i]);
}


HudItemModel *HudInventory::CreateEmpty()
{
	for(int i=0; i < NUM_INVENTORY_MODELS; i++)
	{
		if(m_Models[i].m_nItem == 0)
			break;
	}
	if(i == NUM_INVENTORY_MODELS)
		return 0;

	m_Models[i].m_nItem = NUM_ITEMS;
	HudItemModel *pModel = &m_Models[i];
	pModel->m_Poly.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	pModel->m_Poly.Create(m_hContainer.m_hObject, BACKGROUND_SPRITE);
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(pModel->m_Poly.m_Container.m_hObject);
	g_pClientDE->SetObjectFlags(pModel->m_Poly.m_Container.m_hObject, dwFlags | FLAG_REALLYCLOSE);
	return pModel;
}


// The polygon of the model stays, and the next CreateEmpty makes it again.
void HudInventory::FreeEmpty()
{
	for(int i=0; i < NUM_INVENTORY_MODELS; i++)
	{
		if(m_Models[i].m_nItem == NUM_ITEMS)
			m_Models[i].m_nItem = 0;
	}
}


bool HudInventory::CanAutoHide()
{
	if(m_bInfo)
		return false;
	return m_bAutoHide != 0;
}
