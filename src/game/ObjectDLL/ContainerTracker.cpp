// ContainerTracker.cpp -- the containers that a player is in.
//
// object.lto 0x100d6ca0 to 0x100d74f0. The names are ours.

#include "ContainerCodes.h"
#include "ContainerTracker.h"
#include "PlayerObj.h"
#include "PlayerSounds.h"
#include "SaveLoad.h"
#include "TriggerBrush.h"

#define SOUND_INTERVAL	2.0f

static HOBJECT	s_Containers[MAX_CONTAINERS];		// 0x1015bb98
static DFLOAT	s_Offsets[MAX_CONTAINERS];			// 0x1015bc18


ContainerTracker::ContainerTracker()
{
	m_vPos.x = m_vPos.y = m_vPos.z = 0.0f;
	m_fNextIn = 0.0f;
	m_fNextOut = 0.0f;
}


ContainerTracker::~ContainerTracker()
{
}


void ContainerTracker::Init(HOBJECT hObject)
{
	m_hObject = hObject;
	g_pServerDE->GetObjectPos(hObject, &m_vPos);
	GetContainers(&m_Current);
	EnterAll(m_hObject, &m_Current);
	m_Entered.Copy(&m_Current);
	m_Left.Clear();
	m_fNextOut = m_fNextIn = 0.0f;
}


void ContainerTracker::Update(DDWORD dwUnused)
{
	CharList now;

	GetContainers(&now);

	m_Entered.Clear();
	now.GetMissing(&m_Current, &m_Entered);
	EnterAll(m_hObject, &m_Entered);

	m_Left.Clear();
	m_Current.GetMissing(&now, &m_Left);
	LeaveAll(m_hObject, &m_Left);

	while(m_Current.m_pHead)
	{
		CharNode *pNext = m_Current.m_pHead->m_pNext;
		delete m_Current.m_pHead;
		m_Current.m_pHead = pNext;
	}
	m_Current.m_pHead = now.m_pHead;
	m_Current.m_nCount = now.m_nCount;
	now.m_pHead = 0;
	now.m_nCount = 0;
}


void ContainerTracker::GetContainers(CharList *pList)
{
	pList->Clear();
	int nCount = g_pServerDE->GetObjectContainers(m_hObject, s_Containers, (DDWORD*)s_Offsets, MAX_CONTAINERS);
	for(int i = 0; i < nCount; i++)
		pList->Add(s_Containers[i]);
}


void ContainerTracker::Enter(HOBJECT hObject, HOBJECT hContainer)
{
	CTriggerBrush *pBrush = CTriggerBrush::Get(hContainer);
	if(!pBrush)
		EnterVolume(hObject, hContainer);
	else
	{
		ObjectRef ref(hObject);
		pBrush->Enter(ref.m_hObject);
	}
}


void ContainerTracker::Leave(HOBJECT hObject, HOBJECT hContainer)
{
	CTriggerBrush *pBrush = CTriggerBrush::Get(hContainer);
	if(!pBrush)
		LeaveVolume(hObject, hContainer);
	else
	{
		ObjectRef ref(hObject);
		pBrush->Leave(ref.m_hObject);
	}
}


void ContainerTracker::EnterAll(HOBJECT hObject, CharList *pList)
{
	for(CharNode *pNode = pList->m_pHead; pNode; pNode = pNode->m_pNext)
		Enter(hObject, pNode->m_hObject);
}


void ContainerTracker::LeaveAll(HOBJECT hObject, CharList *pList)
{
	for(CharNode *pNode = pList->m_pHead; pNode; pNode = pNode->m_pNext)
		Leave(hObject, pNode->m_hObject);
}


void ContainerTracker::PlayInSound(CPlayerObj *pPlayer, char *pName, float fTime)
{
	float fNow = g_pServerDE->GetTime();
	if(m_fNextIn <= fNow)
	{
		if(pPlayer)
			pPlayer->PlayVoice(pName);
		m_fNextIn = fNow + fTime;
	}
}


