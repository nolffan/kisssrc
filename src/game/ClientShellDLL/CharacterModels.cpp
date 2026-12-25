// CharacterModels.cpp -- the models of the menus for the characters: the bodies, the heads and
// the cube that they stand on.
//
// cshell.dll 0x2000b870 to 0x2000c740. The names are ours.

#include "CharacterModels.h"
#include "ClientShell.h"
#include "ObjectCreate.h"
#include "OtherParts.h"
#include "RenderList.h"
#include "SceneLight.h"


void AvatarCube::Create()
{
	Term();

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename("models/player/AvatarCube.abc");
	create.SetSkinName("skins/player/AvatarCube.dtx");
	create.SetEnvMapName("textures/metal2.dtx");
	*create.m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE | FLAG_ENVIRONMENTMAP;
	*create.m_pPos = DVector(0.0f, 46.0f, 0.0f);
	*create.m_pScale = DVector(1.0f, 0.9f, 1.0f);
	m_hObject = CreateObject(&create);
}


void AvatarCube::Term()
{
	if(m_hObject)
	{
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}
	if(m_pLights)
	{
		delete m_pLights;
		m_pLights = 0;
	}
}


void AvatarCube::Update(float fTime)
{
	if(m_pLights)
		m_pLights->Update(fTime);
}


void AvatarCube::AddObjects(RenderList *pList)
{
	int i;

	if(m_pLights)
	{
		for(i=0; i < m_pLights->m_nLights; i++)
			pList->Add(m_pLights->Get(i)->m_hLight);
	}
	pList->Add(m_hObject);
	if(m_pLights)
	{
		for(i=0; i < m_pLights->m_nLights; i++)
		{
			if(m_pLights->Get(i)->m_hSprite)
				pList->Add(m_pLights->Get(i)->m_hSprite);
		}
	}
}


HLOCALOBJ Avatar::CreateBody(int nCharacter, DVector *pPos, DRotation *pRot)
{
	ObjectCreate create;
	char *pModel, *pSkin;

	GetCharacterFiles(nCharacter, &pModel, &pSkin, g_pClientShell->IsNetClient());
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename(pModel);
	create.SetSkinName(pSkin);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE;
	*create.m_pFlags2 = 0x100;
	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;
	HLOCALOBJ hObject = CreateObject(&create);
	if(!hObject)
		return 0;

	HMODELANIM hAnim = g_pClientDE->GetAnimIndex(hObject, "SelectAmb");
	g_pClientDE->SetModelAnimation(hObject, hAnim);
	g_pClientDE->SetModelLooping(hObject, DTRUE);
	return hObject;
}


PlayerView* Avatar::CreateView(int nCharacter, DVector *pPos, DRotation *pRot, DDWORD dwUserFlags)
{
	PlayerView *pView = new PlayerView;
	if(!pView)
		return 0;

	pView->m_hObject = CreateBody(nCharacter, pPos, pRot);
	if(!pView->m_hObject)
	{
		pView->Term();
		delete pView;
		return 0;
	}

	dwUserFlags |= 0x40000;
	g_pClientDE->SetObjectUserFlags(pView->m_hObject, dwUserFlags);
	pView->m_nCharacter = nCharacter;
	pView->m_nID = g_NetClient.m_nID - 1;
	pView->m_fYaw = 0.0f;
	pView->m_fPitch = 0.0f;
	pView->m_fTorsoYaw = pView->m_fYaw;
	pView->SetFlags(dwUserFlags, 0, false);
	g_pClientDE->SetObjectClientFlags(pView->m_hTorso, 0);
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(pView->m_hTorso);
	g_pClientDE->SetObjectFlags(pView->m_hTorso, dwFlags & ~FLAG_ANIMTRANSITION);
	DDWORD dwFlags2 = g_pClientDE->GetObjectFlags2(pView->m_hTorso);
	g_pClientDE->SetObjectFlags2(pView->m_hTorso, dwFlags2 | 0x100);
	pView->m_nAnim = (D_WORD)g_pClientDE->GetAnimIndex(pView->m_hTorso, "SelectAmb");
	g_pClientDE->SetModelAnimation(pView->m_hTorso, pView->m_nAnim);
	g_pClientDE->SetModelLooping(pView->m_hTorso, DTRUE);
	pView->m_dwUserFlags = dwUserFlags;
	return pView;
}


