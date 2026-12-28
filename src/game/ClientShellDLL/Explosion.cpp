// Explosion.cpp -- the explosions, and the effects of the hits of some weapons.
//
// See Explosion.h.

#include <stdio.h>
#include "Explosion.h"
#include "ClientShell.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "Sound.h"
#include "WeaponType.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#endif

typedef char CheckWindRing[sizeof(WindRing) == 0x1b8 ? 1 : -1];
typedef char CheckWindBolt[sizeof(WindBolt) == 0xa4 ? 1 : -1];
typedef char CheckWindSphere[sizeof(WindSphere) == 0x298 ? 1 : -1];
typedef char CheckWindExplosion[sizeof(WindExplosion) == 0x48 ? 1 : -1];
typedef char CheckFreezeRing[sizeof(FreezeRing) == 0xec ? 1 : -1];

#define SMOKE_SPRITE		"sprites/particles/smoke.spr"
#define EXPLOSION_SOUND		"sounds/explosions/explosion1.wav"

#define NUM_SPARKS			20
#define WIND_TIME			0.5f

extern float	g_fWindBladeDamageRadius;	// 0x20112cf8
extern float	g_fWindBladePushRadius;		// 0x20112cfc

static ExplosionCreator	g_Explosions;												// 0x201bf7d0
static SfxRegister		g_RegisterExplosions(SFX_EXPLOSION, &g_Explosions);			// 0x201bf7c8


ExplosionCreator::~ExplosionCreator()
{
}


void ExplosionCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vNormal;
	char nType = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->ReadFromMessageVector(hMessage, &vPos);
	g_pClientDE->ReadFromMessageVector(hMessage, &vNormal);
	Add(object, nId, nType, vPos, vNormal);
}


void ExplosionCreator::Create(char nType, DVector vPos, DVector vNormal)
{
	ObjectRef object;
	Add(object, 0, nType, vPos, vNormal);
}


void ExplosionCreator::Add(ObjectRef &object, DBYTE nId, ...)
{
	va_list args;
	va_start(args, nId);
	DVector vPos, vNormal;
	char nType = va_arg(args, char);
	VEC_COPY(vPos, va_arg(args, DVector));
	VEC_COPY(vNormal, va_arg(args, DVector));

	switch(nType)
	{
		case EXPLOSION_FIREBALL:
		{
			SoundInfo sound;
			sound.Play3D(EXPLOSION_SOUND, &vPos, 0, 1, 0);
			TimedEffect *pEffect = new Fireball(vPos, vNormal);
			if(!pEffect)
				return;
			if(!m_List.AddItem(pEffect))
			{
				delete pEffect;
				return;
			}
			// Retail has no break here.
		}

		case EXPLOSION_SMOKE:
		{
			SoundInfo sound;
			sound.Play3D(EXPLOSION_SOUND, &vPos, 0, 2, 0);
			TimedEffect *pEffect = new SmokeExplosion(vPos, vNormal);
			if(!pEffect)
				return;
			if(!m_List.AddItem(pEffect))
				delete pEffect;
			break;
		}

		case EXPLOSION_WIND:
		{
			SoundInfo sound;
			sound.Play3D("sounds/weapons/windblade/explode.wav", &vPos, 0, 2, 0);
			TimedEffect *pEffect = new WindExplosion(vPos, vNormal);
			if(!pEffect)
				return;
			if(!m_List.AddItem(pEffect))
				delete pEffect;
			break;
		}
	}
}


void ExplosionCreator::Update(float fTime)
{
	for(int i=0; i < MAX_EXPLOSIONS; i++)
	{
		TimedEffect *pEffect = m_List.GetItem(i);
		if(pEffect && !pEffect->Update(fTime))
			m_List.DeleteItem(i);
	}
}


TimedEffect::TimedEffect()
{
}


TimedEffect::~TimedEffect()
{
}


bool TimedEffect::Update(float fTime)
{
	return m_Timer.IsDone(fTime) ? 0 : 1;
}


