// FatGub.cpp -- CFatGub, the drop that CFatLady throws, and its box CGubBox.
//
// object.lto 0x1007da40 to 0x10080090.

#include <math.h>
#include "FatGub.h"
#include "FatLady.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"

#define GUB_MAXDIST		1024.0f
#define GUB_TIMESCALE	1.25f

extern DVector	g_vUp;						// 0x1016de48
extern DVector	g_vAxisZ;					// 0x1016de18

BEGIN_CLASS(CFatGub)
END_CLASS_DEFAULT(CFatGub, CBaseClass, NULL, NULL)

BEGIN_CLASS(CGubBox)
END_CLASS_DEFAULT(CGubBox, CBaseClass, NULL, NULL)

static char		s_GubModel[] = "models/creatures/fatgub.abc";
static char		s_GubSkin[] = "skins/creatures/fatgub.dtx";
static char		s_GubNode[] = "Root";
static float	s_fGubHealth = 15.0f;
static float	s_fGubDamage = 5.0f;		// 0x10135d90
static float	s_fGubWait = 0.25f;			// 0x10135d94
static char		*s_pGubSounds[] =
{
	"sounds/monsters/gasbag/gasbagacidhit1.wav",
	"sounds/monsters/gasbag/gasbagacidhit2.wav",
	"sounds/monsters/gasbag/gasbagacidhit3.wav"
};

IMPLEMENT_GAMECLASS(CFatGub)
IMPLEMENT_GAMECLASS(CGubBox)


CFatGub::CFatGub(DBYTE nType) : CBaseClass(nType)
{
	m_fScaleFly = 0.25f;
	m_fScaleLand = 0.4f;
	VEC_SET(m_vSize, 2.0f, 2.0f, 2.0f);
	SetScaleAxis(g_vUp);
	m_nState = GUB_FLY;
	m_fAngle0 = 0.0f;
	m_fAngle1 = MATH_PI;
	m_fAngleSpeed = 4.0f * MATH_PI;
	m_fLandEnd = 0.0f;
	VEC_MULSCALAR(m_vScale0, m_vScale0, m_fScaleFly);
	VEC_MULSCALAR(m_vScale1, m_vScale1, m_fScaleFly);
	VEC_MULSCALAR(m_vScale2, m_vScale2, m_fScaleFly);
	m_fNextLand = 0.0f;
	m_Unknown5c = 800.0f;
	m_hAttachment = 0;
	m_fDamage = s_fGubDamage;
	m_nJumps = 0;
	m_fHealth = s_fGubHealth;
	m_bSplash = false;
	m_bLoaded = false;
	m_bLoadAttach = false;
}


