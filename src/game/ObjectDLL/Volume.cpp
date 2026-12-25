// Volume.cpp -- CVolume, a volume that changes the movement of the objects in it.
//
// object.lto 0x100338e0 to 0x100365d0.

#include <math.h>
#include "Volume.h"
#include "BaseMonster.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "PolyGrid.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "SaveLoad.h"


BEGIN_CLASS(CVolume)
	ADD_BOOLPROP_FLAG(Hidden, 0, 0)
	ADD_BOOLPROP_FLAG(HasCurrent, 0, 0)
	ADD_ROTATIONPROP_FLAG(CurrentDir, 0)  // 0.0f 0.0f 0.0f
	ADD_BOOLPROP_FLAG(ShowSurface, 0, 0)
	ADD_BOOLPROP_FLAG(Moveable, 0, 0)
	ADD_STRINGPROP_FLAG(SpriteSurfaceName, "", 0)
	ADD_REALPROP_FLAG(XScaleMin, 1.0f, 0)
	ADD_REALPROP_FLAG(XScaleMax, 1.25f, 0)
	ADD_REALPROP_FLAG(YScaleMin, 1.0f, 0)
	ADD_REALPROP_FLAG(YScaleMax, 1.25f, 0)
	ADD_REALPROP_FLAG(XScaleDuration, 60.0f, 0)
	ADD_REALPROP_FLAG(YScaleDuration, 60.0f, 0)
	ADD_REALPROP_FLAG(SurfaceHeight, 5.0f, 0)
	ADD_COLORPROP_FLAG(TroughColor, 255.0f, 255.0f, 255.0f, 0)
	ADD_COLORPROP_FLAG(CrestColor, 255.0f, 255.0f, 255.0f, 0)
	ADD_REALPROP_FLAG(SurfaceAlpha, 0.7f, 0)
	ADD_LONGINTPROP_FLAG(NumSurfacePolies, 160, 0)
	ADD_VECTORPROP_VAL_FLAG(OpenPosition, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(OpenTime, 1.0f, 0)
	ADD_REALPROP_FLAG(CloseTime, 1.0f, 0)
	ADD_BOOLPROP_FLAG(Accelerative, 0, 0)
END_CLASS_DEFAULT_FLAGS(CVolume, CBaseClass, NULL, NULL, 0)


static NamedList<CVolume>	s_List(32);		// 0x10151c28: the volumes that can move
static D_WORD				s_nNextID;		// 0x10151f58


IMPLEMENT_GAMECLASS(CVolume)		// 0x10033fb0


static void AddToList(CVolume *pVolume)		// 0x10034070
{
	s_List.Add(pVolume);
}


inline bool CompareName(char *pName, CVolume *pVolume)		// 0x100365a0
{
	if(pName && pVolume)
		return stricmp(pName, pVolume->GetName()) == 0;
	return false;
}


CVolume* CVolume::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()						// 0x10034100
{
	s_List.Clear();
}


static ResetFunction	s_Reset(ClearList);		// 0x10151c20


CVolume::CVolume() : m_Touches(16)
{
	m_fDamage = 0.0f;
	m_fDamageLow = 0.5f;
	m_fDamageHigh = 1.5f;
	m_fDamageInterval = 0.5f;
	m_fExpireTime = 0.1f;
	m_fXScaleMin = 1.0f;
	m_fXScaleMax = 1.0f;
	m_fYScaleMin = 1.1f;
	m_fYScaleMax = 1.1f;
	m_fXScaleDuration = 10.0f;
	m_fYScaleDuration = 10.0f;
	m_nFriction = 2;
	m_nGravity = 3;
	VEC_INIT(m_vCurrent);
	m_bHidden = false;
	m_bShowSurface = false;
	m_bMoveable = false;
	m_hSurface = 0;
	VEC_INIT(m_vLastPos);
	m_nSurfacePolies = 160;
	m_fSurfaceAlpha = 0.7f;
	m_SurfaceSprite[0] = 0;
	VEC_SET(m_vTroughColor, 0.0f, 0.0f, 64.0f);
	VEC_SET(m_vCrestColor, 128.0f, 128.0f, 255.0f);
	m_nID = s_nNextID;
	s_nNextID++;
	m_pSound = 0;
	m_nState = VOLUME_CLOSED;
	m_bAccelerative = false;
	VEC_INIT(m_vOpenPos);
}


CVolume::~CVolume()
{
	if(m_pSound)
	{
		delete m_pSound;
		m_pSound = 0;
	}

	if(m_bMoveable == 1)
		ClearList();
}


void CVolume::PreCreate(ObjectCreate *pCreate, int nType)
{
	*pCreate->m_pContainerCode = CC_WATER;
	pCreate->m_pStruct->m_ObjectType = OT_CONTAINER;
	strncpy(pCreate->m_pFilename, pCreate->m_pName, MAX_CS_FILENAME_LEN);
	pCreate->m_pFilename[MAX_CS_FILENAME_LEN] = 0;
	pCreate->SetSkinName("");

	if(nType == 1)
	{
		PropReader prop;
		DRotation rot;
		DVector vUp, vRight;
		bool bHasCurrent;
		char *pName;
		char *pProfile;

		*pCreate->m_pFlags |= FLAG_GOTHRUWORLD | FLAG_TOUCH_NOTIFY | FLAG_FULLPOSITIONRES | FLAG_FORCECLIENTUPDATE;

		prop.GetByte(&m_bHidden, "Hidden");
		prop.GetByte((DBYTE*)&bHasCurrent, "HasCurrent");
		prop.GetRotation(&rot, "CurrentDir");
		if(bHasCurrent == true)
			g_pServerDE->GetRotationVectors(&rot, &vUp, &vRight, &m_vCurrent);
		else
		{
			VEC_INIT(m_vCurrent);
		}

		prop.GetByte(&m_bShowSurface, "ShowSurface");
		prop.GetByte(&m_bMoveable, "Moveable");

		prop.GetString(&pName, "SpriteSurfaceName");
		if(pName && pName[0] && pName[0] != ' ')
			CopyPath(m_SurfaceSprite, pName);

		prop.GetFloat(&m_fXScaleMin, "XScaleMin");
		prop.GetFloat(&m_fYScaleMin, "YScaleMin");
		prop.GetFloat(&m_fXScaleMax, "XScaleMax");
		prop.GetFloat(&m_fYScaleMax, "YScaleMax");
		prop.GetFloat(&m_fXScaleDuration, "XScaleDuration");
		prop.GetFloat(&m_fYScaleDuration, "YScaleDuration");
		prop.GetFloat(&m_fSurfaceHeight, "SurfaceHeight");
		prop.GetVector(&m_vTroughColor, "TroughColor");
		prop.GetVector(&m_vCrestColor, "CrestColor");
		prop.GetFloat(&m_fSurfaceAlpha, "SurfaceAlpha");
		prop.GetLong(&m_nSurfacePolies, "NumSurfacePolies");
		prop.GetVector(&m_vPos, "Pos");
		prop.GetVector(&m_vOpenPos, "OpenPosition");
		prop.GetFloat(&m_fOpenTime, "OpenTime");
		prop.GetFloat(&m_fCloseTime, "CloseTime");

		prop.GetString(&pName, "Name");
		if(pName)
			CopyName(m_Name, pName);
		else
			PrintAll("Volume has no name!");

		prop.GetString(&pProfile, "SoundProfile");
		if(pProfile)
		{
			m_pSound = CreateSoundState(m_hObject, pProfile);
			if(!m_pSound)
				PrintAll("Could not find sound profile \"%s\" for volume \"%s\"", pProfile, m_Name);
			else
				CacheSoundProfile(pProfile);
		}

		prop.GetByte(&m_bAccelerative, "Accelerative");

		if(!m_bShowSurface)
			*pCreate->m_pFlags |= FLAG_VISIBLE;
	}
}


void CVolume::InitialUpdate(int nType)
{
	if(m_bMoveable == 1)
		AddToList(this);

	if(nType == 3)
		return;

	g_pPhysicsLT->SetClipToFlags(m_hObject, 0);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0x800);

	DDWORD dwFlags = g_pServerDE->GetObjectUserFlags(m_hObject);
	if(!m_bHidden)
		dwFlags |= 2;
	g_pServerDE->SetObjectUserFlags(m_hObject, dwFlags);

	if(m_fDamage != 0.0f)
		SetNextUpdate(m_fDamageInterval);

	if(m_bShowSurface == 1)
		CreateSurface();
	else
	{
		dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
		g_pServerDE->SetObjectFlags(m_hObject, dwFlags | FLAG_VISIBLE);
		g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, m_fSurfaceAlpha);
	}

	if(m_bMoveable == 1)
	{
		g_pServerDE->GetObjectPos(m_hObject, &m_vLastPos);
		SetNextUpdate(0.001f);
	}

	m_fNextTime = Random(0.5f, 2.0f) + g_pServerDE->GetTime();

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	DVector vDiff;
	VEC_SUB(vDiff, vPos, m_vPos);
	VEC_ADD(m_vOpenPos, m_vOpenPos, vDiff);
	VEC_ADD(m_vPos, m_vPos, vDiff);
	VEC_SUB(m_vMove, m_vOpenPos, m_vPos);
	m_fMoveDist = VEC_MAGSQR(m_vMove);
	if(m_fMoveDist > 0.001f)
		m_fMoveDist = (float)sqrt(m_fMoveDist);
	else
	{
		m_fMoveDist = 0.0f;
		m_vMove = g_vZero;
	}

	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vPos, 0);
}


