// DeadBody.cpp -- see DeadBody.h
//
// cshell.dll 0x20063340 to 0x20063ed0.

#include "DeadBody.h"
#include "NetClient.h"
#include "ObjectCreate.h"

static DeadBodyCreator	g_DeadBodies;
static SfxRegister		g_RegisterDeadBodies(SFX_DEADBODY, &g_DeadBodies);


DeadBody* DeadBodyPool::Alloc()
{
	while(m_nActive >= MAX_DEADBODIES)
		FreeOldest();

	DeadBody *pBody = Pool<DeadBody>::Alloc();
	if(!pBody)
		return 0;
	if(!m_pActive)
	{
		m_pActive = pBody;
		pBody->m_pNextActive = 0;
	}
	else
	{
		pBody->m_pNextActive = m_pActive;
		m_pActive = pBody;
	}
	m_nActive++;
	return pBody;
}


bool DeadBodyPool::Free(DeadBody *pBody)
{
	DeadBody *pPrev = 0;
	DeadBody *pCur = m_pActive;

	if(!pBody)
		return true;
	if(pBody < m_pItems || pBody - m_pItems >= m_nMax)
		return false;
	while(pCur)
	{
		if(pCur == pBody)
		{
			if(!pPrev)
				m_pActive = pCur->m_pNextActive;
			else
				pPrev->m_pNextActive = pCur->m_pNextActive;
			m_nActive--;
			Pool<DeadBody>::Free(pCur);
			return true;
		}
		pPrev = pCur;
		pCur = pCur->m_pNextActive;
	}
	return false;
}


bool DeadBodyPool::FreeOldest()
{
	DeadBody *pOldest = 0;
	DeadBody *pBody = m_pActive;
	float fOldest = g_pClientDE->GetTime() + 1.0f;
	for(; pBody; pBody = pBody->m_pNextActive)
	{
		if(fOldest > pBody->m_fStartTime)
		{
			fOldest = pBody->m_fStartTime;
			pOldest = pBody;
		}
	}
	if(pOldest)
	{
		Free(pOldest);
		return true;
	}
	return false;
}


void DeadBodyPool::FreeAll()
{
	DeadBody *pBody = m_pActive;
	while(pBody)
	{
		DeadBody *pNext = pBody->m_pNextActive;
		Pool<DeadBody>::Free(pBody);
		pBody = pNext;
	}
	m_nActive = 0;
	m_pActive = 0;
}


void DeadBodyCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos;

	DBYTE nPlayer = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	PlayerView *pView = g_NetClient.m_Views.Find(nPlayer);
	if(!pView || !pView->m_hObject)
		return;

	HLOCALOBJ hObject = CreateBody(pView);
	if(!hObject)
		return;
	g_pClientDE->SetObjectPos(hObject, &vPos);
	DeadBody *pBody = m_Pool.Alloc();
	pBody->m_nCharacter = pView->m_nCharacter;
	pBody->m_nAnim = pView->m_Death.m_nAnim;
	pBody->m_bLoop = false;
	pBody->m_bTurn = pView->m_bTurn;
	pBody->m_bDead = pView->m_bDead;
	pBody->m_fPitch = 0.0f;
	pBody->m_fYaw = 0.0f;
	pBody->m_fTorsoYaw = 0.0f;
	pBody->m_hObject = hObject;
	DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(pView->m_hObject);
	pBody->SetFlags(dwFlags, 0, false);
	g_pClientDE->SetObjectClientFlags(pBody->m_hTorso, 0);
	g_pClientDE->SetModelLooping(pBody->m_hTorso, DFALSE);
	g_pClientDE->SetModelLastFrame(pBody->m_hTorso);
	pBody->m_dwUserFlags = dwFlags;
	float fTime = g_pClientDE->GetTime();
	pBody->m_fStartTime = fTime;
	pBody->m_fEndTime = fTime + 3.0f;
}


void DeadBodyCreator::Update(float fTime)
{
	for(DeadBody *pBody = m_Pool.m_pActive; pBody; pBody = pBody->m_pNextActive)
		pBody->Update();
}


void DeadBodyCreator::Clear()
{
	m_Pool.FreeAll();
}


HLOCALOBJ CreateBody(PlayerView *pView)
{
	DVector vPos;
	DRotation rot;

	HLOCALOBJ hObject = pView->m_hObject;
	g_pClientDE->GetObjectPos(hObject, &vPos);
	g_pClientDE->GetObjectRotation(hObject, &rot);
	ObjectCreate create;
	switch(pView->m_nCharacter)
	{
		case 0:
			create.SetFilename("models/player/starbearer/pablo.abc");
			create.SetSkinName("skins/player/starbearer/pablo_m.dtx");
			break;
		case 1:
			create.SetFilename("models/player/beastking/patrick.abc");
			create.SetSkinName("skins/player/beastking/patrick_m.dtx");
			break;
		case 2:
			create.SetFilename("models/player/celestial/andy.abc");
			create.SetSkinName("skins/player/celestial/andy_m.dtx");
			break;
		case 3:
			create.SetFilename("models/player/demon/gabe.abc");
			create.SetSkinName("skins/player/demon/gabe_m.dtx");
			break;
	}
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hObject);
	create.m_pStruct->m_ObjectType = OT_MODEL;
	*create.m_pFlags = (dwFlags & ~0x400) | FLAG_VISIBLE;
	*create.m_pPos = vPos;
	*create.m_pRotation = rot;
	HLOCALOBJ hBody = CreateObject(&create);
	if(!hBody)
		return 0;
	g_pClientDE->SetObjectUserFlags(hBody, g_pClientDE->GetObjectUserFlags(hObject));
	g_pClientDE->SetObjectFlags2(hBody, g_pClientDE->GetObjectFlags2(hObject));
	g_pClientDE->SetModelAnimation(hBody, pView->m_Death.m_hAnim);
	g_pClientDE->SetModelLooping(hBody, DFALSE);
	g_pClientDE->SetModelLastFrame(hBody);
	return hBody;
}
