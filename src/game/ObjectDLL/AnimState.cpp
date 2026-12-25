// AnimState.cpp -- the animation of a model: one that loops, and one that plays one time.
//
// object.lto 0x100d32d0 to 0x100d3510. The names are ours.

#include <string.h>
#include "AnimState.h"


AnimState::AnimState()
{
	m_hLooping = (HMODELANIM)-1;
	m_bOnce = false;
}


void AnimState::SetLooping(HMODELANIM hAnim, CBaseClass *pObject)
{
	if(m_hLooping != hAnim)
	{
		m_hLooping = hAnim;
		if(!m_bOnce)
		{
			g_pServerDE->SetModelAnimation(pObject->m_hObject, hAnim);
			g_pServerDE->SetModelLooping(pObject->m_hObject, DTRUE);
		}
	}
}


void AnimState::PlayOnce(HMODELANIM hAnim, CBaseClass *pObject)
{
	m_bOnce = true;
	g_pServerDE->SetModelAnimation(pObject->m_hObject, hAnim);
	g_pServerDE->SetModelLooping(pObject->m_hObject, DFALSE);
}


void AnimState::StopOnce(CBaseClass *pObject)
{
	if(m_bOnce)
	{
		g_pServerDE->SetModelAnimation(pObject->m_hObject, m_hLooping);
		g_pServerDE->SetModelLooping(pObject->m_hObject, DTRUE);
		m_bOnce = false;
	}
}


void AnimState::PlayFinal(HMODELANIM hAnim, CBaseClass *pObject)
{
	g_pServerDE->SetModelAnimation(pObject->m_hObject, hAnim);
	g_pServerDE->SetModelLooping(pObject->m_hObject, DFALSE);
	m_bOnce = false;
}


void AnimState::OnStringKey(char *pKey, CBaseClass *pObject)
{
	if(m_bOnce && stricmp(pKey, "animdone") == 0)
	{
		m_bOnce = false;
		g_pServerDE->SetModelAnimation(pObject->m_hObject, m_hLooping);
		g_pServerDE->SetModelLooping(pObject->m_hObject, DTRUE);
	}
}


bool AnimState::Update(CBaseClass *pObject)
{
	if(m_bOnce && (g_pServerDE->GetModelPlaybackState(pObject->m_hObject) & MS_PLAYDONE))
	{
		g_pServerDE->SetModelAnimation(pObject->m_hObject, m_hLooping);
		g_pServerDE->SetModelLooping(pObject->m_hObject, DTRUE);
		m_bOnce = false;
		return true;
	}

	return false;
}


bool AnimState::IsPlayingOnce()
{
	return m_bOnce;
}


void AnimState::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageDWord(hWrite, m_hLooping);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnce);
}


void AnimState::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_hLooping = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
