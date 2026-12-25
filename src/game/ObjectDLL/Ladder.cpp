// Ladder.cpp -- CLadder, a volume that a player can climb.
//
// object.lto 0x10032660 to 0x100329b0.

#include "Ladder.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "Rotation.h"


BEGIN_CLASS(CLadder)
	ADD_ROTATIONPROP_FLAG(LadderDir, 0)  // 0.0f 0.0f 0.0f
END_CLASS_DEFAULT_FLAGS(CLadder, CVolume, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CLadder)		// 0x10032790


CLadder::CLadder()
{
	m_nDir = 0;
	m_nGravity = 0;
	m_nFriction = 0;
	VEC_INIT(m_vCurrent);
	m_bHidden = false;
}


CLadder::~CLadder()
{
}


void CLadder::PreCreate(ObjectCreate *pCreate, int nType)
{
	CVolume::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_LADDER;

	if(nType == 1)
	{
		PropReader prop;
		Rotation rot;
		prop.GetRotation(&rot, "LadderDir");
		m_nDir = (DBYTE)(rot.GetYaw() * 40.5845108f);
		*pCreate->m_pFlags &= ~FLAG_VISIBLE;
	}
}


void CLadder::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CLadder::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CVolume::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_nDir);
}


void CLadder::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CVolume::LoadObject(hRead, dwParam);
	m_nDir = g_pServerDE->ReadFromMessageByte(hRead);
}
