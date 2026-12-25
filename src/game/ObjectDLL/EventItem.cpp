// EventItem.cpp -- the events of the items of the level.
//
// object.lto 0x100b6960 to 0x100b7330. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "CinematicPoint.h"
#include "PickupItem.h"
#include "Print.h"
#include "SaveLoad.h"
#include "Rotation.h"
#include "TextUtil.h"

// LevelEffectQuestBox.cpp
bool	ThrowItem(pickupItem_t *pItem, DVector *pPos, DVector *pVel);	// 0x10041380


class CCinematicEventItemSpawn : public CCinematicEvent
{
	public:

						CCinematicEventItemSpawn()	{}
						CCinematicEventItemSpawn(char *pName);

		virtual char*	GetName()	{return "CCinematicEventItemSpawn";}	// 0x100b6a80
		virtual void	Start();				// 0x100b6ae0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b6ba0

		FixedString<64>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventItemSpawn)
REGISTER_COMMAND(CCinematicEventItemSpawn, "item_spawn")
REGISTER_EVENT(CCinematicEventItemSpawn)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemSpawn::CCinematicEventItemSpawn   [0x100b6a90]
// ----------------------------------------------------------------------- //
CCinematicEventItemSpawn::CCinematicEventItemSpawn(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemSpawn::Start   [0x100b6ae0]
// ----------------------------------------------------------------------- //
void CCinematicEventItemSpawn::Start()
{
	pickupItem_t *pItem = FindPickupItem(m_Name);
	if(!pItem)
	{
		PrintAll("%s Item %s not found.", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pItem->Respawn();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventItemSpawn   [0x100b6b20]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventItemSpawn(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"item_spawn\"", pContext);

	return new CCinematicEventItemSpawn(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemSpawn::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventItemSpawn::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemSpawn::Load   [0x100b6ba0]
// ----------------------------------------------------------------------- //
void CCinematicEventItemSpawn::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventItemRemove : public CCinematicEvent
{
	public:

						CCinematicEventItemRemove()	{}
						CCinematicEventItemRemove(char *pName);

		virtual char*	GetName()	{return "CCinematicEventItemRemove";}	// 0x100b6d00
		virtual void	Start();				// 0x100b6d60
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b6ba0

		FixedString<64>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventItemRemove)
REGISTER_COMMAND(CCinematicEventItemRemove, "item_remove")
REGISTER_EVENT(CCinematicEventItemRemove)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemRemove::CCinematicEventItemRemove   [0x100b6d10]
// ----------------------------------------------------------------------- //
CCinematicEventItemRemove::CCinematicEventItemRemove(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemRemove::Start   [0x100b6d60]
// ----------------------------------------------------------------------- //
void CCinematicEventItemRemove::Start()
{
	pickupItem_t *pItem = FindPickupItem(m_Name);
	if(!pItem)
	{
		PrintAll("%s Item %s not found.", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pItem->Remove(false);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventItemRemove   [0x100b6da0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventItemRemove(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"item_remove\"", pContext);

	return new CCinematicEventItemRemove(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemRemove::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventItemRemove::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemRemove::Load   [0x100b6ba0]
// ----------------------------------------------------------------------- //
void CCinematicEventItemRemove::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventItemThrow : public CCinematicEvent
{
	public:

						CCinematicEventItemThrow()	{}
						CCinematicEventItemThrow(char *pName, float fSpeed, char *pPath, int nPoint);

		virtual char*	GetName()	{return "CCinematicEventItemThrow";}	// 0x100b6f50
		virtual void	Start();				// 0x100b7030
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b7210
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b7280

		FixedString<64>		m_Name;		// +0x108
		float		m_fSpeed;		// +0x148
		FixedString<32>		m_Path;		// +0x14c
		int		m_nPoint;		// +0x16c
};

DECLARE_EVENT(CCinematicEventItemThrow)
REGISTER_COMMAND(CCinematicEventItemThrow, "item_throw")
REGISTER_EVENT(CCinematicEventItemThrow)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemThrow::CCinematicEventItemThrow   [0x100b6f60]
// ----------------------------------------------------------------------- //
CCinematicEventItemThrow::CCinematicEventItemThrow(char *pName, float fSpeed, char *pPath, int nPoint)
{
	if(fSpeed < 10.0f)
		fSpeed = 10.0f;
	else if(fSpeed > 10000.0f)
		fSpeed = 10000.0f;
	m_Name.Set(pName);
	m_fSpeed = fSpeed;
	m_Path.Set(pPath);
	m_nPoint = nPoint;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemThrow::Start   [0x100b7030]
// ----------------------------------------------------------------------- //
void CCinematicEventItemThrow::Start()
{
	CCinematicPoint *pPoint = FindCinematicPoint(m_Path, m_nPoint);
	if(!pPoint)
	{
		PrintAll("%s Could not find point: (\"%s\", %d)", m_Context.m_Text, m_Path.m_Text, m_nPoint);
		return;
	}

	pickupItem_t *pItem = FindPickupItem(m_Name);
	if(!pItem)
	{
		PrintAll("%s Could not find item with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}

	DVector vPos = *pPoint->GetPos();
	DRotation rRot = *pPoint->GetRotation();
	DVector vVel;
	((Rotation*)&rRot)->GetForward(&vVel);
	vVel *= m_fSpeed;
	ThrowItem(pItem, &vPos, &vVel);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventItemThrow   [0x100b7140]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventItemThrow(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 4)
	{
		PrintAll("%s Wrong number of arguments to command \"item_throw\"", pContext);
		return 0;
	}

	float fSpeed;
	if(!ParseFloat(ppArgs[1], &fSpeed))
	{
		PrintAll("%s Invalid velocity parameter", pContext);
		return 0;
	}

	int nPoint;
	if(!ParseInt(ppArgs[3], &nPoint))
	{
		PrintAll("%s Invalid point number.", pContext);
		return 0;
	}

	return new CCinematicEventItemThrow(ppArgs[0], fSpeed, ppArgs[2], nPoint);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemThrow::Save   [0x100b7210]
// ----------------------------------------------------------------------- //
void CCinematicEventItemThrow::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	SaveFloat(hWrite, m_fSpeed);
	g_pServerDE->WriteToMessageString(hWrite, m_Path);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventItemThrow::Load   [0x100b7280]
// ----------------------------------------------------------------------- //
void CCinematicEventItemThrow::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Path.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
}
