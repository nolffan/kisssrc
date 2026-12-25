// Debris.cpp -- CDebris, a brush that breaks into pieces.
//
// object.lto 0x10036fe0 to 0x10037fa0.

#include "Debris.h"
#include "CacheList.h"
#include "Damage.h"
#include "DebrisModels.h"
#include "IndexFile.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectGroup.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "../Shared/MsgIds.h"


BEGIN_CLASS(CDebris)
	ADD_BOOLPROP_FLAG(Visible, 0, 0)
	ADD_BOOLPROP_FLAG(Solid, 0, 0)
	ADD_BOOLPROP_FLAG(UseDims, 0, 0)
	ADD_STRINGPROP_FLAG(DestroySound, "", 0)
	ADD_LONGINTPROP_FLAG(MinDebris, 1, 0)
	ADD_LONGINTPROP_FLAG(MaxDebris, 5, 0)
	ADD_REALPROP_FLAG(MinVelocity, 250.0f, 0)
	ADD_REALPROP_FLAG(MaxVelocity, 750.0f, 0)
	ADD_REALPROP_FLAG(SpreadDist, 128.0f, PF_HIDDEN | 0x1000)
	ADD_REALPROP_FLAG(Spread, 90.0f, PF_FIELDOFVIEW)
	ADD_LONGINTPROP_FLAG(DebrisType, 0, 0)
	ADD_REALPROP_FLAG(MinScale, 0.5f, 0)
	ADD_REALPROP_FLAG(MaxScale, 1.5f, 0)
	ADD_STRINGPROP_FLAG(Texture, "", 0)
	ADD_LONGINTPROP_FLAG(Bouncing, 0, PF_GROUP1 | PF_GROUPOWNER)
	ADD_BOOLPROP_FLAG(Bounce, 1, PF_GROUP1)
	ADD_BOOLPROP_FLAG(BounceHigh, 0, PF_GROUP1)
	ADD_LONGINTPROP_FLAG(Trails, 0, PF_GROUP2 | PF_GROUPOWNER)
	ADD_BOOLPROP_FLAG(TrailSmoke, 0, PF_GROUP2)
	ADD_BOOLPROP_FLAG(TrailFire, 0, PF_GROUP2)
	ADD_LONGINTPROP_FLAG(DamageAttributes, 0, PF_GROUP3 | PF_GROUPOWNER)
	ADD_BOOLPROP_FLAG(CanDamage, 0, PF_GROUP3)
	ADD_REALPROP_FLAG(HitPoints, 1.0f, PF_GROUP3)
END_CLASS_DEFAULT_FLAGS(CDebris, CBaseClass, NULL, NULL, 0)


// The code of the special effect: a piece of debris.
#define SFX_DEBRIS				0x34			// name ours

#define USERFLAG_CANDAMAGE		0x80000000		// name ours


CDebris::CDebris() : CBaseClass(OT_WORLDMODEL)
{
	m_bSolid = false;
	m_bVisible = false;
	m_bCanDamage = false;
	m_fHitPoints = 1.0f;
}


CDebris::~CDebris()
{
	g_pObjectGroupMgr->RemoveObject(m_hObject);
}