void CVolume::Update()
{
	float fTime = g_pServerDE->GetTime();

	if(!m_bMoveable && m_hSurface)
	{
		if(m_fDamage != 0.0f)
		{
			m_Touches.Purge(fTime, m_fExpireTime, false);
			SetNextUpdate(m_fDamageInterval);
		}
		return;
	}

	if(fTime >= m_fNextTime)
	{
		m_fNextTime = fTime + m_fDamageInterval;
		m_Touches.Purge(fTime, m_fExpireTime, false);
	}

	Move();

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	if(vPos.x != m_vLastPos.x || vPos.y != m_vLastPos.y || vPos.z != m_vLastPos.z)
	{
		m_vLastPos = vPos;

		if(m_hSurface)
		{
			DVector vMin, vMax, vSurface;
			g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
			VEC_SET(vSurface, vPos.x, vMax.y - m_fSurfaceHeight * 0.5f + vPos.y, vPos.z);
			g_pServerDE->SetObjectPos(m_hSurface, &vSurface);
		}
	}

	SetNextUpdate(0.001f);
}


void CVolume::TouchObject(ContainerPhysics *pPhysics, float fTime)
{
	HOBJECT hObject = pPhysics->m_hObject;
	CBaseAI *pAI = CBaseAI::FromHandle(hObject);
	hObject = pPhysics->m_hObject;
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject);
	if(!pAI && !pPlayer)
		return;

	hObject = pPhysics->m_hObject;
	CBaseClass *pObject = CBaseClass::FromHandle(hObject);
	if(!pObject || pObject->Unknown24() == true || !pObject->Unknown22())
		return;

	TouchItem *pTouch = m_Touches.Find(pPhysics->m_hObject);
	if(!pTouch)
	{
		m_Touches.Add(pPhysics->m_hObject, fTime, m_fExpireTime);
		return;
	}

	if(fTime - pTouch->m_fFirstTime >= m_fDamageInterval)
	{
		float fDamage = RandomSpread(m_fDamage, m_fDamageLow, m_fDamageHigh);

		DVector vPos;
		g_pServerDE->GetObjectPos(pPhysics->m_hObject, &vPos);

		DamageInfo info;
		info.m_fDamage = fDamage;
		info.m_vDir = g_vZero;
		info.m_vPos = vPos;
		info.m_hInflictor = m_hObject;
		info.m_hAttacker = m_hObject;
		info.m_nType = 0x10;
		info.m_Unknown28 = 2;
		info.m_bKillInvulnerable = false;
		info.m_Unknown30 = 0;
		pObject->Unknown20(&info);

		pTouch->m_fFirstTime = fTime;
	}

	pTouch->m_fLastTime = fTime;
}


