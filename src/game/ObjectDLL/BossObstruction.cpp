// BossObstruction.cpp -- CBossObstruction and CBossObstructionCircle, what a boss must walk around.
//
// object.lto 0x10022ea0 to 0x10023860. The names are ours, but for the names
// of the classes and of the properties.

#include "BossObstruction.h"
#include "BossCommon.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"

#define SIDE_SPACE		4.0f


BEGIN_CLASS(CBossObstruction)
END_CLASS_DEFAULT_FLAGS(CBossObstruction, CBaseClass, NULL, NULL, 0)


BossObstructionList		g_BossObstructions;


static void ResetObstructions()
{
	g_BossObstructions.Reset();
}

static ResetFunction	s_ResetObstructions(ResetObstructions);		// 0x10150760


CBossObstruction::CBossObstruction() : CBaseClass(OT_NORMAL)
{
}


CBossObstruction::~CBossObstruction()
{
	g_BossObstructions.Remove(this);
}


void CBossObstruction::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	g_BossObstructions.Add(this);
}


void CBossObstruction::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
}


bool CBossObstruction::IsBlocking(DVector *pFrom, DVector *pTo)
{
	return false;
}


void CBossObstruction::GetSides(DVector *pPos, DVector *pUnused, DVector *pSide1, DVector *pSide2)
{
}


BEGIN_CLASS(CBossObstructionCircle)
	ADD_REALPROP_FLAG(radius, 128.0f, PF_RADIUS)
END_CLASS_DEFAULT_FLAGS(CBossObstructionCircle, CBossObstruction, NULL, NULL, 0)


CBossObstructionCircle::CBossObstructionCircle()
{
}


CBossObstructionCircle::~CBossObstructionCircle()
{
}


void CBossObstructionCircle::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossObstruction::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader props;
		props.GetFloat(&m_fRadius, "radius");
		props.GetVector(&m_vPos, "Pos");
	}
}


void CBossObstructionCircle::InitialUpdate(int nType)
{
	CBossObstruction::InitialUpdate(nType);
	m_fRadiusSqr = m_fRadius * m_fRadius;
}


// True if the circle is in the path from pFrom to pTo. The height is not important.
bool CBossObstructionCircle::IsBlocking(DVector *pFrom, DVector *pTo)
{
	Direction vDir;
	DVector vCenter, vDiff;

	vDir.x = pTo->x - pFrom->x;
	vDir.y = 0.0f;
	vDir.z = pTo->z - pFrom->z;
	float fLen = vDir.Normalize();
	if(fLen < 5.0f)
	{
		vDiff.x = pFrom->x - m_vPos.x;
		vDiff.y = 0.0f;
		vDiff.z = pFrom->z - m_vPos.z;
		return vDiff.Dot(vDiff) <= m_fRadiusSqr;
	}

	vCenter.x = m_vPos.x - pFrom->x;
	vCenter.y = 0.0f;
	vCenter.z = m_vPos.z - pFrom->z;
	float fSide = vCenter.x * -vDir.z + vCenter.z * vDir.x;
	if(fSide >= m_fRadius || fSide <= -m_fRadius)
		return false;

	float fX = pFrom->x - m_vPos.x;
	float fZ = pFrom->z - m_vPos.z;
	if(fX*fX + fZ*fZ < m_fRadiusSqr)
		return true;

	fX = pTo->x - m_vPos.x;
	fZ = pTo->z - m_vPos.z;
	if(fX*fX + fZ*fZ < m_fRadiusSqr)
		return true;

	float fAlong = vCenter.x * vDir.x + vCenter.z * vDir.z;
	if(fAlong < fLen && fAlong > 0.0f)
		return true;
	return false;
}


// Gives the two points at the sides of the circle where a line from pPos touches it.
void CBossObstructionCircle::GetSides(DVector *pPos, DVector *pUnused, DVector *pSide1, DVector *pSide2)
{
	Direction vDir;
	DVector vPerp;

	vDir.x = pPos->x - m_vPos.x;
	vDir.y = 0.0f;
	vDir.z = pPos->z - m_vPos.z;
	float fLen = vDir.Normalize();
	if(fLen < m_fRadius + SIDE_SPACE)
		fLen = m_fRadius + SIDE_SPACE;

	float fAngle = (float)acos(m_fRadius / fLen);
	float fCos = (float)cos(fAngle);
	float fSin = (float)sin(fAngle);
	vPerp.x = -vDir.z;
	vPerp.y = vDir.y;
	vPerp.z = vDir.x;

	pSide2->x = vPerp.x * fSin + vDir.x * fCos;
	pSide2->y = (fCos + fSin) * vDir.y;
	pSide2->z = vPerp.z * fSin + vDir.z * fCos;
	*pSide2 *= m_fRadius + SIDE_SPACE;
	*pSide2 += m_vPos;

	fSin = -fSin;
	pSide1->x = vPerp.x * fSin + vDir.x * fCos;
	pSide1->y = (fCos + fSin) * vDir.y;
	pSide1->z = vPerp.z * fSin + vDir.z * fCos;
	*pSide1 *= m_fRadius + SIDE_SPACE;
	*pSide1 += m_vPos;
}


void CBossObstructionCircle::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	SaveFloat(hWrite, m_fRadius);
	SaveFloat(hWrite, m_fRadiusSqr);
}


void CBossObstructionCircle::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	m_fRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRadiusSqr = g_pServerDE->ReadFromMessageFloat(hRead);
}