void CDebris::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	pCreate->m_pStruct->m_ObjectType = OT_WORLDMODEL;
	strncpy(pCreate->m_pFilename, pCreate->m_pName, MAX_CS_FILENAME_LEN);
	pCreate->m_pFilename[MAX_CS_FILENAME_LEN] = 0;

	if(nType == 1 || nType == 2)
	{
		PropReader prop;
		char *pText;

		prop.GetByte((DBYTE*)&m_bVisible, "Visible");
		prop.GetByte((DBYTE*)&m_bSolid, "Solid");
		prop.GetByte((DBYTE*)&m_bCanDamage, "CanDamage");
		prop.GetFloat(&m_fHitPoints, "HitPoints");

		prop.GetString(&pText, "DestroySound");
		if(!pText || strlen(pText) > PATHNAME_LEN)
		{
			PrintAll("DestroySound for %s is too long or non-existent.", pCreate->m_pName);
			*pCreate->m_pFlags |= FLAG_SHADOW;
			return;
		}
		CopyPathOnly(m_DestroySound, pText);

		prop.GetString(&pText, "Texture");
		if(!pText || strlen(pText) > PATHNAME_LEN)
		{
			PrintAll("DestroySound for %s is too long or non-existent.", pCreate->m_pName);
			*pCreate->m_pFlags |= FLAG_SHADOW;
			return;
		}
		CopyPathOnly(m_Texture, pText);

		prop.GetLong(&m_nMinDebris, "MinDebris");
		prop.GetLong(&m_nMaxDebris, "MaxDebris");
		prop.GetFloat(&m_fMinVelocity, "MinVelocity");
		prop.GetFloat(&m_fMaxVelocity, "MaxVelocity");
		prop.GetFloat(&m_fSpread, "Spread");
		m_fSpread = DEG_TO_RAD(m_fSpread * 0.5f);

		long nDebrisType;
		prop.GetLong(&nDebrisType, "DebrisType");
		m_nType = nDebrisType;
		prop.GetFloat(&m_fMinScale, "MinScale");
		prop.GetFloat(&m_fMaxScale, "MaxScale");
		prop.GetRotation(&m_Rotation, "Rotation");
		ReadFlags();

		if(m_bVisible == true)
			*pCreate->m_pFlags |= FLAG_VISIBLE;
		if(m_bSolid == true)
			*pCreate->m_pFlags |= FLAG_SOLID;
		*pCreate->m_pFlags |= FLAG_GOTHRUWORLD | FLAG_BOXPHYSICS;
		if(m_bCanDamage == true)
			*pCreate->m_pFlags2 |= 0x8000000;
	}
}


void CDebris::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		if(m_bCanDamage == true)
			SetUserFlags(m_hObject, GetUserFlags(m_hObject) | USERFLAG_CANDAMAGE);

		CacheFiles();

		// The rotation is the direction of the pieces, not of the brush.
		Rotation rot;
		g_pServerDE->SetObjectRotation(m_hObject, &rot);
	}
}


DDWORD CDebris::ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead)
{
	if(messageID == MID_TRIGGER)
		Destroy();
	return CBaseClass::ObjectMessageFn(hSender, messageID, hRead);
}


void CDebris::Destroy()
{
	SoundInfo sound;
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	sound.Play3D(m_DestroySound, &vPos, 2, 2, 0);

	SetFlags(m_hObject, GetFlags(m_hObject) & ~(FLAG_VISIBLE | FLAG_SOLID));
	SetUserFlags(m_hObject, GetUserFlags(m_hObject) & ~USERFLAG_CANDAMAGE);
	SetFlags2(m_hObject, GetFlags2(m_hObject) & ~0x8000000);

	ThrowPieces();
	g_pServerDE->RemoveObject(m_hObject);
}


void CDebris::CacheFiles()
{
	g_CacheList.Add(FT_SOUND, m_DestroySound);
	g_CacheList.Add(FT_TEXTURE, m_Texture);
	g_DebrisModels.CacheModels(m_nType);
}


void CDebris::ThrowPieces()
{
	DVector vMin, vMax, vPos;
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	DVector vCorner, vSize;
	VEC_ADD(vCorner, vMin, vPos);
	VEC_SUB(vSize, vMax, vMin);

	// Retail does not use m_nMinDebris.
	int nPieces = RandomInt(0, m_nMaxDebris);
	for(int i=0; i < nPieces; i++)
	{
		DRotation rot;
		DVector vUp, vRight, vForward;
		RandomizeRotation(&m_Rotation, &rot, m_fSpread);
		g_pServerDE->GetRotationVectors(&rot, &vUp, &vRight, &vForward);

		float fScale = Random(m_fMinScale, m_fMaxScale);
		int nVelocity = (int)Random(m_fMinVelocity, m_fMaxVelocity);
		int nModel = 0;
		DVector vPiece;

		if(m_nFlags & DEBRISFLAG_MODEL)
		{
			char *pModel, *pSkin;
			g_DebrisModels.GetRandomModel(m_nType, &nModel, &pModel, &pSkin);

			DVector vScale;
			VEC_SET(vScale, fScale, fScale, fScale);

			// This object gives the dimensions of the model.
			ObjectCreate create;
			create.m_pStruct->m_ObjectType = OT_MODEL;
			create.SetFilename(pModel);
			create.SetSkinName(pSkin);
			*create.m_pFlags = 0;
			*create.m_pScale = vScale;
			CBaseClass *pObject = CBaseClass::Create(&create);

			DVector vPieceMin, vPieceMax;
			g_pServerDE->GetObjectDims(pObject->m_hObject, &vPieceMin, &vPieceMax);
			g_pServerDE->RemoveObject(pObject->m_hObject);

			DVector vRange, vStart;
			VEC_SUB(vRange, vSize, vPieceMax);
			VEC_ADD(vRange, vRange, vPieceMin);
			VEC_SUB(vStart, vCorner, vPieceMin);

			vPiece.x = Random(0.0f, vRange.x);
			vPiece.y = Random(0.0f, vRange.y);
			vPiece.z = Random(0.0f, vRange.z);
			VEC_ADD(vPiece, vPiece, vStart);
		}
		else
		{
			vPiece.x = Random(0.0f, vSize.x);
			vPiece.y = Random(0.0f, vSize.y);
			vPiece.z = Random(0.0f, vSize.z);
			VEC_ADD(vPiece, vPiece, vCorner);
		}

		ObjectMessage msg(0);
		msg.WriteByte(SFX_DEBRIS);
		msg.WriteByte(m_nType);
		msg.WriteByte(m_nFlags);
		msg.WriteCompPos(vPiece);
		msg.WriteCompVector(vForward);
		msg.WriteWord(nVelocity);
		msg.WriteFloat(fScale);
		if((m_nFlags & DEBRISFLAG_TEXTUREINDEX) && m_nTexture >= 0)
			msg.WriteByte(m_nTexture);
		else
			msg.WriteString(m_Texture);
		if(m_nFlags & DEBRISFLAG_MODEL)
			msg.WriteByte(nModel);
		msg.SendSFX(vPiece);
	}
}