CFatGub::~CFatGub()
{
	Detach();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::Detach   [0x1007e1c0]
//
//	PURPOSE:	Removes the box and the attachment.
// ----------------------------------------------------------------------- //

void CFatGub::Detach()
{
	if(m_hBox)
	{
		CGubBox *pBox = CGubBox::FromHandle(m_hBox.m_hObject);
		if(pBox)
		{
			pBox->Detach();
			g_pServerDE->RemoveObject(m_hBox);
			m_hBox.Clear();
		}
	}

	if(m_hAttachment)
	{
		g_pServerDE->RemoveAttachment(m_hAttachment);
		m_hAttachment = 0;
		if(m_NodeName[0] && m_hOwner)
		{
			DVector vPos;
			DRotation rRot;
			g_pServerDE->GetModelNodeTransform(m_hOwner, m_NodeName, &vPos, &rRot);
			g_pServerDE->SetObjectPos(m_hObject, &vPos);
			m_NodeName[0] = 0;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::PreCreate   [0x1007e290]
// ----------------------------------------------------------------------- //

void CFatGub::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_GRAVITY | FLAG_TOUCH_NOTIFY | 0x20;
		pCreate->SetFilename(s_GubModel);
		pCreate->SetSkinName(s_GubSkin);
		*pCreate->m_pScale = m_vSize;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::InitialUpdate   [0x1007e360]
// ----------------------------------------------------------------------- //

void CFatGub::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		DVector vMin, vMax, vPos;

		g_pPhysicsLT->SetClipToFlags(m_hObject, 3);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0);
		g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
		VEC_SET(vMin, -1.0f, -1.0f, -1.0f);
		VEC_SET(vMax, 1.0f, 1.0f, 1.0f);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 0.5f, 0.8f);
		m_fEndTime = g_pServerDE->GetTime() + 10.0f;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);

		ObjectCreate create;
		CGubBox *pBox = CGubBox::Create(&create);
		if(pBox)
		{
			m_hBox.Set(pBox->m_hObject);
			pBox->Attach(m_hObject, s_GubNode);
		}
		else
			m_hBox.Clear();
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::UpdateWait   [0x1007e4f0]
//
//	PURPOSE:	After a time, jumps again. After 2 jumps, removes itself.
// ----------------------------------------------------------------------- //

void CFatGub::UpdateWait(float fTime, float fFrameTime)
{
	if(fTime < m_fWaitEnd)
		return;

	m_nJumps++;
	if(m_nJumps < 3 && m_hTarget)
	{
		m_nState = GUB_FLY;
		SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_GRAVITY);
		g_pServerDE->SetVelocity(m_hObject, &g_vZero);
		if(m_vNormal.y >= -0.5f)
			Jump();
		m_fNextLand = fTime + 0.1f;
	}
	else
	{
		Splash();
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::UpdateLand   [0x1007e5c0]
//
//	PURPOSE:	Makes the drop flat on the wall, in 0.25 seconds.
// ----------------------------------------------------------------------- //

void CFatGub::UpdateLand(float fTime, float fFrameTime)
{
	if(fTime >= m_fLandEnd)
	{
		if(m_hTarget && m_hOwner)
		{
			m_nState = GUB_WAIT;
			m_fWaitEnd = s_fGubWait + fTime;
		}
		else
		{
			m_nState = GUB_STOP;
			m_fWaitEnd = Random(1.0f, 3.0f) + fTime;
		}
		return;
	}

	DVector vScale, vNew;
	DRotation rRot;
	fTime = 1.0f - (m_fLandEnd - fTime) * 4.0f;
	g_pServerDE->GetObjectScale(m_hObject, &vScale);
	VEC_LERP(vNew, vScale, m_vLandScale, fTime);
	g_pServerDE->ScaleObject(m_hObject, &vNew);

	fTime += fTime;
	if(fTime > 1.0f)
		fTime = 1.0f;
	g_pServerDE->InterpolateRotation(&rRot, &m_rStart, &m_rLand, fTime);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::UpdateFly   [0x1007e720]
//
//	PURPOSE:	Turns the drop and changes its shape.
// ----------------------------------------------------------------------- //

void CFatGub::UpdateFly(float fTime, float fFrameTime)
{
	DRotation rRot;
	DVector vScale, vAdd;

	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	g_pServerDE->EulerRotateX(&rRot, fFrameTime * MATH_CIRCLE);
	float fAngle = fFrameTime * MATH_PI;
	g_pServerDE->EulerRotateY(&rRot, fAngle);
	g_pServerDE->EulerRotateZ(&rRot, fAngle);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);

	fAngle = fFrameTime * m_fAngleSpeed;
	m_fAngle0 += fAngle;
	if(m_fAngle0 > MATH_CIRCLE)
		m_fAngle0 -= MATH_CIRCLE;
	float fSin0 = (float)sin(m_fAngle0);
	m_fAngle1 += fAngle;
	if(m_fAngle1 > MATH_CIRCLE)
		m_fAngle1 -= MATH_CIRCLE;
	float fSin1 = (float)sin(m_fAngle1);

	VEC_MULSCALAR(vAdd, m_vScale0, fSin0);
	VEC_SUB(vScale, m_vSize, vAdd);
	VEC_MULSCALAR(vAdd, m_vScale1, fSin1);
	VEC_SUB(vScale, vScale, vAdd);
	VEC_MULSCALAR(vAdd, m_vScale2, fSin1);
	VEC_SUB(vScale, vScale, vAdd);
	g_pServerDE->ScaleObject(m_hObject, &vScale);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::Update   [0x1007e900]
// ----------------------------------------------------------------------- //

void CFatGub::Update()
{
	if(m_bLoaded == true)
	{
		if(m_bLoadAttach)
			Attach(m_hOwner, m_NodeName);
		m_bLoadAttach = false;
		m_bLoaded = false;
	}

	if(m_bSplash == true)
	{
		Splash();
		return;
	}
	if(m_hAttachment)
	{
		g_pServerDE->SetNextUpdate(m_hObject, 0.01f);
		return;
	}

	float fTime = g_pServerDE->GetTime();
	float fFrameTime = g_pServerDE->GetFrameTime();
	if(fTime > m_fEndTime)
	{
		Splash();
		return;
	}

	switch(m_nState)
	{
		case GUB_FLY:
			UpdateFly(fTime, fFrameTime);
			break;
		case GUB_LAND:
			UpdateLand(fTime, fFrameTime);
			break;
		case GUB_WAIT:
			UpdateWait(fTime, fFrameTime);
			break;
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::DamageObject   [0x1007eaa0]
//
//	PURPOSE:	Damages the object. Gives false for a CFatLady and for a CFatGub.
// ----------------------------------------------------------------------- //

bool CFatGub::DamageObject(HOBJECT hObject)
{
	CFatLady *pLady = CFatLady::Get(hObject);
	CFatGub *pGub = CFatGub::Get(hObject);
	if(pLady || pGub)
		return false;

	DVector vVel, vPos;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	VEC_NORM(vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	DamageInfo damage(RandomSpread(m_fDamage, 0.5f), vVel, vPos, m_hObject, m_hOwner, 0, 8);

	CFatLady *pOwner = CFatLady::FromHandle(m_hOwner.m_hObject);
	if(pOwner)
	{
		CPlayerObj *pPlayer = CPlayerObj::Get(hObject);
		if(pPlayer)
		{
			pOwner->DamagePlayer(pPlayer, &damage);
			return true;
		}
	}

	CBaseClass *pObject = CBaseClass::Get(hObject);
	if(pObject)
	{
		pObject->Unknown20(&damage);
		return true;
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::TouchNotify   [0x1007ec70]
//
//	PURPOSE:	On a wall, the drop starts to become flat.
// ----------------------------------------------------------------------- //

void CFatGub::TouchNotify(ObjectRef hObject, float fForce)
{
	if(m_hAttachment)
		return;

	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject)
		return;

	if(info.m_hObject == m_hOwner || info.m_hObject == m_hBox)
	{
		g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
		return;
	}
	if(info.m_hObject != g_pServerDE->GetWorldObject())
	{
		g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
		return;
	}
	if(m_nState != GUB_FLY || g_pServerDE->GetTime() < m_fNextLand)
		return;

	m_nState = GUB_LAND;
	g_pServerDE->GetObjectRotation(m_hObject, &m_rStart);
	g_pServerDE->AlignRotation(&m_rLand, &g_vAxisZ, &g_vUp);

	float fScale = m_fScaleLand;
	SetScaleAxis(info.m_Plane.m_Normal);
	VEC_MULSCALAR(m_vScale0, m_vScale0, fScale);
	VEC_MULSCALAR(m_vScale1, m_vScale1, fScale);
	VEC_MULSCALAR(m_vScale2, m_vScale2, fScale);

	DVector vAdd;
	VEC_SUB(m_vLandScale, m_vSize, m_vScale0);
	VEC_MULSCALAR(vAdd, m_vScale1, -1.0f);
	VEC_SUB(m_vLandScale, m_vLandScale, vAdd);
	VEC_MULSCALAR(vAdd, m_vScale2, -1.0f);
	VEC_SUB(m_vLandScale, m_vLandScale, vAdd);

	m_fLandEnd = g_pServerDE->GetTime() + 0.25f;
	g_pPhysicsLT->SetVelocity(m_hObject, &g_vZero);
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_GRAVITY);

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	int nSound = RandomInt(0, 2);
	SoundInfo sound;
	sound.Play3D(s_pGubSounds[nSound], &vPos, 0, 2, 0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::GetSideAxes   [0x1007f030]
//
//	PURPOSE:	Gives two axes at right angles to a normal, without their signs.
// ----------------------------------------------------------------------- //

void CFatGub::GetSideAxes(DVector vNormal, DVector *pRight, DVector *pUp)
{
	VEC_NORM(vNormal);
	if(vNormal.y > 0.999f)
	{
		pRight->x = 1.0f;
		pRight->y = 0.0f;
		pRight->z = 0.0f;
	}
	else
	{
		pRight->x = vNormal.z;
		pRight->z = -vNormal.x;
		pRight->y = 0.0f;
	}

	float fMag = 1.0f / (float)sqrt(pRight->x*pRight->x + pRight->z*pRight->z);
	pRight->x *= fMag;
	pRight->y = 0.0f;
	pRight->z *= fMag;
	pUp->x = pRight->z*vNormal.y - pRight->y*vNormal.z;
	pUp->y = pRight->x*vNormal.z - pRight->z*vNormal.x;
	pUp->z = pRight->y*vNormal.x - pRight->x*vNormal.y;

	pRight->x = (pRight->x < 0.0f) ? -pRight->x : pRight->x;
	pRight->y = (pRight->y < 0.0f) ? -pRight->y : pRight->y;
	pRight->z = (pRight->z < 0.0f) ? -pRight->z : pRight->z;
	pUp->x = (pUp->x < 0.0f) ? -pUp->x : pUp->x;
	pUp->y = (pUp->y < 0.0f) ? -pUp->y : pUp->y;
	pUp->z = (pUp->z < 0.0f) ? -pUp->z : pUp->z;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::Jump   [0x1007f1b0]
//
//	PURPOSE:	Jumps to the place where the target will be.
// ----------------------------------------------------------------------- //

void CFatGub::Jump()
{
	if(!m_hTarget)
		return;

	DVector vPos, vTarget, vMin, vMax, vTargetVel, vDir, vVel;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
	g_pPhysicsLT->GetObjectDims(m_hTarget, &vMin, &vMax);
	vTarget.y += vMin.y;
	g_pPhysicsLT->GetVelocity(m_hTarget, &vTargetVel);

	float fDist = VEC_DIST(vTarget, vPos);
	if(fDist > GUB_MAXDIST)
		fDist = GUB_MAXDIST;
	fDist = fDist / (fDist * GUB_TIMESCALE);
	VEC_MULSCALAR(vDir, vTargetVel, fDist);
	VEC_ADD(vTarget, vTarget, vDir);
	VEC_SUB(vDir, vTarget, vPos);
	fDist = VEC_MAG(vDir);

	float fUse = (fDist > GUB_MAXDIST) ? GUB_MAXDIST : fDist;
	float fSpeed = fUse * GUB_TIMESCALE;
	float fTime = fUse / fSpeed;
	float fUp = (vDir.y - fTime*fTime * -600.0f) / fTime;
	if(fDist < 192.0f)
	{
		fUp *= 0.5f;
		fSpeed += fSpeed;
	}
	fSpeed *= 1.0f / fDist;
	vVel.x = vDir.x * fSpeed;
	vVel.y = fUp;
	vVel.z = vDir.z * fSpeed;
	fSpeed = Random(0.85f, 1.0f);
	VEC_MULSCALAR(vVel, vVel, fSpeed);
	g_pServerDE->SetVelocity(m_hObject, &vVel);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatGub::Splash   [0x1007f3c0]
//
//	PURPOSE:	Makes the effect on the clients. Removes the drop.
// ----------------------------------------------------------------------- //

void CFatGub::Splash()
{
	DVector vPos;
	ObjectMessage msg(NULL);

	msg.WriteByte(0x28);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	msg.WriteCompPos(vPos);
	msg.WriteCompVector(m_vNormal);
	msg.SendSFX(vPos);
	Detach();
	g_pServerDE->RemoveObject(m_hObject);
}


void CFatGub::ParentAttachmentRemoved()
{
	m_hAttachment = 0;
	m_hOwner.Clear();
}


void CFatGub::Unknown20(DamageInfo *pDamage)
{
	if(m_hAttachment)
		return;

	m_fHealth -= pDamage->m_fDamage;
	if(m_fHealth <= 0.0f)
		Splash();
}


void CFatGub::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTarget);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
	SaveFloat(hWrite, m_Unknown5c);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nJumps);
	SaveFloat(hWrite, m_fDamage);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nState);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSize);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vScale0);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vNormal);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vScale1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vScale2);
	SaveFloat(hWrite, m_fAngle0);
	SaveFloat(hWrite, m_fAngle1);
	SaveFloat(hWrite, m_fAngleSpeed);
	SaveFloat(hWrite, m_fScaleFly);
	SaveFloat(hWrite, m_fLandEnd);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vLandScale);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_rLand);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_rStart);
	SaveFloat(hWrite, m_fScaleLand);
	if(m_hAttachment)
		g_pServerDE->WriteToMessageByte(hWrite, 1);
	else
		g_pServerDE->WriteToMessageByte(hWrite, 0);
	g_pServerDE->WriteToMessageString(hWrite, m_NodeName);
	SaveFloat(hWrite, m_fNextLand);
	SaveFloat(hWrite, m_fWaitEnd);
	SaveFloat(hWrite, m_fEndTime);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hBox);
	SaveFloat(hWrite, m_fHealth);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSplash);
}


