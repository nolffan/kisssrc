// GenericTarget.cpp -- CGenericTarget, a position in the level that other objects aim at.
//
// object.lto 0x100db150 to 0x100db370.

#include "GenericTarget.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CGenericTarget)
END_CLASS_DEFAULT(CGenericTarget, CBaseClass, NULL, NULL)


CGenericTarget::CGenericTarget(DBYTE nType) : CBaseClass(nType)
{
	m_bRemove = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGenericTarget::~CGenericTarget   [0x100db280]
// ----------------------------------------------------------------------- //
CGenericTarget::~CGenericTarget()
{
}


void CGenericTarget::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	pCreate->SetFilename("");
	pCreate->SetSkinName("");
	*pCreate->m_pFlags = 0;
}


void CGenericTarget::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 1.0f);
}


void CGenericTarget::Update()
{
	if(m_bRemove == true)
		g_pServerDE->RemoveObject(m_hObject);
	else
		g_pServerDE->SetNextUpdate(m_hObject, 1.0f);
}