// Gives a rotation with pNormal as the forward direction, and its vectors.
static void GetNormalRotation(DVector *pNormal, Rotation *pRot, DVector *pForward, DVector *pUp, DVector *pRight)	// 0x20077ba0
{
	Rotation rRot;
	DVector vUp;
	if(pNormal->y == 1.0f || pNormal->y == -1.0f)
	{
		VEC_SET(vUp, 1.0f, 0.0f, 0.0f);
	}
	else
	{
		VEC_SET(vUp, pNormal->z, 0.0f, -pNormal->x);
	}

	DVector vForward;
	vForward.x = -(vUp.z * pNormal->y);
	vForward.z = vUp.x * pNormal->y;
	vForward.y = vUp.z * pNormal->x - vUp.x * pNormal->z;
	rRot.Align(&vForward, &vUp);

	DVector vRight;
	rRot.GetVectors(&vRight, &vUp, &vForward);
	*pRot = rRot;
	*pForward = vRight;
	*pUp = vUp;
	*pRight = vForward;
}


Fireball::Fireball(DVector vPos, DVector vNormal)
{
	vPos.x += Random(-40.0f, 40.0f);
	vPos.y += Random(40.0f, 80.0f);
	vPos.z += Random(-40.0f, 40.0f);

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE;
	sprintf(create.m_Filename, "sprites/particles/explode.spr");
	m_hObject = MakeObject(&create);
	g_pClientDE->SetObjectPos(m_hObject, &vPos);

	m_fScale = Random(1.0f, 2.0f);
	SetObjectScale(m_hObject, m_fScale, m_fScale, m_fScale);
	m_Timer.Start(0.58f);
}


Fireball::~Fireball()
{
	DeleteHooked(m_hObject.m_hObject);
}


bool Fireball::Update(float fTime)
{
	if(!TimedEffect::Update(fTime))
		return false;

	float fFraction = m_Timer.GetFraction();
	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 1.0f - fFraction);
	return true;
}


SmokeExplosion::SmokeExplosion(DVector vPos, DVector vNormal)
{
	m_hLight = 0;
	if(vNormal.x == g_vZero.x && vNormal.y == g_vZero.y && vNormal.z == g_vZero.z)
	{
		VEC_COPY(vNormal, g_vUp);
	}

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE;
	sprintf(create.m_Filename, SMOKE_SPRITE);
	m_hObject = MakeObject(&create);
	g_pClientDE->SetObjectPos(m_hObject, &vPos);

	m_pFireball = new Fireball(vPos, vNormal);
	SetObjectScale(m_pFireball->m_hObject, 0.65f, 0.65f, 0.65f);
	DVector vFirePos = vPos;
	vFirePos.y = vPos.y + 25.0f;
	g_pClientDE->SetObjectPos(m_pFireball->m_hObject, &vFirePos);

	create.Clear();
	create.m_ObjectType = OT_LIGHT;
	create.m_Flags = FLAG_VISIBLE;
	sprintf(create.m_Filename, SMOKE_SPRITE);
	m_hLight = MakeObject(&create);
	g_pClientDE->SetObjectPos(m_hLight, &vPos);
	g_pClientDE->SetLightRadius(m_hLight, 256.0f);
	g_pClientDE->SetObjectColor(m_hLight, 1.0f, 0.8f, 0.7f, 0.0f);
	m_bLit = false;

	for(int i=0; i < NUM_SPARKS; i++)
	{
		SparkSpawn spark;
		spark.m_vPos = vPos;
		spark.m_vDir = vNormal;
		spark.Spread(60.0f, 60.0f, 60.0f);
		spark.m_fTime = Random(1.0f, 1.75f);
		spark.m_fHalfWidth = Random(0.5f, 1.0f);
		spark.m_fSpeed = Random(250.0f, 400.0f);
		spark.m_fLength = Random(3.0f, 5.0f);
		spark.Create(true);
	}

	m_Timer.Start(2.0f);
	DVector vColor;
	VEC_SET(vColor, 0.9647f, 0.9372f, 0.5019f);
	g_pClientShell->AddFlash(&vPos, 600.0f, vColor, 1.0f);
}


