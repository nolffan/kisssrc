// BaseClass.cpp -- CBaseClass.
//
// object.lto 0x100d3510 to 0x100d4100.

#include "BaseClass.h"
#include "ObjectCreate.h"
#include "ObjectGroup.h"
#include "PropReader.h"
#include "PickupItem.h"
#include "SafeRef.h"
#include "Rotation.h"
#include <math.h>



BEGIN_CLASS(CBaseClass)
	ADD_STRINGPROP(GroupName, "")
END_CLASS_DEFAULT_FLAGS(CBaseClass, BaseClass, NULL, NULL, CF_HIDDEN)


IMPLEMENT_GAMECLASS(CBaseClass)		// 0x100d3640, 0x100d36c0


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::CBaseClass   [0x100d3710]
// ----------------------------------------------------------------------- //

CBaseClass::CBaseClass(DBYTE nType) : BaseClass(nType)
{
	m_GroupName[0] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::~CBaseClass   [0x100d3750]
// ----------------------------------------------------------------------- //

CBaseClass::~CBaseClass()
{
	SafeRef::Replace(m_hObject, 0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::Unknown26   [0x100d37a0]
// ----------------------------------------------------------------------- //

DBYTE CBaseClass::Unknown26()
{
	DBYTE nRet = 0xff;

	pickupItem_t *pItem = pickupItem_t::FromHandle(m_hObject);
	if(pItem && pItem->m_pType)
	{
		if(pItem->m_pType->m_Flags & 2)
			nRet = 2;
		else
			nRet = 3;
	}
	else
	{
		CBaseClass *pObject = CBaseClass::FromHandle(m_hObject);
		if(pObject)
		{
			if(pObject->Unknown25() == true)
				nRet = 7;
			else if(pObject->Unknown23())
				nRet = 6;
		}
	}

	return nRet;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::Unknown27   [0x100d3800]
//
//	NOTE:		Retail tests the flag, but the two results are the same.
// ----------------------------------------------------------------------- //

DBYTE CBaseClass::Unknown27()
{
	DBYTE nRet = 0xff;

	pickupItem_t *pItem = pickupItem_t::FromHandle(m_hObject);
	if(pItem && pItem->m_pType)
		nRet = (pItem->m_pType->m_Flags & 2) ? pItem->m_pType->m_Unknown18 : pItem->m_pType->m_Unknown18;

	return nRet;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::SetClipFlags   [0x100d3830]
// ----------------------------------------------------------------------- //

DRESULT CBaseClass::SetClipFlags(D_WORD flags)
{
	return g_pPhysicsLT->SetClipFlags(m_hObject, flags);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::SetClipToFlags   [0x100d3850]
// ----------------------------------------------------------------------- //

DRESULT CBaseClass::SetClipToFlags(D_WORD flags)
{
	return g_pPhysicsLT->SetClipToFlags(m_hObject, flags);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::EngineMessageFn   [0x100d3870]
//
//	PURPOSE:	Calls the virtual function of the message.
// ----------------------------------------------------------------------- //

DDWORD CBaseClass::EngineMessageFn(DDWORD messageID, void *pData, DFLOAT fData)
{
	DDWORD dwRet = BaseClass::EngineMessageFn(messageID, pData, fData);

	switch(messageID)
	{
		case MID_PRECREATE:
		{
			int nType;

			if(fData == PRECREATE_NORMAL)
				nType = 0;
			else if(fData == PRECREATE_WORLDFILE)
				nType = 1;
			else if(fData == PRECREATE_STRINGPROP)
				nType = 2;
			else
				nType = 3;

			ObjectCreate create((ObjectCreateStruct*)pData);
			PreCreate(&create, nType);
			break;
		}

		case MID_INITIALUPDATE:
		{
			int nType;

			if(fData == INITIALUPDATE_NORMAL)
				nType = 0;
			else if(fData == INITIALUPDATE_WORLDFILE)
				nType = 1;
			else if(fData == INITIALUPDATE_STRINGPROP)
				nType = 2;
			else
				nType = 3;

			InitialUpdate(nType);
			break;
		}

		case MID_UPDATE:
			Update();
			break;

		case MID_TOUCHNOTIFY:
			TouchNotify((HOBJECT)pData, fData);
			break;

		case MID_LINKBROKEN:
			LinkBroken((HOBJECT)pData);
			break;

		case MID_MODELSTRINGKEY:
			ModelStringKey(pData);
			break;

		case MID_CRUSH:
			Crush((HOBJECT)pData);
			break;

		case MID_LOADOBJECT:
			LoadObject((HMESSAGEREAD)pData, (DDWORD)fData);
			break;

		case MID_SAVEOBJECT:
			SaveObject((HMESSAGEWRITE)pData, (DDWORD)fData);
			break;

		case MID_AFFECTPHYSICS:
			AffectPhysics(pData);
			break;

		case MID_PARENTATTACHMENTREMOVED:
			ParentAttachmentRemoved();
			break;

		case MID_GETFORCEUPDATEOBJECTS:
			GetForceUpdateObjects(pData);
			break;

		case 12:
			Unknown16();
			break;
	}

	return dwRet;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::ObjectMessageFn   [0x100d3b50]
// ----------------------------------------------------------------------- //

DDWORD CBaseClass::ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead)
{
	return BaseClass::ObjectMessageFn(hSender, messageID, hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::PreCreate   [0x100d3b70]
// ----------------------------------------------------------------------- //

void CBaseClass::PreCreate(ObjectCreate *pCreate, int nType)
{
	*pCreate->m_pUserData = (DDWORD)this;

	if(nType == 1)
	{
		PropReader prop;
		char *pName;

		prop.GetString(&pName, "GroupName");
		if(pName)
		{
			strncpy(m_GroupName, pName, GROUPNAME_LEN-1);
			m_GroupName[GROUPNAME_LEN-1] = 0;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::InitialUpdate   [0x100d3be0]
// ----------------------------------------------------------------------- //

void CBaseClass::InitialUpdate(int nType)
{
	if(m_GroupName[0])
		g_pObjectGroupMgr->AddObject(m_hObject, m_GroupName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::LoadObject   [0x100d3cc0]
// ----------------------------------------------------------------------- //

void CBaseClass::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	char *pName = g_pServerDE->ReadFromMessageString(hRead);
	if(pName)
	{
		strncpy(m_GroupName, pName, GROUPNAME_LEN-1);
		m_GroupName[GROUPNAME_LEN-1] = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::SaveObject   [0x100d3cf0]
// ----------------------------------------------------------------------- //

void CBaseClass::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageString(hWrite, m_GroupName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::Unknown6   [0x100d3d10]
// ----------------------------------------------------------------------- //

void CBaseClass::Unknown6(DDWORD p1, const ObjectRef &hObject, float fForce)
{
	TouchNotify(hObject, fForce);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseClass::SetGroup   [0x100d3f60]
// ----------------------------------------------------------------------- //

void CBaseClass::SetGroup(char *pName)
{
	if(!pName)
		return;

	if(m_GroupName[0])
		g_pObjectGroupMgr->RemoveObject(m_hObject);

	strncpy(m_GroupName, pName, GROUPNAME_LEN-1);
	m_GroupName[GROUPNAME_LEN-1] = 0;

	if(m_GroupName[0])
		g_pObjectGroupMgr->AddObject(m_hObject, m_GroupName);
}


void CBaseClass::TurnToPoint(DVector *pPoint, float fTime, float fRate)
{
	Rotation rRot;
	DVector vForward, vPos, vDir;

	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);

	if(vForward.y < -0.001f || vForward.y > 0.001f)
	{
		vForward.y = 0.0f;
		float fLen = vForward.x*vForward.x + vForward.z*vForward.z;
		if(fLen < 0.0001f)
			vForward.Init(0.0f, 0.0f, 1.0f);
		else
			vForward *= 1.0f / (float)sqrt(fLen);
	}

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	vDir.x = pPoint->x - vPos.x;
	vDir.y = 0.0f;
	vDir.z = pPoint->z - vPos.z;
	float fLen = vDir.x*vDir.x + vDir.z*vDir.z;
	if(fLen < 0.0001f)
		vDir.Init(0.0f, 0.0f, 1.0f);
	else
		vDir *= 1.0f / (float)sqrt(fLen);

	float fAngle = (float)acos(VEC_DOT(vForward, vDir));
	if(fAngle < 0.01f)
		return;

	float fMax = fTime * fRate;
	if(fMax > fAngle)
		fMax = fAngle;

	DVector vRight(vForward.z, 0.0f, -vForward.x);
	if(VEC_DOT(vRight, vDir) > 0.0f)
		rRot.RotateAroundAxis(&g_vUp, fMax);
	else
		rRot.RotateAroundAxis(&g_vDown, fMax);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);
}