void CDebris::ReadFlags()
{
	PropReader prop;
	DBYTE bVal;

	m_nFlags = 0;

	prop.GetByte(&bVal, "UseDims");
	if(bVal)
		m_nFlags |= DEBRISFLAG_MODEL;
	prop.GetByte(&bVal, "TrailSmoke");
	if(bVal)
		m_nFlags |= DEBRISFLAG_SMOKE;
	prop.GetByte(&bVal, "TrailFire");
	if(bVal)
		m_nFlags |= DEBRISFLAG_FIRE;
	prop.GetByte(&bVal, "Bounce");
	if(bVal)
		m_nFlags |= DEBRISFLAG_BOUNCE;
	prop.GetByte(&bVal, "BounceHi");
	if(bVal)
		m_nFlags |= DEBRISFLAG_BOUNCEHIGH;

	m_nTexture = g_pTextureIndices->Find(m_Texture);
	if(m_nTexture >= 0)
		m_nFlags |= DEBRISFLAG_TEXTUREINDEX;
}


void CDebris::Unknown20(DamageInfo *pDamage)
{
	if(m_bCanDamage)
	{
		m_fHitPoints -= pDamage->m_fDamage;
		if(m_fHitPoints <= 0.0f)
			Destroy();
	}
}


bool CDebris::Unknown22()
{
	return m_bCanDamage;
}


DBYTE CDebris::Unknown26()
{
	if(Unknown22() == true)
		return 6;
	return 255;
}


void CDebris::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageByte(hWrite, m_bVisible);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSolid);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCanDamage);
	SaveFloat(hWrite, m_fHitPoints);
	g_pServerDE->WriteToMessageString(hWrite, m_DestroySound);
	g_pServerDE->WriteToMessageString(hWrite, m_Texture);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nTexture);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMinDebris);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMaxDebris);
	SaveFloat(hWrite, m_fMaxVelocity);
	SaveFloat(hWrite, m_fMinVelocity);
	SaveFloat(hWrite, m_fSpread);
	g_pServerDE->WriteToMessageByte(hWrite, m_nType);
	SaveFloat(hWrite, m_fMinScale);
	SaveFloat(hWrite, m_fMaxScale);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_Rotation);
	g_pServerDE->WriteToMessageByte(hWrite, m_nFlags);
}


void CDebris::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_bVisible = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bSolid = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bCanDamage = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fHitPoints = g_pServerDE->ReadFromMessageFloat(hRead);
	strcpy(m_DestroySound, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_Texture, g_pServerDE->ReadFromMessageString(hRead));
	m_nTexture = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nMinDebris = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nMaxDebris = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fMaxVelocity = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMinVelocity = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpread = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nType = g_pServerDE->ReadFromMessageByte(hRead);
	m_fMinScale = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMaxScale = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageRotation(hRead, &m_Rotation);
	m_nFlags = g_pServerDE->ReadFromMessageByte(hRead);
	CacheFiles();
}