void CVolume::AffectPhysics(void *pData)
{
	ContainerPhysics *pPhysics = (ContainerPhysics*)pData;
	if(!pPhysics->m_hObject)
		return;

	float fTime = g_pServerDE->GetTime();
	float fFrameTime = g_pServerDE->GetFrameTime();

	HOBJECT hObject = pPhysics->m_hObject;
	if(!CPlayerObj::FromHandle(hObject))
	{
		hObject = pPhysics->m_hObject;
		if(!CBaseMonster::FromHandle(hObject))
		{
			float fFriction = g_VolumeFriction[m_nFriction];
			if(fFriction > 0.0f)
			{
				fFriction = 1.0f - fFriction * 0.25f;
				pPhysics->m_Velocity *= fFriction;
				pPhysics->m_Acceleration *= fFriction;
			}

			DVector vVel;
			DVector vMove;
			VEC_MULSCALAR(vMove, m_vCurrent, fFrameTime);
			g_pServerDE->GetVelocity(pPhysics->m_hObject, &vVel);
			VEC_ADD(vVel, vVel, vMove);
			g_pServerDE->SetVelocity(pPhysics->m_hObject, &vVel);

			ApplyGravity(pPhysics);
		}
	}

	if(m_fDamage != 0.0f)
		TouchObject(pPhysics, fTime);
}


