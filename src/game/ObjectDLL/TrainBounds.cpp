// TrainBounds.cpp -- CTrainBounds, a box of the demon train, which kills.
//
// object.lto 0x10046090 to 0x100475b0.

#include <math.h>
#include "TrainBounds.h"
#include "Damage.h"
#include "LeveleffectTrain.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "SaveLoad.h"


BEGIN_CLASS(CTrainBounds)
END_CLASS_DEFAULT_FLAGS(CTrainBounds, CBaseClass, NULL, NULL, 0)

IMPLEMENT_CREATE(CTrainBounds)


#define TRAIN_DAMAGE		5000.0f
#define TRAIN_PUSH_SPEED	1000.0f


CTrainBounds::CTrainBounds()
{
	m_nOthers = 0;
}


CTrainBounds::~CTrainBounds()
{
}


void CTrainBounds::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = FLAG_TOUCH_NOTIFY | FLAG_SOLID | FLAG_FORCECLIENTUPDATE;
}


void CTrainBounds::InitialUpdate(int nType)
{
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
	SetClipFlags(0x42);
	SetClipToFlags(2);

	DVector vMin(-105.0f, -120.0f, -105.0f);
	DVector vMax(105.0f, 120.0f, 105.0f);
	SetObjectDims(m_hObject, &vMin, &vMax, 0);
}


inline CLeveleffectTrain* GetTrain(HOBJECT hObject)
{
	return CLeveleffectTrain::FromHandle(hObject);
}


void CTrainBounds::TouchNotify(ObjectRef hObject, float fForce)
{
	if(!hObject.m_hObject || hObject.m_hObject == m_hTrain)
		return;
	for(int i=0; i < m_nOthers; i++)
	{
		if(m_hOther[i] == hObject.m_hObject)
			return;
	}

	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);

	CBaseClass *pObject = CBaseClass::FromHandle(hObject.m_hObject);
	if(!pObject || pObject->Unknown22() != true)
		return;

	DamageInfo damage(m_hObject, m_hObject);
	damage.m_fDamage = TRAIN_DAMAGE;
	damage.m_nType = 0x2000;
	damage.m_Unknown28 = 0x10;

	CLeveleffectTrain *pTrain = GetTrain(m_hTrain);
	if(pTrain)
		VEC_COPY(damage.m_vDir, pTrain->m_vDir);
	g_pServerDE->GetObjectPos(hObject.m_hObject, &damage.m_vPos);

	DVector vPos, vObject, vPush;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectPos(hObject.m_hObject, &vObject);
	VEC_SUB(vPush, vObject, vPos);
	VEC_NORM(vPush);
	VEC_MULSCALAR(vPush, vPush, TRAIN_PUSH_SPEED);
	if(vPush.y < 0.0f)
		vPush.y = -vPush.y;

	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
	if(pPlayer)
		pPlayer->AddVelocity(&vPush);
	else if(pObject->Unknown21() == true && !pObject->Unknown24())
		g_pServerDE->SetVelocity(hObject.m_hObject, &vPush);

	if(!pObject->Unknown24())
		pObject->Unknown20(&damage);
}


void CTrainBounds::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTrain);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nOthers);
	for(int i=0; i < m_nOthers; i++)
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOther[i]);
}


void CTrainBounds::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_hTrain = ReadHandle(hRead);
	m_nOthers = g_pServerDE->ReadFromMessageDWord(hRead);
	for(int i=0; i < m_nOthers; i++)
		m_hOther[i] = ReadHandle(hRead);
}
