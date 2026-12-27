// JumpStart.cpp -- CJumpStart, a place where a player or a monster can jump far.
//
// object.lto 0x1008ede0 to 0x1008f290.

#include <math.h>
#include "JumpStart.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "Rotation.h"

BEGIN_CLASS(CJumpStart)
	ADD_REALPROP_FLAG(Radius, 128.0f, 0x1000)
	ADD_REALPROP_FLAG(ArcLength, 360.0f, 0x8000)
	ADD_STRINGPROP_FLAG(JumpTarget, "", 0x2000)
	ADD_LONGINTPROP(DoubleJumpChance, 25)
	ADD_COLORPROP_FLAG(Color, 128.0f, 0.0f, 255.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CJumpStart, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)

IMPLEMENT_GAMECLASS(CJumpStart)


CJumpStart::CJumpStart() : CBaseClass(OT_NORMAL)
{
	m_fRadius = 128.0f;
	m_fArcCos = -1.0f;
	m_bInvalid = false;
	m_nDoubleJumpChance = 25;
}


CJumpStart::~CJumpStart()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CJumpStart::PreCreate   [0x1008ef40]
// ----------------------------------------------------------------------- //

void CJumpStart::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
		*pCreate->m_pFlags = 0x400000;

	if(nType == 1)
	{
		PropReader props;
		float fArc;
		char *pName;

		props.GetFloat(&m_fRadius, "Radius");
		props.GetLong(&m_nDoubleJumpChance, "DoubleJumpChance");
		props.GetFloat(&fArc, "ArcLength");
		if(fArc <= 0.0f)
		{
			PrintAll("ArcLength on CJumpStart %s 0! Object removed!", pCreate->m_pName);
			m_bInvalid = true;
		}
		else if(fArc > 360.0f)
			fArc = 360.0f;
		fArc *= MATH_PI / 180.0f;
		m_fArcCos = (float)cos(fArc * 0.5f);

		props.GetString(&pName, "JumpTarget");
		strncpy(m_JumpTarget, pName, JUMPTARGET_LEN-1);
		m_JumpTarget[JUMPTARGET_LEN-1] = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CJumpStart::InitialUpdate   [0x1008f060]
// ----------------------------------------------------------------------- //

void CJumpStart::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		DRotation rRot;
		DVector vUp, vRight;

		ROT_INIT(rRot);
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &m_vForward);
		VEC_NORM(m_vForward);
		g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CJumpStart::Update   [0x1008f130]
//
//	PURPOSE:	Finds the target. Without a target, the object goes away.
// ----------------------------------------------------------------------- //

void CJumpStart::Update()
{
	ObjectList *pList = 0;
	ObjectLink *pLink = 0;

	if(!m_bInvalid)
	{
		pList = g_pServerDE->FindNamedObjects(m_JumpTarget);
		pLink = pList->m_pFirstLink;
	}

	if(m_bInvalid == true || !pLink)
	{
		g_pServerDE->RemoveObject(m_hObject);
		if(pList)
			g_pServerDE->RelinquishList(pList);
		return;
	}

	g_pServerDE->GetObjectPos(pLink->m_hObject, &m_vTarget);
	g_pServerDE->RelinquishList(pList);
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CJumpStart::IsInside   [0x1008f1d0]
//
//	PURPOSE:	Finds if a position is in the arc. Changes the height of the position.
// ----------------------------------------------------------------------- //

bool CJumpStart::IsInside(DVector *pPos)
{
	DVector vPos, vDiff;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	pPos->y = vPos.y;
	vDiff.x = pPos->x - vPos.x;
	vDiff.y = 0.0f;
	vDiff.z = pPos->z - vPos.z;
	float fDist = VEC_MAG(vDiff);
	if(fDist > m_fRadius)
		return false;

	fDist = 1.0f / fDist;
	VEC_MULSCALAR(vDiff, vDiff, fDist);
	if(VEC_DOT(vDiff, m_vForward) < m_fArcCos)
		return false;
	return true;
}