void CFatGub::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_bLoaded = true;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	CBaseClass::LoadObject(hRead, dwParam);
	LoadRef(hRead, &m_hTarget);
	LoadRef(hRead, &m_hOwner);
	m_Unknown5c = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nJumps = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nState = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSize);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vScale0);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vNormal);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vScale1);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vScale2);
	m_fAngle0 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAngle1 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAngleSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fScaleFly = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLandEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vLandScale);
	g_pServerDE->ReadFromMessageRotation(hRead, &m_rLand);
	g_pServerDE->ReadFromMessageRotation(hRead, &m_rStart);
	m_fScaleLand = g_pServerDE->ReadFromMessageFloat(hRead);
	m_hAttachment = 0;
	LoadBool(hRead, &m_bLoadAttach);
	strncpy(m_NodeName, g_pServerDE->ReadFromMessageString(hRead), ATTACHNAME_LEN-1);
	m_NodeName[ATTACHNAME_LEN-1] = 0;
	m_fNextLand = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fWaitEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadRef(hRead, &m_hBox);
	m_fHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bSplash);
}


CGubBox::CGubBox(DBYTE nType) : CBaseClass(nType)
{
	m_hAttachment = 0;
	m_NodeName[0] = 0;
	m_bLoaded = false;
}


CGubBox::~CGubBox()
{
	Detach();
}


