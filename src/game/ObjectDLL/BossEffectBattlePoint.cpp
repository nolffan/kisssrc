// BossEffectBattlePoint.cpp -- CBossEffectBattlePoint, an effect on all clients in the battle with a boss.
//
// object.lto 0x100137c0 to 0x10013a80. The names are ours, but for the name of the class.

#include "BossEffectBattlePoint.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"


// The data for the next object.
static DBYTE	s_nVal;				// 0x1014fce0
static DBYTE	s_nEffect;			// 0x1014fce1


BEGIN_CLASS(CBossEffectBattlePoint)
END_CLASS_DEFAULT_FLAGS(CBossEffectBattlePoint, CBossEffect, NULL, NULL, CF_HIDDEN)


CBossEffectBattlePoint* CBossEffectBattlePoint::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CBossEffectBattlePoint");
	return (CBossEffectBattlePoint*)g_pServerDE->CreateObject(hClass, pStruct);
}


CBossEffectBattlePoint::CBossEffectBattlePoint() : CBossEffect(OT_NORMAL)
{
}


CBossEffectBattlePoint::~CBossEffectBattlePoint()
{
}


CBossEffectBattlePoint* CBossEffectBattlePoint::Spawn(DBYTE nEffect, DBYTE nVal)
{
	ObjectCreate create;

	create.m_pStruct->m_ObjectType = OT_NORMAL;
	create.m_pPos->x = create.m_pPos->y = create.m_pPos->z = 0.0f;
	s_nEffect = nEffect;
	s_nVal = nVal;
	return Create(&create);
}


void CBossEffectBattlePoint::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossEffect::PreCreate(pCreate, nType);
}


void CBossEffectBattlePoint::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	SetClipFlags(0);
	SetClipToFlags(0);

	DVector vMin, vMax;
	vMax.x = vMax.y = vMax.z = 10000.0f;
	vMin.x = vMin.y = vMin.z = -10000.0f;
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);

	ObjectMessage msg(this);
	msg.WriteByte(s_nEffect);
	msg.WriteByte(s_nVal);
}