void CVolume::ApplyGravity(ContainerPhysics *pPhysics)
{
	if(pPhysics->m_Flags & FLAG_GRAVITY)
	{
		pPhysics->m_Flags &= ~FLAG_GRAVITY;
		pPhysics->m_Acceleration.y += g_VolumeGravity[m_nGravity];
	}
}


void CVolume::CreateSurface()
{
	DVector vMin, vMax, vPos;
	DRotation rot;

	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectRotation(m_hObject, &rot);

	ObjectCreateStruct theStruct;
	theStruct.m_Pos = vPos;
	theStruct.m_Rotation = rot;

	HCLASS hClass = g_pServerDE->GetClass("PolyGrid");
	if(!hClass)
		return;

	PolyGrid *pGrid = (PolyGrid*)g_pServerDE->CreateObject(hClass, &theStruct);
	if(!pGrid)
		return;

	m_hSurface = pGrid->m_hObject;
	if(m_hSurface)
	{
		DVector vVolMin, vVolMax, vSurface;
		g_pServerDE->GetObjectDims(m_hObject, &vVolMin, &vVolMax);
		VEC_SET(vSurface, vPos.x, vVolMax.y - m_fSurfaceHeight * 0.5f + vPos.y, vPos.z);
		g_pServerDE->SetObjectPos(m_hSurface, &vSurface);
	}

	vMin.x -= 16.0f;
	vMin.y = -m_fSurfaceHeight;
	vMin.z -= 16.0f;
	vMax.x += 16.0f;
	vMax.y = m_fSurfaceHeight;
	vMax.z += 16.0f;

	float fXPan = m_vCurrent.x * 0.01f + 1.0f;
	float fYPan = m_vCurrent.y * 0.01f + 1.0f;

	if(!m_bHidden)
		g_pServerDE->SetObjectUserFlags(m_hSurface, 2);

	pGrid->Setup(&vMin, &vMax, &m_vTroughColor, &m_vCrestColor, m_SurfaceSprite,
		m_fXScaleMin, m_fXScaleMax, m_fYScaleMin, m_fYScaleMax, m_fXScaleDuration, m_fYScaleDuration,
		fXPan, fYPan, m_fSurfaceAlpha, m_nSurfacePolies);
}