SmokeExplosion::~SmokeExplosion()
{
	DELETE_OBJECT(m_hObject);
	DELETE_OBJECT(m_hLight);
	if(m_pFireball)
	{
		delete m_pFireball;
		m_pFireball = 0;
	}
}


bool SmokeExplosion::Update(float fTime)
{
	if(!TimedEffect::Update(fTime))
		return false;

	float fFraction = m_Timer.GetFraction();
	float fLeft = 1.0f - fFraction;
	float fScale = fFraction * 10.0f;
	SetObjectScale(m_hObject, fScale, fScale, fScale);
	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, fLeft);

	if(m_hLight)
	{
		fLeft = fLeft * fLeft * fLeft;
		g_pClientDE->SetLightRadius(m_hLight, fLeft * 384.0f);
		fLeft = (fLeft + 1.0f) * 0.5f;
		g_pClientDE->SetLightColor(m_hLight, fLeft, fLeft, fLeft);
		if(m_bLit)
			DeleteHooked(m_hLight.m_hObject);
		m_bLit = true;
	}

	if(m_pFireball && !m_pFireball->Update(fTime))
	{
		delete m_pFireball;
		m_pFireball = 0;
	}
	return true;
}


FreezeRing::FreezeRing(DVector vPos, DVector vNormal, float fSize)
{
	m_vPos = vPos;
	m_fSize = fSize;

	for(int i=0; i < NUM_FREEZE_SPRITES; i++)
	{
		ObjectCreateStruct create;
		create.m_ObjectType = OT_SPRITE;
		create.m_Flags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | 0x10;
		sprintf(create.m_Filename, "sprites/weapons/zerocannon/zerofreeze.spr");
		m_Sprites[i].SetObject(MakeObject(&create));
		m_Sprites[i].m_fPitch = 0.0f;
		m_Sprites[i].m_fYaw = i * (360.0f / NUM_FREEZE_SPRITES);
	}
	m_Timer.Start(10.0f);
}


FreezeRing::~FreezeRing()
{
	for(int i=0; i < NUM_FREEZE_SPRITES; i++)
		DestroyObject(m_Sprites[i].m_hObject.m_hObject);
}


bool FreezeRing::Update(float fTime)
{
	if(!TimedEffect::Update(fTime))
		return false;

	for(int i=0; i < NUM_FREEZE_SPRITES; i++)
	{
		if(m_Sprites[i].m_hObject)
			m_Sprites[i].Update(m_vPos, m_fSize, fTime, m_Timer.GetFraction());
	}
	return true;
}


void FreezeSprite::Update(DVector vPos, float fSize, float fTime, float fFraction)
{
	Rotation rRot;
	m_fYaw += fTime * 450.0f;
	g_pClientDE->EulerRotateY(&rRot, DEG_TO_RAD(m_fYaw));
	m_fPitch -= fTime * 20.0f;
	if(m_fPitch <= -90.0f)
		g_pClientDE->EulerRotateX(&rRot, DEG_TO_RAD(m_fPitch + 90.0f));
	else
		g_pClientDE->EulerRotateX(&rRot, DEG_TO_RAD(m_fPitch));
	g_pClientDE->SetObjectRotation(m_hObject, &rRot);

	DVector vForward;
	rRot.GetForward(&vForward);
	DVector vMove = vForward * 20.0f;
	vPos += vMove * fSize;
	g_pClientDE->SetObjectPos(m_hObject, &vPos);
	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, (1.0f - -(m_fPitch * (1.0f/90.0f))) * 0.9f);
	SetObjectScale(m_hObject, fSize * 0.2f, fSize * 0.2f, fSize * 0.2f);
}


WindExplosion::WindExplosion(DVector vPos, DVector vNormal)
{
	if(vNormal == g_vZero)
		vNormal = g_vUp;

	m_pSphere = 0;
	m_pRing = 0;
	m_vPos = vPos;
	m_bLit = false;
	m_vNormal = vNormal;
	memset(m_bActive, true, sizeof(m_bActive));

	DVector vColor;
	VEC_SET(vColor, 0.596f, 0.8666f, 0.9568f);
	g_pClientShell->AddFlash(&vPos, g_fWindBladeDamageRadius * 8.0f, vColor, 2.0f);
}


