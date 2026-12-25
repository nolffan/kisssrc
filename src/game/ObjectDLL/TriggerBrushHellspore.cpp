// TriggerBrushHellspore.cpp -- CTriggerBrushHellspore, a volume that starts and stops hellspores.
//
// object.lto 0x10030380 to 0x10030a70.

#include "TriggerBrushHellspore.h"
#include "ContainerCodes.h"
#include "Hellspore.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "StrCopy.h"


static bool		s_bCreating;		// 0x101515cc


BEGIN_CLASS(CTriggerBrushHellspore)
	ADD_STRINGPROP_FLAG(hellspore_name, "", 0)
	ADD_STRINGPROP_FLAG(hellspore_name2, "", 0)
	ADD_STRINGPROP_FLAG(hellspore_name3, "", 0)
	ADD_STRINGPROP_FLAG(hellspore_name4, "", 0)
	ADD_STRINGPROP_FLAG(hellspore_name5, "", 0)
	ADD_STRINGPROP_FLAG(hellspore_name6, "", 0)
	ADD_STRINGPROP_FLAG(hellspore_name7, "", 0)
	ADD_STRINGPROP_FLAG(hellspore_name8, "", 0)
END_CLASS_DEFAULT_FLAGS(CTriggerBrushHellspore, CTriggerBrush, NULL, NULL, 0)


CTriggerBrushHellspore::CTriggerBrushHellspore()
{
	m_bErrorShown = false;
}


CTriggerBrushHellspore::~CTriggerBrushHellspore()
{
	if(s_bCreating == true)
	{
		PrintAll("Invalid CTriggerBrushHellspore object \"%s\", might be because there are no brushes.", (char*)m_Name);
		s_bCreating = false;
	}
}


void CTriggerBrushHellspore::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	s_bCreating = true;
	*pCreate->m_pContainerCode = CC_TRIGGERHELLSPORE;

	if(nType == 1)
	{
		PropReader prop;
		prop.GetString16(m_Hellspores[0], "hellspore_name");
		prop.GetString16(m_Hellspores[1], "hellspore_name2");
		prop.GetString16(m_Hellspores[2], "hellspore_name3");
		prop.GetString16(m_Hellspores[3], "hellspore_name4");
		prop.GetString16(m_Hellspores[4], "hellspore_name5");
		prop.GetString16(m_Hellspores[5], "hellspore_name6");
		prop.GetString16(m_Hellspores[6], "hellspore_name7");
		prop.GetString16(m_Hellspores[7], "hellspore_name8");
	}
}


void CTriggerBrushHellspore::InitialUpdate(int nType)
{
	s_bCreating = false;
	CTriggerBrush::InitialUpdate(nType);
	SetClipToFlags(0);
	SetClipFlags(0);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CTriggerBrushHellspore::Enter(HOBJECT &hObject)
{
	if(!IsPlayer(hObject))
		return;

	for(int i=0; i < NUM_TRIGGER_HELLSPORES; i++)
	{
		if(!m_Hellspores[i][0])
			continue;

		CHellspore *pHellspore = CHellspore::Find(m_Hellspores[i]);
		if(!pHellspore)
		{
			if(!m_bErrorShown)
			{
				PrintAll("CTriggerBrushHellspore could not find hellspore with name %s", (char*)m_Hellspores[i]);
				m_bErrorShown = true;
			}
		}
		else
			pHellspore->Start();
	}
}


void CTriggerBrushHellspore::Leave(HOBJECT &hObject)
{
	if(!IsPlayer(hObject))
		return;

	for(int i=0; i < NUM_TRIGGER_HELLSPORES; i++)
	{
		if(!m_Hellspores[i][0])
			continue;

		CHellspore *pHellspore = CHellspore::Find(m_Hellspores[i]);
		if(!pHellspore)
		{
			if(!m_bErrorShown)
			{
				PrintAll("CTriggerBrushHellspore could not find hellspore with name %s", (char*)m_Hellspores[i]);
				m_bErrorShown = true;
			}
		}
		else
			pHellspore->Stop();
	}
}


void CTriggerBrushHellspore::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bErrorShown);
	for(int i=0; i < NUM_TRIGGER_HELLSPORES; i++)
		g_pServerDE->WriteToMessageString(hWrite, m_Hellspores[i]);
}


void CTriggerBrushHellspore::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bErrorShown = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	for(int i=0; i < NUM_TRIGGER_HELLSPORES; i++)
		m_Hellspores[i].Set(g_pServerDE->ReadFromMessageString(hRead));
}