void CVolume::StartOpen()
{
	StartSound();

	float fSpeed = 1.0f / m_fOpenTime;
	m_nState = VOLUME_OPENING;
	m_fMoveTime = 0.0f;
	DVector vVel;
	VEC_MULSCALAR(vVel, m_vMove, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
}


void CVolume::EndOpen()
{
	EndSound();
	m_nState = VOLUME_OPEN;
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vOpenPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


void CVolume::StartClose()
{
	StartSound();

	float fSpeed = -1.0f / m_fCloseTime;
	m_nState = VOLUME_CLOSING;
	m_fMoveTime = 0.0f;
	DVector vVel;
	VEC_MULSCALAR(vVel, m_vMove, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
}


void CVolume::EndClose()
{
	EndSound();
	m_nState = VOLUME_CLOSED;
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


void CVolume::Reverse()
{
	if(m_nState == VOLUME_CLOSING)
	{
		m_nState = VOLUME_OPENING;
		m_fMoveTime = (1.0f - m_fMoveTime / m_fCloseTime) * m_fOpenTime;
	}
	else if(m_nState == VOLUME_OPENING)
	{
		m_nState = VOLUME_CLOSING;
		m_fMoveTime = (1.0f - m_fMoveTime / m_fOpenTime) * m_fCloseTime;
	}
}


void CVolume::SetClosed()
{
	if(m_pSound)
		m_pSound->Off();

	m_nState = VOLUME_CLOSED;
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


void CVolume::SetOpen()
{
	if(m_pSound)
		m_pSound->Off();

	m_nState = VOLUME_OPEN;
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vOpenPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


void CVolume::SetState(int nState)
{
	if(nState == m_nState)
		return;

	if(m_nState == VOLUME_CLOSED)
	{
		if(nState == VOLUME_OPENING)
			StartOpen();
		else if(nState == VOLUME_OPEN)
			SetOpen();
	}
	else if(m_nState == VOLUME_OPENING)
	{
		if(nState == VOLUME_OPEN)
			EndOpen();
		else if(nState == VOLUME_CLOSING)
			Reverse();
		else if(nState == VOLUME_CLOSED)
			SetClosed();
	}
	else if(m_nState == VOLUME_OPEN)
	{
		if(nState == VOLUME_CLOSING)
			StartClose();
		else if(nState == VOLUME_CLOSED)
			SetClosed();
	}
	else if(m_nState == VOLUME_CLOSING)
	{
		if(nState == VOLUME_CLOSED)
			EndClose();
		else if(nState == VOLUME_OPENING)
			Reverse();
		else if(nState == VOLUME_OPEN)
			SetOpen();
	}
}


void CVolume::StartSound()
{
	if(m_pSound)
		m_pSound->Start();
}


void CVolume::EndSound()
{
	if(m_pSound)
		m_pSound->End();
}


float CVolume::GetFraction(float fDuration, float fTime, DBOOL bAccelerative)
{
	float fFraction = fTime / fDuration;
	if(bAccelerative == true)
		fFraction = ((float)sin(fFraction * 3.14159274f + 4.71238899f) + 1.0f) * 0.5f;
	return fFraction;
}


void CVolume::Move()
{
	float fTime = g_pServerDE->GetFrameTime();

	if(m_nState == VOLUME_CLOSED || m_nState == VOLUME_OPEN)
		return;

	fTime += m_fMoveTime;
	m_fMoveTime = fTime;

	if(m_nState == VOLUME_OPENING)
	{
		float fDuration = m_fOpenTime;
		if(fTime >= fDuration)
		{
			SetState(VOLUME_OPEN);
			return;
		}

		float fFraction = GetFraction(fDuration, fTime, m_bAccelerative);
		DVector vPos;
		VEC_MULSCALAR(vPos, m_vMove, fFraction);
		VEC_ADD(vPos, vPos, m_vPos);
		g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);
	}
	else if(m_nState == VOLUME_CLOSING)
	{
		float fDuration = m_fCloseTime;
		if(fTime >= fDuration)
		{
			SetState(VOLUME_CLOSED);
			return;
		}

		float fFraction = 1.0f - GetFraction(fDuration, fTime, m_bAccelerative);
		DVector vPos;
		VEC_MULSCALAR(vPos, m_vMove, fFraction);
		VEC_ADD(vPos, vPos, m_vPos);
		g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);
	}
}


void CVolume::Open()
{
	if(m_bMoveable == 1)
		SetState(VOLUME_OPENING);
}


void CVolume::Close()
{
	if(m_bMoveable == 1)
		SetState(VOLUME_CLOSING);
}


char* CVolume::GetName()
{
	return m_Name;
}


void CVolume::SetOpenTime(float fTime)
{
	if(m_nState == VOLUME_OPENING)
		m_fMoveTime = fTime / m_fOpenTime * m_fMoveTime;
	m_fOpenTime = fTime;
}


void CVolume::SetCloseTime(float fTime)
{
	if(m_nState == VOLUME_CLOSING)
		m_fMoveTime = fTime / m_fCloseTime * m_fMoveTime;
	m_fCloseTime = fTime;
}


void CVolume::ForceClosed()
{
	SetClosed();
}


void CVolume::ForceOpen()
{
	SetOpen();
}


void CVolume::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nID);
	SaveFloat(hWrite, m_fDamageInterval);
	SaveFloat(hWrite, m_fNextTime);
	SaveFloat(hWrite, m_fExpireTime);
	SaveFloat(hWrite, m_fDamage);
	SaveFloat(hWrite, m_fDamageLow);
	SaveFloat(hWrite, m_fDamageHigh);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nFriction);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nGravity);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vCurrent);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShowSurface);
	g_pServerDE->WriteToMessageByte(hWrite, m_bHidden);
	g_pServerDE->WriteToMessageByte(hWrite, m_bMoveable);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vLastPos);
	SaveFloat(hWrite, m_fXScaleMin);
	SaveFloat(hWrite, m_fXScaleMax);
	SaveFloat(hWrite, m_fYScaleMin);
	SaveFloat(hWrite, m_fYScaleMax);
	SaveFloat(hWrite, m_fXScaleDuration);
	SaveFloat(hWrite, m_fYScaleDuration);
	SaveFloat(hWrite, m_fSurfaceHeight);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vTroughColor);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vCrestColor);
	SaveFloat(hWrite, m_fSurfaceAlpha);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nSurfacePolies);
	g_pServerDE->WriteToMessageString(hWrite, m_SurfaceSprite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	m_Touches.Save(hWrite, 0);
	if(m_pSound)
	{
		g_pServerDE->WriteToMessageByte(hWrite, 1);
		m_pSound->Save(hWrite);
	}
	else
		g_pServerDE->WriteToMessageByte(hWrite, 0);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hSurface);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vOpenPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMove);
	SaveFloat(hWrite, m_fMoveDist);
	SaveFloat(hWrite, m_fOpenTime);
	SaveFloat(hWrite, m_fCloseTime);
	SaveFloat(hWrite, m_fMoveTime);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nState);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAccelerative);
}


