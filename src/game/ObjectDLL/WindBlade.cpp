// WindBlade.cpp -- the missile weapon.
//
// object.lto 0x10060590 to 0x100622a0. The names are ours, but for
// windbladeProjectile_t.

#include <math.h>
#include "WindBlade.h"
#include "BallBuster.h"
#include "ClassName.h"
#include "ExternalData.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Print.h"
#include "Sound.h"
#include "SphereList.h"
#include "VectorNorm.h"

#define WINDBLADE_UPDATE	0.05f
#define SURF_NOIMPACT		0x80		// a flag of the texture

// From the external data.
static float	s_fDirectMinDamage = 50.0f;		// 0x10133720
static float	s_fDirectMaxDamage = 200.0f;	// 0x10133724
static float	s_fMaxVelocity = 4000.0f;		// 0x10133728
static float	s_fTimeToMaxVelocity = 1.0f;	// 0x1013372c
static float	s_fDamageRadius = 300.0f;		// 0x10133730
static float	s_fPushRadius = 600.0f;			// 0x10133734
static float	s_fSlideAngle = 30.0f;			// 0x10133738: the constructor makes a cosine of it

static WeaponModel g_WindBladeModels[] =
{
	{
		"models/weapons/windblade/windblade.abc",
		"skins/weapons/windblade/windblade.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {"amba"}, {"ambc"},
			{WEAPONLIST_END}
		}
	},
	{
		0,
		0,
		{
			{WEAPONLIST_END}
		}
	},
	{
		"models/weapons/windblade/missile.abc",
		"skins/weapons/windblade/windblade.dtx",
		{
			{WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_WindBladeSprites[] =
{
	"",
	"sprites/weapons/zerocannon/zerofreeze.spr",
	"sprites/weapons/windblade/windtrail.spr",
	"sprites/weapons/windblade/expsphere.spr",
	"sprites/weapons/windblade/expshock.spr",
	"sprites/flares/blueflare.spr",
	"sprites/weapons/windblade/windlightning.spr",
	"sprites/beams/ticklerhead.spr",
	WEAPONLIST_END
};

static char *g_WindBladeSounds[] =
{
	"sounds/weapons/windblade/ready.wav",
	0,
	"sounds/weapons/windblade/attack.wav",
	0,
	0,
	"sounds/weapons/windblade/rocket1.wav",
	"sounds/weapons/windblade/rocket2.wav",
	"sounds/weapons/windblade/explode.wav",
	WEAPONLIST_END
};


WindBladeType g_WindBlade;


// The constructor writes to the global object, not to this.
WindBladeType::WindBladeType()
{
	g_WindBlade.m_nID = ITEM_WINDBLADE;
	g_WindBlade.m_nAmmo = 19;
	g_WindBlade.m_Unknown08 = -1;
	g_WindBlade.m_Unknown0c = true;
	g_WindBlade.m_Unknown10 = 32;
	g_WindBlade.m_Unknown20 = DVector(1.0f, 1.0f, 1.0f);
	g_WindBlade.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_WindBlade.m_Unknown44 = 0.1f;
	g_WindBlade.m_Unknown4c = 0.25f;
	g_WindBlade.m_Unknown50 = DVector(0.097f, 0.1142f, 0.1196f);
	g_WindBlade.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_WindBlade.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_WindBlade.m_Unknown74 = 0.0f;
	g_WindBlade.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_WindBlade.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknown90 = 0.25f;
	g_WindBlade.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_WindBlade.m_Unknownb8 = 0.1f;
	g_WindBlade.m_Unknownbc = 1;
	g_WindBlade.m_Unknownc0 = 0;
	g_WindBlade.m_Unknownc4 = 0;
	g_WindBlade.m_nAmmoPerShot = 2;
	g_WindBlade.m_nShots = 1;
	g_WindBlade.m_fStepTime = 0.01f;
	g_WindBlade.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_fReach = 100.0f;
	g_WindBlade.m_fMinDamage = 10.0f;
	g_WindBlade.m_fMaxDamage = 100.0f;
	g_WindBlade.m_Unknownf0 = false;
	g_WindBlade.m_Unknownf1 = true;
	g_WindBlade.m_fRefireTime = 0.69f;
	g_WindBlade.m_pModels = g_WindBladeModels;
	g_WindBlade.m_pSprites = g_WindBladeSprites;
	g_WindBlade.m_pSounds = g_WindBladeSounds;
	ClearAnims();
}

static float	s_fStartingVelocity;			// 0x101568bc


WindBladeWeapon::WindBladeWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_WindBlade;
	SetPlayer(pPlayer);
	m_Unknown84 = 0.0f;
	m_Unknown150 = 0;

	g_ExternalData.GetFloat("Windblade", "DirectMinDamage", &s_fDirectMinDamage);
	g_ExternalData.GetFloat("Windblade", "DirectMaxDamage", &s_fDirectMaxDamage);
	g_ExternalData.GetFloat("Windblade", "StartingVelocity", &s_fStartingVelocity);
	g_ExternalData.GetFloat("Windblade", "MaxVelocity", &s_fMaxVelocity);
	g_ExternalData.GetFloat("Windblade", "TimeToMaxVelocity", &s_fTimeToMaxVelocity);
	g_ExternalData.GetFloat("Windblade", "DamageRadius", &s_fDamageRadius);
	g_ExternalData.GetFloat("Windblade", "PushRadius", &s_fPushRadius);
	g_ExternalData.GetFloat("Windblade", "SlideAngle", &s_fSlideAngle);
	s_fSlideAngle = (float)cos(DEG_TO_RAD(s_fSlideAngle)) - 1.0f;
}


bool WindBladeWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	CBaseClass *pBlade = Launch(m_pPlayer, pAttack, 0);
	if(!pBlade)
		return false;

	DVector vVel;
	vVel = pAttack->m_Aim.m_vForward * s_fStartingVelocity;
	g_pServerDE->Physics()->SetVelocity(pBlade->m_hObject, &vVel);
	return true;
}


BEGIN_CLASS(windbladeProjectile_t)
END_CLASS_DEFAULT_FLAGS(windbladeProjectile_t, CBaseClass, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(windbladeProjectile_t)


windbladeProjectile_t::windbladeProjectile_t() : CBaseClass(OT_MODEL)
{
	m_hOwner.m_hObject = 0;
	m_bExplode = true;
}


windbladeProjectile_t::~windbladeProjectile_t()
{
	if(m_bExplode)
	{
		// The engine removed the missile. It went out of the world.
		m_vPos -= m_vDir * 200.0f;
		SendExplosion(3, m_vPos, DVector(0.0f, 1.0f, 0.0f));
		DebugPrintf("tried to slide thru cracks");
	}
}


CBaseClass* LaunchWindBlade(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags)
{
	ObjectCreate create;
	*create.m_pFlags = FLAG_VISIBLE | FLAG_SOLID | FLAG_TOUCH_NOTIFY | FLAG_REMOVEIFOUTSIDE;
	create.SetFilename(g_WindBlade.m_pModels[2].m_pModel);
	create.SetSkinName(g_WindBlade.m_pModels[2].m_pSkin);
	*create.m_pPos = pAttack->m_Aim.m_vPos;
	*(Rotation*)create.m_pRotation = pAttack->m_Aim.m_rRot;
	*create.m_pScale = DVector(16.0f, 16.0f, 16.0f);
	windbladeProjectile_t *pBlade = windbladeProjectile_t::Create(&create);

	if(pBlade)
	{
		g_pPhysicsLT->SetForceIgnoreLimit(pBlade->m_hObject, 0.0f);
		g_pServerDE->SetNextUpdate(pBlade->m_hObject, WINDBLADE_UPDATE);
		g_pServerDE->SetModelAnimation(pBlade->m_hObject, (DDWORD)-1);
		g_pServerDE->SetModelLooping(pBlade->m_hObject, DFALSE);
		pBlade->m_bNearOwner = true;
		pBlade->m_hOwner.m_hObject = pPlayer->m_hObject;
		pBlade->m_Aim = pAttack->m_Aim;
		pBlade->m_SpeedTimer.Start(s_fTimeToMaxVelocity);
		pBlade->m_pWeapon = pPlayer->m_pWeapon;
		pBlade->m_pWeapon->m_Counter.Start();
		pBlade->m_vStart = pAttack->m_Aim.m_vPos;
		pBlade->m_fLastTime = g_pServerDE->GetTime();

		SoundInfo sound;
		pBlade->m_hSound = sound.PlayAttached(g_WindBlade.m_pSounds[5], pBlade->m_hObject, 0, SOUNDRADIUS_LARGE, 0);
	}

	// Retail bug: pBlade can be NULL here.
	HMESSAGEWRITE hMessage = g_pServerDE->StartSpecialEffectMessage(pBlade);
	g_pServerDE->WriteToMessageByte(hMessage, 0x40);
	g_pServerDE->WriteToMessageByte(hMessage, 3);
	g_pServerDE->EndMessage(hMessage);

	return pBlade;
}


void windbladeProjectile_t::InitialUpdate(int nType)
{
	DVector vMin, vMax;
	VEC_SET(vMin, -1.0f, -1.0f, -1.0f)
	VEC_SET(vMax, 1.0f, 1.0f, 1.0f)
	g_pServerDE->SetObjectDims(m_hObject, &vMin, &vMax);
	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4043);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0);
}