WindExplosion::~WindExplosion()
{
	DELETE_OBJECT(m_hLight);
	if(m_pRing)
	{
		delete m_pRing;
		m_pRing = 0;
	}
	if(m_pSphere)
	{
		delete m_pSphere;
		m_pSphere = 0;
	}
}


bool WindExplosion::Update(float fTime)
{
	if(m_bActive[WINDPART_LIGHT])
		m_bActive[WINDPART_LIGHT] = UpdateLight(fTime);
	if(m_bActive[WINDPART_RING])
		m_bActive[WINDPART_RING] = UpdateRing(fTime);
	if(m_bActive[WINDPART_SPHERE])
		m_bActive[WINDPART_SPHERE] = UpdateSphere(fTime);
	if(!m_bActive[WINDPART_LIGHT] && !m_bActive[WINDPART_RING] && !m_bActive[WINDPART_SPHERE])
		return false;
	return true;
}


bool WindExplosion::UpdateLight(float fTime)
{
	if(!m_hLight)
	{
		ObjectCreateStruct create;
		create.Clear();
		create.m_ObjectType = OT_LIGHT;
		create.m_Flags = FLAG_VISIBLE;
		sprintf(create.m_Filename, SMOKE_SPRITE);
		m_hLight = MakeObject(&create);
		g_pClientDE->SetObjectPos(m_hLight, &m_vPos);
		g_pClientDE->SetLightRadius(m_hLight, g_fWindBladeDamageRadius);
		g_pClientDE->SetObjectColor(m_hLight, 1.0f, 1.0f, 1.0f, 0.0f);
	}

	if(m_bLit)
	{
		DeleteHooked(m_hLight.m_hObject);
		return false;
	}
	m_bLit = true;
	return true;
}


bool WindExplosion::UpdateRing(float fTime)
{
	if(!m_pRing)
		m_pRing = new WindRing(m_vPos, m_vNormal, g_fWindBladePushRadius);

	if(m_pRing)
	{
		if(!m_pRing->Update(fTime))
		{
			delete m_pRing;
			m_pRing = 0;
			return false;
		}
		return true;
	}
	return false;
}


bool WindExplosion::UpdateSphere(float fTime)
{
	if(!m_pSphere)
		m_pSphere = new WindSphere(m_vPos, m_vNormal, g_fWindBladeDamageRadius);

	if(m_pSphere)
	{
		if(!m_pSphere->Update(fTime))
		{
			delete m_pSphere;
			m_pSphere = 0;
			return false;
		}
		return true;
	}
	return false;
}


WindRing::WindRing(DVector vPos, DVector vNormal, float fRadius)
{
	m_vPos = vPos;
	m_vNormal = vNormal;
	m_fRadius = fRadius;
	m_fAngle = Random(0.0f, 359.0f);
	m_Strip.SetMax(32);
	m_Strip.SetSprite(g_WindBlade.m_pSprites[4]);
	m_Timer.Start(WIND_TIME);
}


WindRing::~WindRing()
{
	m_Strip.Clear();
}


bool WindRing::Update(float fTime)
{
	if(m_Timer.IsDone(fTime))
		return false;

	float fFraction = m_Timer.GetFraction();
	m_Strip.DeleteAll();
	float fAlpha = (1.0f - fFraction) * 0.5f;
	m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);

	m_fAngle -= fTime * 420.0f;
	while(m_fAngle < 0.0f)
		m_fAngle += 360.0f;

	StripRing start, end;
	float fRadius = fFraction * m_fRadius * 1.25f;
	start.Set(m_vPos, m_vNormal, fRadius, fRadius, m_fAngle);
	end = start;
	end.m_vCenter = m_vPos + m_vNormal * 20.0f;
	end.m_fWidth = end.m_fHeight = fRadius * 1.2f;
	m_Strip.AddCylinder(&start, &end);

	HLOCALOBJ hStrip = m_Strip.m_hStrip;
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hStrip);
	g_pClientDE->SetObjectFlags(hStrip, dwFlags | 0x10);
	dwFlags = g_pClientDE->GetObjectFlags2(hStrip);
	g_pClientDE->SetObjectFlags2(hStrip, dwFlags | 0x10);
	g_pClientDE->SetObjectPos(hStrip, &m_vPos);
	return true;
}


