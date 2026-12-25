// NodeLink.cpp -- CNodeLink, one end of a link between two node volumes.
//
// object.lto 0x10094940 to 0x10094b70.

#include "NodeLink.h"
#include "ObjectCreate.h"

BEGIN_CLASS(CNodeLink)
	ADD_STRINGPROP(NodeVolume, "")
	ADD_STRINGPROP(NodeLink, "")
END_CLASS_DEFAULT_FLAGS(CNodeLink, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)

IMPLEMENT_FROMHANDLE(CNodeLink)


CNodeLink::CNodeLink(DBYTE nType) : CBaseClass(nType)
{
	m_NodeVolume[0] = 0;
	m_NodeLink[0] = 0;
	VEC_INIT(m_Unknown254);
}


void CNodeLink::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = FLAG_GOTHRUWORLD;
	pCreate->SetFilename("");
	pCreate->SetSkinName("");

	if(nType == 1)
	{
		g_pServerDE->GetPropString("NodeVolume", m_NodeVolume, sizeof(m_NodeVolume));
		g_pServerDE->GetPropString("NodeLink", m_NodeLink, sizeof(m_NodeLink));
	}
}


void CNodeLink::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 1.0f);
}
