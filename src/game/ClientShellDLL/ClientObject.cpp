// ClientObject.cpp -- a handle of a model of the client.
//
// cshell.dll 0x200b95d0 to 0x200b9900. The names are ours.

#include <string.h>
#include "ShellParts.h"
#include "StrCopy.h"

#define NODENAME_LEN	0x100

extern char g_EmptyText[];			// 0x20128134


HLOCALOBJ	g_hMadeObject;


// pName can be a part of the name.
void ObjectHandle::HideNode(char *pName, bool bHide)
{
	HMODELNODE hNode = (HMODELNODE)-1;

	if(g_pClientDE->GetNextModelNode(m_hObject, (HMODELNODE)-1, &hNode) != DE_OK)
		return;
	do
	{
		FixedString<NODENAME_LEN> name;
		if(g_pClientDE->GetModelNodeName(m_hObject, hNode, name.m_Text, NODENAME_LEN) == DE_OK)
		{
			name.ToLower();
			if(strstr(name.m_Text, pName))
				g_pClientDE->SetModelNodeHideStatus(m_hObject, name.m_Text, bHide);
		}
	}
	while(g_pClientDE->GetNextModelNode(m_hObject, hNode, &hNode) == DE_OK);
}


// The name of a node, which stays after the function.
class NodeName
{
	public:

					NodeName(char *pText)	{CopyString(m_Text, pText, NODENAME_LEN-1);}
					~NodeName()				{}

		char		m_Text[NODENAME_LEN];
};


char* ObjectHandle::FindNode(char *pName)
{
	static NodeName s_Name(g_EmptyText);		// 0x201c5c60
	HMODELNODE hNode = (HMODELNODE)-1;

	if(g_pClientDE->GetNextModelNode(m_hObject, (HMODELNODE)-1, &hNode) != DE_OK)
		return 0;
	do
	{
		if(g_pClientDE->GetModelNodeName(m_hObject, hNode, s_Name.m_Text, NODENAME_LEN) == DE_OK)
		{
			FixedString<NODENAME_LEN> name;
			memcpy(name.m_Text, s_Name.m_Text, NODENAME_LEN);
			name.ToLower();
			if(strstr(name.m_Text, pName))
				return s_Name.m_Text;
		}
	}
	while(g_pClientDE->GetNextModelNode(m_hObject, hNode, &hNode) == DE_OK);
	return 0;
}


void ObjectHandle::SetScale(float fScale)
{
	DVector vScale;
	VEC_SET(vScale, fScale, fScale, fScale);
	g_pClientDE->SetObjectScale(m_hObject, &vScale);

	HMODELANIM hAnim = g_pClientDE->GetModelAnimation(m_hObject);
	if(hAnim != (HMODELANIM)-1)
	{
		DVector vMin, vMax;
		g_pCommonLT->GetModelAnimUserDims(m_hObject, &vMin, &vMax, hAnim);
		vMin *= fScale;
		vMax *= fScale;
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	}
}