void ContainerTracker::EnterVolume(HOBJECT hObject, HOBJECT hContainer)
{
	if(!hContainer || !hObject)
		return;

	D_WORD nCode;
	g_pServerDE->GetContainerCode(hContainer, &nCode);
	int nLiquid = nCode;
	CPlayerObj *pPlayer = GetPlayer(hObject);
	switch(nLiquid)
	{
		case 1:
			PlayInSound(pPlayer, g_WaterSounds[0].m_In[0], SOUND_INTERVAL);
			break;
		case 2:
			PlayInSound(pPlayer, g_WaterSounds[0].m_In[0], SOUND_INTERVAL);
			break;
		case 3:
			PlayInSound(pPlayer, g_WaterSounds[0].m_In[0], SOUND_INTERVAL);
			break;
		case 4:
			PlayInSound(pPlayer, g_WaterSounds[1].m_In[0], SOUND_INTERVAL);
			break;
		case 5:
			PlayInSound(pPlayer, g_WaterSounds[1].m_In[0], SOUND_INTERVAL);
			break;
		case 6:
			PlayInSound(pPlayer, g_WaterSounds[1].m_In[0], SOUND_INTERVAL);
			break;
		case 10:
			PlayInSound(pPlayer, g_WaterSounds[1].m_In[0], SOUND_INTERVAL);
			break;
		case 7:
			PlayInSound(pPlayer, g_WaterSounds[1].m_In[0], SOUND_INTERVAL);
			break;
		case 8:
			PlayInSound(pPlayer, g_WaterSounds[1].m_In[0], SOUND_INTERVAL);
			break;
		case 9:
			PlayInSound(pPlayer, g_WaterSounds[1].m_In[0], SOUND_INTERVAL);
			break;
	}
}


void ContainerTracker::PlayOutSound(CPlayerObj *pPlayer, char *pName, float fTime)
{
	float fNow = g_pServerDE->GetTime();
	if(m_fNextOut <= fNow)
	{
		if(pPlayer)
			pPlayer->PlayVoice(pName);
		m_fNextOut = fNow + fTime;
	}
}


void ContainerTracker::LeaveVolume(HOBJECT hObject, HOBJECT hContainer)
{
	if(!hContainer || !hObject)
		return;

	D_WORD nCode;
	g_pServerDE->GetContainerCode(hContainer, &nCode);
	int nLiquid = nCode;
	CPlayerObj *pPlayer = GetPlayer(hObject);
	switch(nLiquid)
	{
		case 1:
			PlayOutSound(pPlayer, g_WaterSounds[0].m_Out[0], SOUND_INTERVAL);
			break;
		case 2:
			PlayOutSound(pPlayer, g_WaterSounds[0].m_Out[0], SOUND_INTERVAL);
			break;
		case 3:
			PlayOutSound(pPlayer, g_WaterSounds[0].m_Out[0], SOUND_INTERVAL);
			break;
		case 4:
			PlayOutSound(pPlayer, g_WaterSounds[1].m_Out[0], SOUND_INTERVAL);
			break;
		case 5:
			PlayOutSound(pPlayer, g_WaterSounds[1].m_Out[0], SOUND_INTERVAL);
			break;
		case 6:
			PlayOutSound(pPlayer, g_WaterSounds[1].m_Out[0], SOUND_INTERVAL);
			break;
		case 10:
			PlayOutSound(pPlayer, g_WaterSounds[1].m_Out[0], SOUND_INTERVAL);
			break;
		case 7:
			PlayOutSound(pPlayer, g_WaterSounds[1].m_Out[0], SOUND_INTERVAL);
			break;
		case 8:
			PlayOutSound(pPlayer, g_WaterSounds[1].m_Out[0], SOUND_INTERVAL);
			break;
		case 9:
			PlayOutSound(pPlayer, g_WaterSounds[1].m_Out[0], SOUND_INTERVAL);
			break;
	}
}


void ContainerTracker::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hObject);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	SaveList(hWrite, &m_Current);
	SaveList(hWrite, &m_Left);
	SaveList(hWrite, &m_Entered);
	SaveFloat(hWrite, m_fNextIn);
	SaveFloat(hWrite, m_fNextOut);
}


void ContainerTracker::Load(HMESSAGEREAD hRead)
{
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hObject);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	LoadList(hRead, &m_Current);
	LoadList(hRead, &m_Left);
	LoadList(hRead, &m_Entered);
	m_fNextIn = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextOut = g_pServerDE->ReadFromMessageFloat(hRead);
}


void ContainerTracker::SaveList(HMESSAGEWRITE hWrite, CharList *pList)
{
	g_pServerDE->WriteToMessageDWord(hWrite, pList->m_nCount);
	for(CharNode *pNode = pList->m_pHead; pNode; pNode = pNode->m_pNext)
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, pNode->m_hObject);
}


void ContainerTracker::LoadList(HMESSAGEREAD hRead, CharList *pList)
{
	pList->Clear();
	DDWORD nCount = g_pServerDE->ReadFromMessageDWord(hRead);
	if(nCount)
	{
		for(DDWORD i = 0; i < nCount; i++)
			pList->Add(ReadHandle(hRead));
	}
}
