// ProjectileUni.cpp -- CProjectileUni, the fire ball of the unipsychos of map 24.
//
// object.lto 0x100216e0 to 0x10021ea0. The names are ours, but for the class.

#include "ProjectileUni.h"
#include "BossMap24Unipsycho.h"
#include "CharMgr.h"
#include "ObjectCalls.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "SaveLoad.h"
#include "../Shared/MsgIds.h"

#define SND_HIT			"sounds/monsters/unipsycho/unifirehit.wav"
#define LIFE_TIME		15.0f


BEGIN_CLASS(CProjectileUni)
END_CLASS_DEFAULT_FLAGS(CProjectileUni, CBaseClass, NULL, NULL, CF_HIDDEN)


CProjectileUni* CProjectileUni::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CProjectileUni");
	return (CProjectileUni*)g_pServerDE->CreateObject(hClass, pStruct);
}


CProjectileUni::CProjectileUni()
	: m_hShooter((HOBJECT)0)
{
	m_fEndTime = 0.0f;
}


CProjectileUni::~CProjectileUni()
{
	m_Sound.Stop();
}


void CProjectileUni::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = 0xc010801;
	*pCreate->m_pNextUpdate = 0.001f;
}


void CProjectileUni::InitialUpdate(int nType)
{
	SetNext(m_hObject, 0.001f);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	ObjectMessage msg(this);
	msg.WriteByte(0x55);
	msg.WriteByte(4);
	m_Sound.PlayLoop("sounds/monsters/unipsycho/uniburn.wav", m_hObject, 0, SOUNDRADIUS_MEDIUM);
	m_fEndTime = g_pServerDE->GetTime() + LIFE_TIME;
}


// The fire ball follows the player.
void CProjectileUni::Update()
{
	float fTime = g_pServerDE->GetFrameTime();
	if(CBossControllerMap24Unipsycho::IsOver() == true || g_pServerDE->GetTime() > m_fEndTime)
	{
		Explode();
		return;
	}

	DVector vPlayer, vPos, vNew, vVel;
	Direction vDir;
	GetPlayerPos(&vPlayer);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	VEC_SUB(vDir, vPlayer, vPos);
	vDir.Normalize();
	TurnDirection(&m_vDir, &vDir, m_fTurnSpeed, fTime, &vNew);
	float fSpeed = m_fSpeed;
	VEC_MULSCALAR(vVel, vNew, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
	m_vDir = vNew;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CProjectileUni::TouchNotify(ObjectRef hObject, float fForce)
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
	if(pPlayer)
	{
		DamageInfo damage(CBossControllerMap24Unipsycho::GetProjectileDamage(), &m_vDir, &vPos, m_hObject, m_hShooter.m_hObject, 0x800, 0x10);
		pPlayer->Unknown20(&damage);
		Explode();
		SoundInfo sound;
		sound.Play3D(SND_HIT, &vPos, 0, SOUNDRADIUS_SMALL, 0);
		return;
	}

	if(CBossCharacterMap24Unipsycho::FromHandle(hObject.m_hObject))
		return;

	SoundInfo sound;
	sound.Play3D(SND_HIT, &vPos, 0, SOUNDRADIUS_SMALL, 0);
	Explode();
}


void CProjectileUni::Explode()
{
	g_pServerDE->RemoveObject(m_hObject);

	HMESSAGEWRITE hMessage = g_pServerDE->StartMessage(0, MID_SFX);
	g_pServerDE->WriteToMessageObject(hMessage, 0);
	g_pServerDE->WriteToMessageByte(hMessage, 0x11);
	DVector vNormal, vPos;
	VEC_MULSCALAR(vNormal, m_vDir, -1.0f);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->WriteToMessageCompPosition(hMessage, &vPos);
	g_pServerDE->WriteToMessageCompVector(hMessage, &vNormal);
	g_pServerDE->EndMessage(hMessage);
}


void CProjectileUni::Launch(float fSpeed, DVector *pDir, float fTurnSpeed, ObjectRef hShooter)
{
	m_vDir = *pDir;
	m_fTurnSpeed = fTurnSpeed;
	m_fSpeed = fSpeed;
	m_hShooter = hShooter;

	DVector vVel;
	VEC_MULSCALAR(vVel, *pDir, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
}


void CProjectileUni::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fTurnSpeed);
	((SoundPlayer*)&m_Sound)->Save(hWrite);
}


void CProjectileUni::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTurnSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	((SoundPlayer*)&m_Sound)->Load(hRead);
}