WindSphere::WindSphere(DVector vPos, DVector vNormal, float fRadius)
{
	m_Unknown1c = 0;
	m_vPos = vPos;
	m_vNormal = vNormal;
	m_fRadius = fRadius;
	m_Timer.Start(WIND_TIME);

	m_Outer.Create(12, 12, g_WindBlade.m_pSprites[3]);
	HLOCALOBJ hSphere = m_Outer.m_hObject;
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hSphere);
	g_pClientDE->SetObjectFlags(hSphere, dwFlags | 0x10);
	m_Outer.m_fTurn = Random(0.0f, 359.0f);
	m_Outer.m_fRepeatU = 3.0f;
	m_Outer.m_fRepeatV = 1.0f;
	m_Outer.m_fStart = 0.5f;

	m_Inner.Create(12, 12, "sprites/beams/ticklerhead.spr");
	hSphere = m_Inner.m_hObject;
	dwFlags = g_pClientDE->GetObjectFlags(hSphere);
	g_pClientDE->SetObjectFlags(hSphere, dwFlags | 0x10);
	m_Inner.m_fTurn = Random(0.0f, 359.0f);
	m_Inner.m_fRepeatU = 3.0f;
	m_Inner.m_fRepeatV = 1.0f;
	m_Inner.m_fStart = 0.5f;

	for(int i=0; i < NUM_SPHERE_BOLTS; i++)
		m_SphereBolts[i].m_pLightning = 0;
}


// Retail does not delete the Lightning objects.
WindSphere::~WindSphere()
{
	m_Outer.Remove();
	m_Inner.Remove();
	for(int i=0; i < NUM_SPHERE_BOLTS; i++)
	{
		if(m_SphereBolts[i].m_pLightning)
		{
			m_SphereBolts[i].m_pLightning->Remove();
			m_SphereBolts[i].m_pLightning = 0;
		}
	}
}


bool WindSphere::Update(float fTime)
{
	float fFraction = m_Timer.GetFraction(fTime);
	if(fFraction == 1.0f)
		return false;

	float fLeft = m_Timer.GetFractionLeft();
	m_Outer.m_Color.m_Color[3] = fLeft;
	m_Outer.m_Color.m_Color[0] = 1.0f;
	m_Outer.m_Color.m_Color[1] = 1.0f;
	m_Outer.m_Color.m_Color[2] = 1.0f;
	m_Outer.m_fTurn -= fTime * 420.0f;
	while(m_Outer.m_fTurn < 0.0f)
		m_Outer.m_fTurn += 360.0f;
	float fMove = fTime + fTime;
	m_Outer.m_fU -= fMove;
	while(m_Outer.m_fU < 0.0f)
		m_Outer.m_fU += 1.0f;

	DVector vScale;
	vScale.x = vScale.y = vScale.z = (fFraction * 0.75f + 0.25f) * m_fRadius;
	m_Outer.Update(m_vPos, m_vNormal, vScale);

	m_Inner.m_Color.m_Color[0] = 1.0f;
	m_Inner.m_Color.m_Color[1] = 1.0f;
	m_Inner.m_Color.m_Color[2] = 1.0f;
	m_Inner.m_Color.m_Color[3] = fLeft * 0.25f;
	m_Inner.m_fTurn -= fTime * 210.0f;
	while(m_Inner.m_fTurn < 0.0f)
		m_Inner.m_fTurn += 360.0f;
	m_Inner.m_fU -= fMove;
	while(m_Inner.m_fU < 0.0f)
		m_Inner.m_fU += 1.0f;

	float fRadius = (fFraction * 0.95f + 0.15f) * m_fRadius;
	for(int i=0; i < NUM_SPHERE_BOLTS; i++)
	{
		SphereBolt *pBolt = &m_SphereBolts[i];
		if(pBolt->m_pLightning)
		{
			if(pBolt->m_Timer.IsDone(fTime))
			{
				pBolt->m_pLightning->Remove();
				pBolt->m_pLightning = 0;
			}
			else
				pBolt->m_pLightning->Update(fTime, &m_vPos, &pBolt->m_vEnd);
		}
#ifdef KISSSRC_MODERN
		else if(Random(0.0f, 1.0f) < ModernChance(0.5f, fTime))
#else
		else if(RandomInt(2) == 0)
#endif
		{
			float fAngle = Random(0.0f, 359.0f);
			DVector vUp = m_Outer.m_Frame.m_vUp * fRadius * SinDegrees(fAngle);
			pBolt->m_vEnd = m_vPos + m_Outer.m_Frame.m_vRight * fRadius * CosDegrees(fAngle) + vUp;

			pBolt->m_pLightning = new Lightning;
			pBolt->m_pLightning->SetSprite("sprites/weapons/windblade/windlightning.spr", 16, 16);
			pBolt->m_pLightning->Create(&m_vPos, &pBolt->m_vEnd);
			pBolt->m_pLightning->SetOffset(0.025f, 0.075f);
			pBolt->m_pLightning->m_fMinLength = 16.0f;
			pBolt->m_pLightning->m_fWidth = 8.0f;
			pBolt->m_Timer.Start(0.1f);
		}
	}
	return true;
}


