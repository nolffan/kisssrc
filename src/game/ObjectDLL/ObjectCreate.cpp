// ObjectCreate.cpp -- the data of a new object.
//
// object.lto 0x100525d0 to 0x10052840. Not identical yet: retail calls
// ObjectCreateStruct::Clear (0x1000a480), but our compiler expands it. The
// cause is not known.

#include "ObjectCreate.h"

ObjectCreate	g_ObjectCreate;			// 0x101558f0: for the objects that one function makes many times


ObjectCreate::ObjectCreate()
{
	Attach(this);

	m_ObjectType = 0;
	*m_pFlags = 0;
	*m_pFlags2 = 0;
	*m_pUnknown04 = 1;
	m_pPos->x = m_pPos->y = m_pPos->z = 0.0f;
	m_pScale->x = 1.0f;
	m_pScale->y = 1.0f;
	m_pScale->z = 1.0f;
	*m_pContainerCode = 0;
	m_UserData = 0;
	m_NextUpdate = 0.001f;
	m_fDeactivationTime = 0.0f;
	SetFilename("");
	SetSkinName("");
	SetName("");
}


ObjectCreate::ObjectCreate(DBYTE nType)
{
	Attach(this);

	m_ObjectType = nType;
	*m_pFlags = 0;
	*m_pFlags2 = 0;
	*m_pUnknown04 = 1;
	m_pPos->x = m_pPos->y = m_pPos->z = 0.0f;
	m_pScale->x = 1.0f;
	m_pScale->y = 1.0f;
	m_pScale->z = 1.0f;
	*m_pContainerCode = 0;
	m_UserData = 0;
	m_NextUpdate = 0.001f;
	m_fDeactivationTime = 0.0f;
	SetFilename("");
	SetSkinName("");
	SetName("");
}


ObjectCreate::ObjectCreate(ObjectCreateStruct *pStruct)
{
	Attach(pStruct);
}
