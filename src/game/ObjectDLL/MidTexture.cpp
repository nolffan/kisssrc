// MidTexture.cpp -- MidTexture, a brush with a texture that has holes.
//
// object.lto 0x10049270 to 0x10049410.

#include "MidTexture.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PropReader.h"
#include "StrCopy.h"


BEGIN_CLASS(MidTexture)
	ADD_BOOLPROP_FLAG(ShootThrough, 0, 0)
END_CLASS_DEFAULT_FLAGS(MidTexture, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


static bool		s_bShootThrough;		// 0x10153e20: PreCreate gives it to InitialUpdate


MidTexture::MidTexture(DBYTE nType) : CBaseClass(nType)
{
}


void MidTexture::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		pCreate->m_pStruct->m_ObjectType = OT_WORLDMODEL;
		*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_SOLID | FLAG_GOTHRUWORLD;
		pCreate->CopyFilename();

		PropReader prop;
		prop.GetByte((DBYTE*)&s_bShootThrough, "ShootThrough");
	}
}


inline DBYTE GetPriority(HOBJECT hObject)
{
	return g_pServerDE->GetBlockingPriority(hObject);
}


inline void SetPriority(HOBJECT hObject, DBYTE nPriority)
{
	g_pServerDE->SetBlockingPriority(hObject, nPriority);
}


void MidTexture::InitialUpdate(int nType)
{
	SetPriority(m_hObject, GetPriority(m_hObject) + 1);
	g_pPhysicsLT->SetClipToFlags(m_hObject, 0);
	if(s_bShootThrough == true)
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x3c);
	else
		g_pPhysicsLT->SetClipFlags(m_hObject, 1);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	SetUpdateOf(m_hObject, 0.0f);
}