WindBolt::WindBolt(float fTime, DVector vPos, DVector vNormal, float fDist)
{
	ObjectCreateStruct create;
	create.m_ObjectType = OT_SPRITE;
	create.m_Flags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | 0x10 | FLAG_NOLIGHT;
	sprintf(create.m_Filename, "sprites/weapons/windblade/windburst.spr");
	m_hObject = MakeObject(&create);

	vPos.y += Random(-24.0f, 24.0f);
	float fMoveTime = fTime * 0.2f;
	m_Timer.Start(fTime - fMoveTime);
	m_MoveTimer.Start(fMoveTime);
	m_vPos = vPos;
	m_vNormal = vNormal;
	m_fDist = fDist;
	m_fAngle = (float)RandomInt(360);
	m_fTilt = (float)RandomInt(90);
	m_Unknown54 = 0;
	GetNormalRotation(&vNormal, &m_Rot, &m_vForward, &m_vUp, &m_vRight);
	m_pLightning = 0;
}


WindBolt::~WindBolt()
{
	DestroyObject(m_hObject.m_hObject);
	if(m_pLightning)
	{
		m_pLightning->Remove();
		m_pLightning = 0;
	}
}


bool WindBolt::Update(float fTime, float fFraction)
{
	Rotation rRot = m_Rot;
	g_pClientDE->RotateAroundAxis(&rRot, &m_vUp, DEG_TO_RAD(-m_fTilt));
	m_fAngle += fTime * 300.0f;
	g_pClientDE->RotateAroundAxis(&rRot, &m_vRight, DEG_TO_RAD(m_fAngle));

	DVector vDir;
	rRot.GetForward(&vDir);
	g_pClientDE->SetObjectRotation(m_hObject, &rRot);
	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, (1.0f - fFraction) * 0.25f);

	if(m_MoveTimer.UpdateActive(fTime))
	{
		float fMove = m_MoveTimer.GetFraction();
		DVector vPos;
		vPos = m_vPos + vDir * ((m_fDist - 2.0f) * fMove + 2.0f);
		g_pClientDE->SetObjectPos(m_hObject, &vPos);

		DVector vScale;
		vScale.z = 1.0f;
		vScale.x = vScale.y = (fMove * 1.5f + 0.1f) * (m_fDist * 0.005f);
		g_pClientDE->SetObjectScale(m_hObject, &vScale);
		return true;
	}

	if(m_Timer.IsDone(fTime))
		return false;

	DVector vPos;
	vPos = m_vPos + vDir * m_fDist;
	g_pClientDE->SetObjectPos(m_hObject, &vPos);
	if(m_pLightning)
	{
		if(m_LightningTimer.IsDone(fTime))
		{
			m_pLightning->Remove();
			m_pLightning = 0;
			return true;
		}
		m_pLightning->Update(fTime, &vPos, &m_vPos);
	}
	return true;
}