void CGubBox::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		*pCreate->m_pFlags |= 0x1212000;
		*pCreate->m_pFlags &= ~FLAG_VISIBLE;
	}
}


void CGubBox::InitialUpdate(int nType)
{
	if(nType != 3)
	{
		DVector vMin, vMax;

		g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x40);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 2);
		VEC_SET(vMin, -16.0f, -16.0f, -16.0f);
		VEC_SET(vMax, 16.0f, 16.0f, 16.0f);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	}
}


void CGubBox::Update()
{
	if(m_bLoaded == true)
	{
		char name[ATTACHNAME_LEN];
		strncpy(name, m_NodeName, ATTACHNAME_LEN-1);
		name[ATTACHNAME_LEN-1] = 0;
		Attach(m_hGub, name);
		m_bLoaded = false;
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGubBox::TouchNotify   [0x1007fc30]
// ----------------------------------------------------------------------- //

void CGubBox::TouchNotify(ObjectRef hObject, float fForce)
{
	if(!m_hGub)
		return;

	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject)
		return;

	if(info.m_hObject != m_hGub)
	{
		if(info.m_hObject == g_pServerDE->GetWorldObject())
			return;

		if(g_pServerDE->GetObjectFlags(info.m_hObject) & FLAG_SOLID)
		{
			float fLimit;
			g_pServerDE->Physics()->GetForceIgnoreLimit(info.m_hObject, fLimit);
			if(fLimit != 0.0f)
			{
				CFatGub *pGub = CFatGub::FromHandle(m_hGub.m_hObject);
				if(pGub && pGub->DamageObject(info.m_hObject) == true)
				{
					pGub->m_bSplash = true;
					g_pServerDE->SetNextUpdate(pGub->m_hObject, 0.001f);
					return;
				}
			}
		}
	}
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
}


void CGubBox::Unknown20(DamageInfo *pDamage)
{
	if(m_hGub)
	{
		CFatGub *pGub = CFatGub::FromHandle(m_hGub.m_hObject);
		if(pGub)
			pGub->Unknown20(pDamage);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGubBox::Attach   [0x1007fd60]
// ----------------------------------------------------------------------- //

DRESULT CGubBox::Attach(HOBJECT hObject, char *pNode)
{
	if(!hObject || !pNode)
		return 1;

	DVector vPos;
	DRotation rRot;
	ROT_INIT(rRot);
	VEC_INIT(vPos);
	m_hGub.Set(hObject);
	DRESULT nResult = g_pServerDE->CreateAttachment(m_hGub, m_hObject, pNode, &vPos, &rRot, &m_hAttachment);
	if(nResult)
		m_hAttachment = 0;
	strncpy(m_NodeName, pNode, ATTACHNAME_LEN-1);
	m_NodeName[ATTACHNAME_LEN-1] = 0;
	return nResult;
}


DRESULT CGubBox::Detach()
{
	if(!m_hAttachment)
		return 0;

	DRESULT nResult = g_pServerDE->RemoveAttachment(m_hAttachment);
	m_hAttachment = 0;
	if(m_NodeName[0] && m_hGub)
	{
		DVector vPos;
		DRotation rRot;
		g_pServerDE->GetModelNodeTransform(m_hGub, m_NodeName, &vPos, &rRot);
		g_pServerDE->SetObjectPos(m_hObject, &vPos);
		m_NodeName[0] = 0;
	}
	return nResult;
}


void CGubBox::ParentAttachmentRemoved()
{
	m_hGub.Clear();
	m_hAttachment = 0;
}


void CGubBox::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hGub);
	g_pServerDE->WriteToMessageString(hWrite, m_NodeName);
}


void CGubBox::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_bLoaded = true;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	LoadRef(hRead, &m_hGub);
	strncpy(m_NodeName, g_pServerDE->ReadFromMessageString(hRead), ATTACHNAME_LEN-1);
	m_NodeName[ATTACHNAME_LEN-1] = 0;
}
