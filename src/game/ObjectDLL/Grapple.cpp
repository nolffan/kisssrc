// Grapple.cpp -- the things that a player can grapple.
//
// object.lto 0x100dbd60 to 0x100dc5d0.

#include "Grapple.h"
#include "BaseAI.h"
#include "ObjectCreate.h"
#include "PropReader.h"

#define USERFLAG2_GRAPPLE	0x90000000		// name ours
#define SFX_FLASH			0x45			// name ours


BEGIN_CLASS(grapple_t)
	ADD_BOOLPROP_FLAG(FlashObject, 1, 0)
END_CLASS_DEFAULT(grapple_t, CBaseClass, NULL, NULL)

BEGIN_CLASS(hookGrapple_t)
END_CLASS_DEFAULT(hookGrapple_t, grapple_t, NULL, NULL)

BEGIN_CLASS(ringGrapple_t)
END_CLASS_DEFAULT(ringGrapple_t, grapple_t, NULL, NULL)

BEGIN_CLASS(rootGrapple_t)
END_CLASS_DEFAULT(rootGrapple_t, grapple_t, NULL, NULL)


grapple_t::grapple_t(DBYTE nType) : CBaseClass(nType)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	grapple_t::~grapple_t   [0x100dbf30]
// ----------------------------------------------------------------------- //
grapple_t::~grapple_t()
{
}


void grapple_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	pCreate->SetFilename("models/decos/graphook.abc");
	pCreate->SetSkinName("skins/decos/graphook.dtx");
	*pCreate->m_pFlags = FLAG_VISIBLE;

	if(nType == (int)PRECREATE_WORLDFILE)
	{
		PropReader props;
		props.GetByte((DBYTE*)&m_bFlash, "FlashObject");
	}
}


void grapple_t::InitialUpdate(int nType)
{
	DVector vMin, vMax;

	g_pPhysicsLT->SetClipToFlags(m_hObject, 3);
	g_pServerDE->SetObjectUserFlags2(m_hObject, USERFLAG2_GRAPPLE);
	CBaseClass::InitialUpdate(nType);
	SetDimsToAnim(m_hObject, &vMin, &vMax);
	g_pPhysicsLT->SetClipFlags(m_hObject, 2);

	if(m_bFlash)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
		g_pServerDE->WriteToMessageByte(hWrite, SFX_FLASH);
		g_pServerDE->EndMessage(hWrite);
	}
}


void hookGrapple_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	grapple_t::PreCreate(pCreate, nType);
	pCreate->SetFilename("models/decos/graphook.abc");
	pCreate->SetSkinName("skins/decos/graphook.dtx");
}


void ringGrapple_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	grapple_t::PreCreate(pCreate, nType);
	pCreate->SetFilename("models/decos/grapring.abc");
	pCreate->SetSkinName("skins/decos/grapring.dtx");
}


void rootGrapple_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	grapple_t::PreCreate(pCreate, nType);
	pCreate->SetFilename("models/decos/graproot.abc");
	pCreate->SetSkinName("skins/decos/graproot.dtx");
}
