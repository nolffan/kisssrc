// GibTrailSfx.cpp -- see GibTrailSfx.h
//
// cshell.dll 0x20065380 to 0x200656f0.

#include "GibTrailSfx.h"
#include "GoreSetting.h"

static GibTrailCreator	g_GibTrails;
static SfxRegister		g_RegisterGibTrails(SFX_GIBTRAIL, &g_GibTrails);


void GibTrailCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	int nType = g_pClientDE->ReadFromMessageByte(hMessage);
	if(!GORE_LEVEL())
		return;
	for(int i=0; i < m_List.m_nItems; i++)
	{
		GibTrail *pTrail = m_List.m_pItems[i];
		if(pTrail->m_hObject == object.m_hObject && pTrail->m_nType == nType)
			return;
	}
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	GibTrail *pNew = new GibTrail(object.m_hObject);
	if(!pNew)
		return;
	pNew->m_nType = nType;
	if(!m_List.AddItem(pNew))
		delete pNew;
}


void GibTrailCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
		m_List.m_pItems[i]->Update(fTime);
}


void GibTrailCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		if(object.m_hObject == m_List.m_pItems[i]->m_hObject)
			m_List.DeleteItem(i);
	}
}