void Avatar::Create(int nCharacter, DVector *pPos, DRotation *pRot, DDWORD dwUserFlags)
{
	Term();
	m_pView = CreateView(nCharacter, pPos, pRot, dwUserFlags);
	if(m_pView)
		m_pLights = new SceneLights;
}


void Avatar::Term()
{
	if(m_pView)
	{
		if(m_pView->m_hObject)
		{
			g_pClientDE->DeleteObject(m_pView->m_hObject);
			m_pView->m_hObject = 0;
		}
		m_pView->Term();
		if(m_pView)
		{
			delete m_pView;
			m_pView = 0;
		}
	}
	if(m_pLights)
	{
		delete m_pLights;
		m_pLights = 0;
	}
}


void Avatar::Update(float fTime)
{
	if(m_pView)
		m_pView->Update();
	if(m_pLights)
		m_pLights->Update(fTime);
}


void Avatar::AddObjects(RenderList *pList)
{
	int i;

	for(i=0; i < m_pLights->m_nLights; i++)
		pList->Add(m_pLights->Get(i)->m_hLight);

	pList->Add(m_pView->m_hObject);
	pList->Add(m_pView->m_hTorso);
	pList->Add(m_hUnknown08);
	for(i=0; i < NUM_VIEW_PARTS; i++)
	{
		if(m_pView->m_hParts[i])
			pList->Add(m_pView->m_hParts[i]);
	}
	for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
	{
		if(m_pView->m_Attachments[i].m_hObject)
			pList->Add(m_pView->m_Attachments[i].m_hObject);
	}

	for(i=0; i < m_pLights->m_nLights; i++)
	{
		if(m_pLights->Get(i)->m_hSprite)
			pList->Add(m_pLights->Get(i)->m_hSprite);
	}
}


AvatarHead::AvatarHead()
{
	m_hObject = 0;
	m_nState = HEAD_OFF;
	m_fAlpha = 0.25f;
}


AvatarHead::~AvatarHead()
{
	Term();
}


void AvatarHead::Term()
{
	if(m_hObject)
	{
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}
}


void AvatarHead::Create(int nCharacter, DVector *pPos, DRotation *pRot)
{
	ObjectCreate create(OT_MODEL);

	if(nCharacter == 0)
	{
		create.SetFilename("models/player/starbearer/starbearer_head.abc");
		create.SetSkinName("skins/player/starbearer/starbearer_head.dtx");
	}
	else if(nCharacter == 1)
	{
		create.SetFilename("models/player/beastking/beastking_head.abc");
		create.SetSkinName("skins/player/beastking/beastking_head.dtx");
	}
	else if(nCharacter == 2)
	{
		create.SetFilename("models/player/celestial/celestial_head.abc");
		create.SetSkinName("skins/player/celestial/celestial_head.dtx");
	}
	else if(nCharacter == 3)
	{
		create.SetFilename("models/player/demon/demon_head.abc");
		create.SetSkinName("skins/player/demon/demon_head.dtx");
	}

	*create.m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE;
	*create.m_pFlags2 = 0x100;
	g_pClientDE->EulerRotateY(pRot, MATH_PI);
	*create.m_pRotation = *pRot;
	*create.m_pPos = *pPos;
	m_hObject = CreateObject(&create);
	if(m_hObject)
		g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 0.0f);
}


void AvatarHead::Update(float fTime)
{
	if(m_nState == HEAD_FADEIN)
	{
		m_fTime += fTime;
		double fAlpha;
		if(m_fTime >= m_fDuration)
		{
			fAlpha = 1.0f;
			m_nState = HEAD_ON;
		}
		else
			fAlpha = m_fTime / m_fDuration;
		fAlpha *= m_fAlpha;
		g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, (float)fAlpha);
	}
	else if(m_nState == HEAD_FADEOUT)
	{
		m_fTime += fTime;
		double fAlpha;
		if(m_fTime >= m_fDuration)
		{
			fAlpha = 0.0f;
			m_nState = HEAD_OFF;
		}
		else
			fAlpha = 1.0f - m_fTime / m_fDuration;
		fAlpha *= m_fAlpha;
		g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, (float)fAlpha);
	}

	if(m_nState == HEAD_OFF)
	{
		DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_hObject);
		g_pClientDE->SetObjectFlags(m_hObject, dwFlags & ~FLAG_VISIBLE);
	}
	else
	{
		DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_hObject);
		g_pClientDE->SetObjectFlags(m_hObject, dwFlags | FLAG_VISIBLE);
	}
}


void AvatarHead::AddObjects(RenderList *pList)
{
	pList->Add(m_hObject);
}