void CVolume::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_nID = (D_WORD)g_pServerDE->ReadFromMessageDWord(hRead);
	m_fDamageInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fExpireTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDamageLow = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDamageHigh = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nFriction = g_pServerDE->ReadFromMessageByte(hRead);
	m_nGravity = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vCurrent);
	m_bShowSurface = g_pServerDE->ReadFromMessageByte(hRead);
	m_bHidden = g_pServerDE->ReadFromMessageByte(hRead);
	m_bMoveable = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vLastPos);
	m_fXScaleMin = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fXScaleMax = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYScaleMin = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYScaleMax = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fXScaleDuration = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYScaleDuration = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSurfaceHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vTroughColor);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vCrestColor);
	m_fSurfaceAlpha = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nSurfacePolies = g_pServerDE->ReadFromMessageDWord(hRead);
	CopyName(m_SurfaceSprite, g_pServerDE->ReadFromMessageString(hRead));
	CopyName(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	m_Touches.Load(hRead, 0);
	if(g_pServerDE->ReadFromMessageByte(hRead) == 1 && m_pSound)
		m_pSound->Load(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hSurface);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vOpenPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vMove);
	m_fMoveDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fOpenTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fCloseTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMoveTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nState = g_pServerDE->ReadFromMessageByte(hRead);
	m_bAccelerative = g_pServerDE->ReadFromMessageByte(hRead);

	if(m_bMoveable == 1)
		AddToList(this);
}


void TouchItem::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hObject.m_hObject);
	SaveFloat(hWrite, m_fFirstTime);
	SaveFloat(hWrite, m_fLastTime);
}


void TouchItem::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hObject.Set(hObject);
	m_fFirstTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLastTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


void TouchPool::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	TouchItem *pPrev = 0;
	TouchItem *pItem = m_pHead;
	while(pItem)
	{
		TouchItem *pNext = pItem->m_pNext;
		if(!pItem->m_hObject.m_hObject)
		{
			if(pPrev)
				pPrev->m_pNext = pNext;
			else
				m_pHead = pNext;
			Release(pItem);
		}
		else
			pPrev = pItem;
		pItem = pNext;
	}

	g_pServerDE->WriteToMessageDWord(hWrite, GetCount());

	for(pItem = m_pHead; pItem; pItem = pItem->m_pNext)
	{
		if(pItem->m_hObject.m_hObject)
			pItem->Save(hWrite, 0);
	}

	GetCount();
}


void TouchPool::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	int nCount = g_pServerDE->ReadFromMessageDWord(hRead);
	for(int i=0; i < nCount; i++)
	{
		TouchItem *pItem = Add(0, 0.0f, 0.0f);
		if(pItem)
			pItem->Load(hRead, 0);
	}
}
