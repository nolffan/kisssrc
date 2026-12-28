// BaseAI.cpp -- CBaseAI, the base of the monsters and of some bosses.
//
// object.lto 0x1006b350 to 0x1006d3d0. The names of the members and of the
// functions are ours.

#include <math.h>
#include "BaseAI.h"
#include "ObjectCreate.h"
#include "Sound.h"
#include "Random.h"
#include "Rotation.h"
#include "Intersect.h"
#include "SaveLoad.h"
#include "Gib.h"


extern char	*g_RedSplats[];			// 0x10141944
extern char	*g_GreenSplats[];		// 0x10141958


BEGIN_CLASS(CBaseAI)
END_CLASS_DEFAULT_FLAGS(CBaseAI, CBaseClass, NULL, NULL, CF_HIDDEN)

static bool	s_bPaused;		// 0x10156ed4
static bool	s_bBlind;		// 0x10156ed5


IMPLEMENT_GAMECLASS(CBaseAI)		// 0x1006b440


CBaseAI* CBaseAI::FromObject(CBaseClass *pObject)		// 0x1006b4c0
{
	if(pObject)
	{
		static HCLASS hClass = g_pServerDE->GetClass("CBaseAI");
		HCLASS hObjClass = g_pServerDE->GetObjectClass(pObject->m_hObject);
		if(g_pServerDE->IsKindOf(hObjClass, hClass))
			return (CBaseAI*)pObject;
	}
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::CBaseAI   [0x1006b520]
// ----------------------------------------------------------------------- //

CBaseAI::CBaseAI(DBYTE nType) : CBaseClass(nType)
{
	VEC_INIT(m_vPos);
	m_vForward.x = 0.0f;
	m_vForward.y = 0.0f;
	m_vForward.z = -1.0f;
	m_fTime = 0.0f;
	m_fFrameTime = 0.0f;
	m_fUpdateInterval = 0.001f;
	m_fThinkInterval = 0.1f;
	m_fNextThink = 0.0f;
	m_fMoveInterval = 0.1f;
	m_fNextMove = 0.0f;
	m_fGroundInterval = 0.1f;
	m_fNextGround = 0.0f;
	m_bOnGround = false;
	m_fLandTime = 0.0f;
	m_Goal.Reset();
	m_fSightRange = 512.0f;
	m_fSightCos = (float)cos(MATH_DEGREES_TO_RADIANS(90.0f));
	m_fSightLight = 1.0f;
	VEC_INIT(m_vEye);
	m_vTurnRate.x = MATH_PI;
	m_vTurnRate.y = MATH_CIRCLE;
	m_vTurnRate.z = MATH_PI;
	m_fTurnTime = 0.0f;
	m_bFaceGoal = true;
	m_bPaused = false;
	m_bLoop = false;
	m_hAnim = (HMODELANIM)-1;
	m_bRestartAnim = false;
	m_pAnims = 0;
	m_dwFlags = 0;
	m_nBlood = BLOOD_RED;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::~CBaseAI   [0x1006b7f0]
//
//	NOTE:		The animations can come from g_pMonsterAnims.
// ----------------------------------------------------------------------- //

CBaseAI::~CBaseAI()
{
	if(m_pAnims)
	{
		delete m_pAnims;
		m_pAnims = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::PreCreate   [0x1006b8b0]
// ----------------------------------------------------------------------- //

void CBaseAI::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename("models/credits/thirdlaw.abc");
		pCreate->SetSkinName("");
		*pCreate->m_pFlags = 0x72089;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::InitialUpdate   [0x1006b960]
// ----------------------------------------------------------------------- //

void CBaseAI::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
	InitAnims();
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	if(nType != 3)
	{
		DVector vMin, vMax;

		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x403b);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);

		SetDimsToAnim(m_hObject, &vMin, &vMax);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::Update   [0x1006ba20]
// ----------------------------------------------------------------------- //

void CBaseAI::Update()
{
	m_fTime = g_pServerDE->GetTime();
	m_fFrameTime = g_pServerDE->GetFrameTime();
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);

	if(!IsAIPaused())
	{
		if(m_bPaused == true)
			Resume();
		m_bPaused = false;

		if(m_fTime >= m_fNextThink)
			Think();
		if(m_fTime >= m_fNextMove)
			Move();

		if(m_Goal.m_bSet == true && m_bFaceGoal == true)
		{
			if(m_Goal.m_Object)
				m_Goal.Update();
			if(m_Goal.m_nType != MOVEGOAL_TEMP)
				TurnToPoint(m_Goal.m_vPos);
		}

		SetNextUpdate(m_fUpdateInterval);
		return;
	}

	DVector vVel;

	m_bPaused = true;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	vVel.x = 0.0f;
	vVel.z = 0.0f;
	VEC_COPY(m_Stuck.m_vVel, vVel);
	g_pServerDE->SetVelocity(m_hObject, &vVel);
	SetNextUpdate(m_fUpdateInterval);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::Think   [0x1006bbb0]
// ----------------------------------------------------------------------- //

void CBaseAI::Think()
{
	m_fNextThink = m_fTime + 0.1f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::Move   [0x1006bbc0]
// ----------------------------------------------------------------------- //

void CBaseAI::Move()
{
	if(m_fTime >= m_fNextGround)
	{
		CheckGround();
		m_fNextGround = m_fGroundInterval + m_fTime;
	}
	m_fNextMove = m_fTime + 0.01f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::Accelerate   [0x1006bc00]
//
//	PURPOSE:	Makes the velocity nearer to a speed in a direction.
// ----------------------------------------------------------------------- //

void CBaseAI::Accelerate(DVector vDir, float fSpeed, DVector *pVel, float fAccel, float fTime)
{
	if(fSpeed == 0.0f)
		m_Stuck.Reset(&m_vPos, &m_vForward, m_fTime);

	DVector vNorm;
	float fScale = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(vNorm, vDir, fScale);
	float fAdd = fSpeed - VEC_DOT(vNorm, *pVel);

	if(fAdd > 0.0f)
	{
		float fMax = fSpeed * fAccel * fTime;
		if(fMax > fAdd)
			fMax = fAdd;
		DVector vAdd;
		VEC_MULSCALAR(vAdd, vNorm, fMax);
		VEC_ADD(*pVel, *pVel, vAdd);
	}
}


void SetAIPaused(bool bPaused)
{
	s_bPaused = bPaused;
}


bool IsAIPaused()
{
	return s_bPaused;
}


void SetAIBlind(bool bBlind)
{
	s_bBlind = bBlind;
}


bool IsAIBlind()
{
	return s_bBlind;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::Resume   [0x1006bd60]
//
//	PURPOSE:	Sets the times after a pause.
// ----------------------------------------------------------------------- //

void CBaseAI::Resume()
{
	m_fTime = g_pServerDE->GetTime();
	m_fFrameTime = g_pServerDE->GetFrameTime();
	m_fTurnTime = m_fTime;
	float fNext = Random(0.0f, m_fUpdateInterval + m_fUpdateInterval);
	g_pServerDE->SetNextUpdate(m_hObject, fNext);
	m_fLandTime = m_fTime;
	m_fNextMove = m_fMoveInterval + m_fTime;
	m_fNextThink = m_fThinkInterval + m_fTime;
}


static inline D_WORD GetObjectType(HOBJECT hObject)
{
	DDWORD nType;
	g_pServerDE->Common()->GetObjectType(hObject, &nType);
	return (D_WORD)nType;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::AddSplat   [0x1006be00]
//
//	PURPOSE:	Puts blood on the wall behind the monster.
// ----------------------------------------------------------------------- //

void CBaseAI::AddSplat(SplatInfo *pInfo)
{
	if(pInfo->m_hPoly == (HPOLY)INVALID_HPOLY || pInfo->m_fDist > 256.0f)
		return;

	if(pInfo->m_hObject && GetObjectType(pInfo->m_hObject) == OT_WORLDMODEL)
	{
		if(pInfo->m_hObject != g_pServerDE->GetWorldObject())
			return;
	}

	DDWORD dwFlags;
	g_pServerDE->GetPolyTextureFlags(pInfo->m_hPoly, &dwFlags);
	if((dwFlags & 0x7fff) || !dwFlags)
	{
		DPlane plane = pInfo->m_Plane;
		DVector vDir = pInfo->m_vDir;
		char *pSprite;

		if(m_nBlood == BLOOD_GREEN)
			pSprite = g_GreenSplats[RandomInt(0, 3)];
		else
			pSprite = g_RedSplats[RandomInt(0, 4)];
		AddSurfaceSprite(pInfo->m_hPoly, &plane.m_Normal, pInfo->m_Unknown04, &vDir, pSprite);
	}
}


// What a ray hit. It is not used. (0x30 bytes)
struct HitInfo : public SplatInfo
{
				HitInfo()		{memset(this, 0, sizeof(*this));}
				~HitInfo()		{}
};

// Gives the part of the line that is free, and the object that stops it.
static inline float TraceLine(DVector vFrom, DVector vTo, HOBJECT *phHit)
{
	RayQuery query;
	RayInfo info;

	DVector vDiff;
	VEC_SUB(vDiff, vTo, vFrom);
	float fLength = VEC_MAG(vDiff);
	VEC_COPY(query.m_From, vFrom);
	VEC_COPY(query.m_To, vTo);
	query.m_Flags = INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY;
	query.m_FilterFn = 0;
	query.m_pUserData = 0;
	query.m_ClipToFlags = 1;

	if(g_pServerDE->IntersectSegment((IntersectQuery*)&query, &info) == DTRUE)
	{
		DVector vHit;
		VEC_SUB(vHit, info.m_Point, vFrom);
		*phHit = info.m_hObject;
		if(fLength < 0.0001f)
			return 0.0f;
		return VEC_MAG(vHit) / fLength;
	}

	*phHit = 0;
	return 1.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::CanSeePoint   [0x1006bf20]
// ----------------------------------------------------------------------- //

float CBaseAI::CanSeePoint(HOBJECT hObject, DVector vPos)
{
	if(!g_pServerDE || !m_hObject || !hObject)
		return 0.0f;

	DVector vEye;
	g_pServerDE->GetObjectPos(m_hObject, &vEye);
	VEC_ADD(vEye, vEye, m_vEye);

	HitInfo hit;
	DVector vDiff;
	VEC_SUB(vDiff, vPos, vEye);
	float fDist = VEC_MAG(vDiff);
	if(fDist > m_fSightRange)
		return -1.0f;

	HOBJECT hHit;
	float fPart = TraceLine(vEye, vPos, &hHit);
	if(fPart != 1.0 && hHit != hObject)
		return -1.0f;

	return fPart * fDist;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::CanSeeObject   [0x1006c190]
// ----------------------------------------------------------------------- //

float CBaseAI::CanSeeObject(HOBJECT hObject, bool bCheckCone)
{
	if(!g_pServerDE || !m_hObject || !hObject || !(m_fSightRange > 0.0f) || m_fSightLight == 0.0f)
		return -1.0f;

	DVector vPos;
	g_pServerDE->GetObjectPos(hObject, &vPos);

	if(bCheckCone == true)
	{
		DVector vDir;
		VEC_SUB(vDir, vPos, m_vPos);
		VEC_NORM(vDir);
		if(!(VEC_DOT(vDir, m_vForward) > m_fSightCos))
			return -1.0f;
	}

	float fDist = CanSeePoint(hObject, vPos);
	if(fDist < 0.0f)
		return -1.0f;

	if(m_fSightLight == 1.0f)
		return fDist;

	DVector vShade;
	if(g_pServerDE->GetPointShade(&vPos, &vShade))
		return -1.0f;

	float fDark = 255.0f - VEC_MAG(vShade) * (1.0f / 3.0f);
	float fNear = m_fSightRange * 0.125f;
	float fRange = m_fSightRange - fNear;
	float fScale;

#ifdef KISSSRC_MODERN
	if(fDist <= fNear)
		fScale = 1.0f;
#else
	if(fNear <= fDist)
		fScale = 1.0f;
#endif
	else if(fRange == 0.0f)
		fScale = 0.5f;
	else
		fScale = 1.0f - (fDist - fNear) / fRange * 0.5f;

	if(fScale * m_fSightLight * 255.0f < fDark)
		return -1.0f;

	return fDist;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::TurnToObject   [0x1006c3b0]
// ----------------------------------------------------------------------- //

bool CBaseAI::TurnToObject(HOBJECT hObject)
{
	if(!g_pServerDE || !hObject)
		return false;

	DVector vPos;
	g_pServerDE->GetObjectPos(hObject, &vPos);
	return TurnToPoint(vPos);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::TurnToPoint   [0x1006c410]
// ----------------------------------------------------------------------- //

bool CBaseAI::TurnToPoint(DVector vPos)
{
	if(!g_pServerDE || !m_hObject)
		return false;

	float fTime;
	if(m_fTurnTime == 0.0f)
		fTime = m_fFrameTime;
	else
		fTime = m_fTime - m_fTurnTime;
	if(fTime > 0.1f)
		fTime = 0.1f;
	m_fTurnTime = m_fTime;

	DVector vDir;
	vPos.y = m_vPos.y;
	VEC_SUB(vDir, vPos, m_vPos);
	VEC_NORM(vDir);

	float fCos = VEC_DOT(vDir, m_vForward);
	if(fCos == 1.0f)
		return true;

	float fAngle = fTime * m_vTurnRate.y;
	DRotation rRot;
	DVector vRight;
	bool bDone;

	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	if((float)cos(fAngle) > fCos)
	{
		DVector vAxis;

		VEC_SET(vRight, m_vForward.z, 0.0f, -m_vForward.x);
		VEC_SET(vAxis, 0.0f, 1.0f, 0.0f);

		if(sin(VEC_DOT(vRight, vDir)) > 0.0)
			g_pServerDE->RotateAroundAxis(&rRot, &vAxis, fAngle);
		else
			g_pServerDE->RotateAroundAxis(&rRot, &vAxis, -fAngle);
		bDone = false;
	}
	else
	{
		g_pServerDE->AlignRotation(&rRot, &vDir, 0);
		bDone = true;
	}

	g_pServerDE->SetObjectRotation(m_hObject, &rRot);

	DVector vUp;
	g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &m_vForward);
	return bDone;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::TurnToDir   [0x1006c620]
// ----------------------------------------------------------------------- //

bool CBaseAI::TurnToDir(DVector vDir)
{
	if(!g_pServerDE || !m_hObject)
		return false;

	DVector vPos;
	VEC_MULSCALAR(vDir, vDir, 64.0f);
	VEC_ADD(vPos, vDir, m_vPos);
	return TurnToPoint(vPos);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::CheckGround   [0x1006c6b0]
// ----------------------------------------------------------------------- //

void CBaseAI::CheckGround()
{
	CollisionInfo info;

	g_pPhysicsLT->GetStandingOn(m_hObject, &info);
	if(info.m_Plane.m_Normal.y < 0.5f)
	{
		m_bOnGround = false;
		return;
	}

	if(!m_bOnGround)
	{
		if(m_fLandTime - m_fTime > 0.33f)
		{
			SoundInfo sound;
			sound.Play3D("sounds/monsters/monsterland.wav", &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			m_fLandTime = m_fTime;
		}
	}
	m_bOnGround = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::InitAnims   [0x1006c750]
// ----------------------------------------------------------------------- //

void CBaseAI::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find("models/creatures/headless.abc");
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Run");
	m_pAnims->Set(MA_WALK, "Walk");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbA");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackA");
	m_pAnims->Set(MA_ATTACK3, "AttackA");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathA");
	m_pAnims->Set(MA_DEATH3, "DeathA");
	m_pAnims->Set(MA_PAIN, "PainA");
	m_pAnims->Set(MA_PAIN2, "PainA");
	m_pAnims->Set(MA_JUMP, "Jump");
	m_pAnims->Set(MA_FALL, "Fall");
	m_pAnims->Set(MA_LAND, "Land");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::PlaySound   [0x1006cab0]
// ----------------------------------------------------------------------- //

void CBaseAI::PlaySound(char *pName)
{
	SoundInfo sound;
	sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::SetAnim   [0x1006caf0]
// ----------------------------------------------------------------------- //

void CBaseAI::SetAnim(char *pName, bool bLoop)
{
	if(!pName)
		return;

	if(m_hAnim == (HMODELANIM)-1)
		m_hAnim = g_pServerDE->GetModelAnimation(m_hObject);

	StartAnim(g_pServerDE->GetAnimIndex(m_hObject, pName), bLoop);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::SetAnim   [0x1006cc20]
//
//	NOTE:		The number 20 is not refused, but there is no such animation.
// ----------------------------------------------------------------------- //

void CBaseAI::SetAnim(int nAnim, bool bLoop)
{
	if(nAnim < 0 || nAnim > MONSTER_ANIMS)
		return;

	if(m_hAnim == (HMODELANIM)-1)
		m_hAnim = g_pServerDE->GetModelAnimation(m_hObject);

	StartAnim(m_pAnims->m_hAnims[nAnim], bLoop);
}


inline void AIStuck::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vForward);
	SaveFloat(hWrite, m_fMinCos);
	SaveFloat(hWrite, m_fMaxTime);
	SaveFloat(hWrite, m_fTime);
	SaveFloat(hWrite, m_fDist);
	SaveFloat(hWrite, m_fMinDist);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStuck);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vVel);
}


inline void AIStuck::Load(HMESSAGEREAD hRead)
{
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vForward);
	m_fMinCos = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMaxTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMinDist = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bStuck);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vVel);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::SaveObject   [0x1006cd60]
// ----------------------------------------------------------------------- //

void CBaseAI::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vForward);
	SaveFloat(hWrite, m_fFrameTime);
	SaveFloat(hWrite, m_fTime);
	SaveFloat(hWrite, m_fUpdateInterval);
	SaveFloat(hWrite, m_fMoveInterval);
	SaveFloat(hWrite, m_fNextMove);
	SaveFloat(hWrite, m_fThinkInterval);
	SaveFloat(hWrite, m_fNextThink);
	SaveFloat(hWrite, m_fGroundInterval);
	SaveFloat(hWrite, m_fNextGround);
	SaveFloat(hWrite, m_fSightRange);
	SaveFloat(hWrite, m_fSightCos);
	SaveFloat(hWrite, m_fSightLight);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vEye);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFaceGoal);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vTurnRate);
	SaveFloat(hWrite, m_fTurnTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnGround);
	SaveFloat(hWrite, m_fLandTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPaused);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRestartAnim);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLoop);
	g_pServerDE->WriteToMessageDWord(hWrite, m_hAnim);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwFlags);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nBlood);
	m_Stuck.Save(hWrite);

	HMODELNODE hNode = INVALID_MODEL_NODE;
	char name[64];
	while(g_pServerDE->GetNextModelNode(m_hObject, hNode, &hNode) == DE_OK)
	{
		DBOOL bHidden = DFALSE;

		g_pServerDE->GetModelNodeName(m_hObject, hNode, name, sizeof(name)-1);
		g_pServerDE->GetModelNodeHideStatus(m_hObject, name, &bHidden);
		g_pServerDE->WriteToMessageByte(hWrite, bHidden);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseAI::LoadObject   [0x1006d0c0]
// ----------------------------------------------------------------------- //

void CBaseAI::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vForward);
	m_fFrameTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fUpdateInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMoveInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextMove = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fThinkInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextThink = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fGroundInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextGround = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSightRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSightCos = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSightLight = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vEye);
	LoadBool(hRead, &m_bFaceGoal);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vTurnRate);
	m_fTurnTime = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bOnGround);
	m_fLandTime = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bPaused);
	LoadBool(hRead, &m_bRestartAnim);
	LoadBool(hRead, &m_bLoop);
	m_hAnim = g_pServerDE->ReadFromMessageDWord(hRead);
	m_dwFlags = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nBlood = g_pServerDE->ReadFromMessageByte(hRead);
	m_Stuck.Load(hRead);

	HMODELNODE hNode = INVALID_MODEL_NODE;
	char name[64];
	while(g_pServerDE->GetNextModelNode(m_hObject, hNode, &hNode) == DE_OK)
	{
		g_pServerDE->GetModelNodeName(m_hObject, hNode, name, sizeof(name)-1);
		DBOOL bHidden = g_pServerDE->ReadFromMessageByte(hRead);
		g_pServerDE->SetModelNodeHideStatus(m_hObject, name, bHidden);
	}
}


// The text for the debug output of the AI. Retail has no code in it.
void AIPrintf(CBaseAI *pAI, char *pFormat, ...)			// 0x1009c0e0
{
}


// An empty function that the server shell calls. (The name is from its address.)
void Unknown_1009c0e0()
{
}
