// Crate.cpp -- CCrate, a window that can have a crate above it.
//
// object.lto 0x1003c0a0 to 0x1003c420.

#include "Crate.h"
#include "Print.h"
#include "PropReader.h"


BEGIN_CLASS(CCrate)
	ADD_STRINGPROP_FLAG(object_above_name, "", 0)
END_CLASS_DEFAULT_FLAGS(CCrate, CWindow, NULL, NULL, 0)


IMPLEMENT_FROMOBJECT(CCrate)		// 0x1003c190
IMPLEMENT_FROMHANDLE(CCrate)


CCrate::CCrate()
{
}


CCrate::~CCrate()
{
}


void CCrate::PreCreate(ObjectCreate *pCreate, int nType)
{
	CWindow::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader prop;
		prop.GetString256(m_AboveName, "object_above_name");
	}
}


// The damage goes to the crate at the top of the pile.
void CCrate::Unknown20(DamageInfo *pDamage)
{
	if(m_bBroken == true)
		return;

	CCrate *pCrate = FindTop(this);
	if(pCrate)
	{
		pCrate->CWindow::Unknown20(pDamage);
		if(pCrate->m_bBroken)
			g_pServerDE->RemoveObject(pCrate->m_hObject);
	}
}


CCrate* CCrate::FindTop(CCrate *pStart)
{
	CCrate *pCrate = this;

	while(pCrate->m_AboveName.m_Text[0])
	{
		CWindow *pWindow = CWindow::Find(pCrate->m_AboveName);
		if(!pWindow)
		{
			PrintAll("No crate with name %s specified in crate %s", pCrate->m_AboveName.m_Text, pCrate->m_Name.m_Text);
			return pCrate;
		}

		CCrate *pAbove = CCrate::FromObject(pWindow);
		if(!pAbove)
		{
			PrintAll("Object named in crate %s is not a crate.", pCrate->m_Name.m_Text);
			return pCrate;
		}

		if(pAbove == pStart)
		{
			PrintAll("Crates %s and %s part of circular above dependency loop!", pCrate->m_Name.m_Text, pStart->m_Name.m_Text);
			return pCrate;
		}

		if(pWindow->m_bBroken == true)
			return pCrate;

		pCrate = pAbove;
	}

	return pCrate;
}


void CCrate::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CWindow::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_AboveName);
}


void CCrate::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CWindow::LoadObject(hRead, dwParam);
	m_AboveName.Set(g_pServerDE->ReadFromMessageString(hRead));
}