void windbladeProjectile_t::Update()
{
	float fNow = g_pServerDE->GetTime();
	float fTime = fNow - m_fLastTime;
	m_fLastTime = fNow;

	Rotation rRot;
	DVector vDir;
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vDir);
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	m_vDir = vDir;

	if(m_SpeedTimer.IsActive())
	{
		float fDone = m_SpeedTimer.GetFraction(fTime);
		float fSpeed = (s_fMaxVelocity - s_fStartingVelocity) * fDone + s_fStartingVelocity;
		vDir *= fSpeed;
		g_pServerDE->Physics()->SetVelocity(m_hObject, &vDir);
		g_pServerDE->SetObjectUserFlags(m_hObject, 1);
		if(fDone >= 0.2f)
			g_pServerDE->SetObjectUserFlags(m_hObject, 2);
	}

	g_pServerDE->SetNextUpdate(m_hObject, WINDBLADE_UPDATE);
}


void windbladeProjectile_t::TouchNotify(ObjectRef hObject, float fForce)
{
	if(!m_pWeapon)
	{
		// This is the first touch after a load.
		CPlayerObj *pOwner = CPlayerObj::FromHandle(m_hOwner.m_hObject);
		if(!pOwner)
			return;
		m_pWeapon = pOwner->m_pWeapon;
		if(!m_pWeapon)
			return;
	}

	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject)
		return;

	DDWORD dwSurface;
	g_pServerDE->GetPolyTextureFlags(info.m_hPoly, &dwSurface);
	if(dwSurface & SURF_NOIMPACT)
	{
		m_bExplode = false;
		m_pWeapon->m_Counter.Stop();
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	DVector vTravel = vPos - m_vStart;
	if(m_bNearOwner && VEC_MAG(vTravel) > 30.0f)
		m_bNearOwner = false;

	if(hObject.m_hObject == m_hOwner.m_hObject && m_bNearOwner)
	{
		g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
		return;
	}

	windbladeProjectile_t *pBlade = windbladeProjectile_t::FromHandle(hObject.m_hObject);
	if(pBlade && m_hOwner.m_hObject == pBlade->m_hOwner.m_hObject)
		return;
	if(info.m_Plane.m_Normal == g_vZero)
		return;

	if(hObject.m_hObject == g_pServerDE->GetWorldObject())
	{
		DVector vVel;
		g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
		float fSpeed = VEC_MAG(vVel);
		Normalize(&vVel);

		float fDot = VEC_DOT(info.m_Plane.m_Normal, vVel);
		if(fDot >= s_fSlideAngle)
		{
			// The angle is small. The missile slides along the surface.
			DVector vInto = info.m_Plane.m_Normal * fDot;
			VEC_SUB(vVel, vVel, vInto);

			Rotation rRot;
			DVector vRight, vUp;
			VEC_SET(vRight, vVel.z, 0.0f, -vVel.x)
			CrossVec(&vUp, &vVel, &vRight);
			rRot.Align(&vVel, &vUp);
			g_pServerDE->SetObjectRotation(m_hObject, &rRot);

			DVector vOut = DVector(vUp.x, vUp.y, vUp.z);
			vPos += vOut;
			g_pServerDE->SetObjectPos(m_hObject, &vPos);
			vVel *= fSpeed;
			g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
			g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
			return;
		}
	}

	vPos += info.m_Plane.m_Normal * 50.0f;

	CBaseClass *pHit = CBaseClass::FromHandle(info.m_hObject);
	DVector vNormal = info.m_Plane.m_Normal;
	if(pHit)
	{
		CBallBuster *pBall = CBallBuster::FromObject(pHit);
		if(pBall)
		{
			AimFrame aim;
			g_pServerDE->GetObjectRotation(m_hObject, &aim.m_rRot);
			g_pServerDE->GetObjectPos(m_hObject, &aim.m_vPos);
			g_pServerDE->GetRotationVectors(&aim.m_rRot, &aim.m_vUp, &aim.m_vRight, &aim.m_vForward);
			aim.m_vPos += aim.m_vForward * 2.0f;
			if(pBall->ReflectShot(&aim))
			{
				m_bNearOwner = false;
				g_pServerDE->SetObjectRotation(m_hObject, &aim.m_rRot);
				aim.m_vPos += aim.m_vForward * 8.0f;
				g_pServerDE->SetObjectPos(m_hObject, &aim.m_vPos);
				return;
			}
		}

		if(pHit->Unknown22())
		{
			m_pWeapon->m_Counter.OnHit(pHit);
			DamageInfo damage(g_WindBlade.GetDamage(s_fDirectMinDamage, s_fDirectMaxDamage), m_Aim.m_vForward, vPos,
								m_hObject, m_hOwner.m_hObject, 0x20, 1);
			m_pWeapon->DoDamage(pHit, &damage);
			if(!IsClassName("MidTexture", pHit->m_hObject))
				vNormal = DVector(0.0f, 1.0f, 0.0f);
		}
	}

	SendExplosion(3, vPos, vNormal);
	m_bExplode = false;

	SphereList list(&vPos, s_fPushRadius);
	HOBJECT hNear = 0;
	while(list.GetNextObject(&hNear))
	{
		if(hNear == info.m_hObject)
			continue;

		DVector vNear;
		g_pServerDE->GetObjectPos(hNear, &vNear);
		DVector vDir;
		vDir = vNear - vPos;
		float fDist = VEC_MAG(vDir);
		Normalize(&vDir);
		if(g_WindBlade.IsBlocked(vPos, vNear, hNear))
			continue;

		float fScale;
		if(fDist > s_fDamageRadius)
			fScale = 0.0f;
		else
			fScale = 1.0f - fDist / s_fDamageRadius;
		DamageInfo damage((g_WindBlade.m_fMaxDamage - g_WindBlade.m_fMinDamage) * fScale + g_WindBlade.m_fMinDamage,
							vDir, vNear, m_hObject, m_hOwner.m_hObject, 0x20, 1);

		CBaseClass *pObject = CBaseClass::FromHandle(hNear);
		if(!pObject)
			continue;

		bool bPush = false;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hNear);
		if(pPlayer)
			bPush = true;
		CBaseAI *pAI = CBaseAI::FromHandle(hNear);
		if(pAI)
		{
			bPush = (pAI->Unknown28() == true);
			pAI->Unknown24();
		}
		if(IsClassName("CBossCharacter", hNear))
			bPush = true;
		if(IsClassName("CStrongman", hNear) || IsClassName("CBallBuster", hNear) || IsClassName("CFatLady", hNear))
			bPush = false;

		if(fScale > 0.0f && !windbladeProjectile_t::FromHandle(hNear))
		{
			m_pWeapon->m_Counter.OnHit(pObject);
			m_pWeapon->DoDamage(pObject, &damage);
		}

		if(bPush && pObject->Unknown21())
		{
			fScale = 1.0f - fDist / s_fPushRadius;
			if(pPlayer)
			{
				DVector vPush = vDir * 1000.0f * fScale;
				if(vPush.y < 0.01f)
					vPush.y = 0.01f;
				pPlayer->AddVelocity(&vPush);
			}
			else
			{
				DVector vVel;
				g_pServerDE->Physics()->GetVelocity(pObject->m_hObject, &vVel);
				vVel += vDir * 500.0f * fScale;
				g_pServerDE->Physics()->SetVelocity(pObject->m_hObject, &vVel);
			}
		}
	}

	m_pWeapon->m_Counter.Stop();
	g_pServerDE->RemoveObject(m_hObject);
}


void windbladeProjectile_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner.m_hObject);
	m_Aim.Save(hWrite);
	g_pServerDE->WriteToMessageByte(hWrite, m_bExplode);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	m_SpeedTimer.Save(hWrite);
	g_pServerDE->WriteToMessageByte(hWrite, m_bNearOwner);
}


void windbladeProjectile_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hOwner.m_hObject = hObject;
	m_Aim.Load(hRead);
	m_bExplode = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);
	m_SpeedTimer.Load(hRead);
	m_bNearOwner = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_pWeapon = 0;
}
