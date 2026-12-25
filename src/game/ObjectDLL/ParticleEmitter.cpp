// ParticleEmitter.cpp -- CParticleEmitter, an object that emits sprites.
//
// object.lto 0x10049530 to 0x1004a190.

#include <string.h>
#include "ParticleEmitter.h"
#include "IndexFile.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "Rotation.h"


BEGIN_CLASS(CParticleEmitter)
	ADD_STRINGPROP_FLAG(SpriteName, "sprites/", 0)
	ADD_REALPROP_FLAG(StartScale, 0.1f, 0)
	ADD_REALPROP_FLAG(EndScale, 0.33f, 0)
	ADD_BOOLPROP_FLAG(SaturationBlend, 0, 0)
	ADD_REALPROP_FLAG(ParticleLifeTime, 1.0f, 0)
	ADD_REALPROP_FLAG(StartAlpha, 1.0f, 0)
	ADD_REALPROP_FLAG(EndAlpha, 1.0f, 0)
	ADD_REALPROP_FLAG(StartRadius, 0.0f, PF_RADIUS)
	ADD_REALPROP_FLAG(MinEmissionTime, 0.05f, 0)
	ADD_REALPROP_FLAG(MaxEmissionTime, 0.05f, 0)
	ADD_REALPROP_FLAG(SpreadDist, 64.0f, PF_HIDDEN | 0x1000)
	ADD_REALPROP_FLAG(Spread, 90.0f, PF_FIELDOFVIEW)
	ADD_REALPROP_FLAG(MinVelocity, 100.0f, 0)
	ADD_REALPROP_FLAG(MaxVelocity, 100.0f, 0)
	ADD_ROTATIONPROP_FLAG(GravityDir, 0)  // 0.0f 0.0f 0.0f
	ADD_REALPROP_FLAG(GravityVelocity, -50.0f, 0)
	ADD_BOOLPROP_FLAG(StartOn, 1, 0)
	ADD_BOOLPROP_FLAG(Oriented, 0, 0)
END_CLASS_DEFAULT_FLAGS(CParticleEmitter, CBaseClass, NULL, NULL, 0)


// The code of the special effect: the emitter.
#define SFX_PARTICLEEMITTER		0x37			// name ours


void CParticleEmitter::SetOn(bool bOn)
{
	m_bOn = bOn;
	g_pServerDE->SetObjectUserFlags(m_hObject, bOn ? 1 : 0);
}


bool CParticleEmitter::IsOn()
{
	return m_bOn;
}


static NamedList<CParticleEmitter>	s_List(32);		// 0x10154110


static void AddToList(CParticleEmitter *pItem)
{
	s_List.Add(pItem);
}


CParticleEmitter::CParticleEmitter()
{
	m_bOn = true;
}


CParticleEmitter::~CParticleEmitter()
{
}


void CParticleEmitter::PreCreate(ObjectCreate *pCreate, int nType)
{
	*pCreate->m_pFlags |= FLAG_FORCECLIENTUPDATE;

	if(nType == 1 || nType == 2)
	{
		PropReader prop;
		char *pName;
		prop.GetString(&pName, "Name");
		if(pName && pName[0])
		{
			strncpy(m_Name, pName, sizeof(m_Name)-1);
			m_Name[sizeof(m_Name)-1] = 0;
		}
		else
		{
			PrintAll("CParticleEmitter has no name!");
			*pCreate->m_pUnknown04 |= 2;
		}
		prop.GetByte((DBYTE*)&m_bOn, "StartOn");
	}
}


void CParticleEmitter::InitialUpdate(int nType)
{
	AddToList(this);
	SetClipToFlags(0);
	SetClipFlags(0);

	if(nType == 3)
		return;

	char *pSprite = 0;
	float fStartScale = 0.1f;
	float fEndScale = 0.33f;
	bool bBlend = false;
	float fLifetime = 1.0f;
	float fMinTime = 0.05f;
	float fMaxTime = 0.05f;
	float fSpread = 90.0f;
	float fMinVel = 100.0f;
	float fMaxVel = 100.0f;
	float fGravityVel = -50.0f;
	Rotation gravityRot;
	bool bOriented = false;
	float fStartRadius = 0.0f;
	float fStartAlpha = 1.0f;
	float fEndAlpha = 0.0f;
	char sprite[256];

	PropReader prop;
	prop.GetString(&pSprite, "SpriteName");
	strncpy(sprite, pSprite, sizeof(sprite)-1);
	sprite[sizeof(sprite)-1] = 0;
	prop.GetFloat(&fStartScale, "StartScale");
	prop.GetFloat(&fEndScale, "EndScale");
	prop.GetByte((DBYTE*)&bBlend, "SaturationBlend");
	prop.GetFloat(&fLifetime, "ParticleLifeTime");
	prop.GetFloat(&fMinTime, "MinEmissionTime");
	prop.GetFloat(&fMaxTime, "MaxEmissionTime");
	prop.GetFloat(&fSpread, "Spread");
	fSpread = DEG_TO_RAD(fSpread);
	prop.GetFloat(&fMinVel, "MinVelocity");
	prop.GetFloat(&fMaxVel, "MaxVelocity");
	prop.GetFloat(&fGravityVel, "GravityVelocity");
	prop.GetFloat(&fStartRadius, "StartRadius");
	prop.GetFloat(&fStartAlpha, "StartAlpha");
	prop.GetFloat(&fEndAlpha, "EndAlpha");
	prop.GetRotation(&gravityRot, "GravityDir");

	DVector vUp, vRight, vGravity, vForward;
	g_pServerDE->GetRotationVectors(&gravityRot, &vUp, &vRight, &vGravity);
	VEC_MULSCALAR(vGravity, vGravity, fGravityVel);

	DRotation rot;
	g_pServerDE->GetObjectRotation(m_hObject, &rot);
	g_pServerDE->GetRotationVectors(&rot, &vUp, &vRight, &vForward);
	prop.GetByte((DBYTE*)&bOriented, "Oriented");

	ObjectMessage msg(this);
	msg.WriteByte(SFX_PARTICLEEMITTER);
	msg.WriteByte(g_pSpriteIndices->FindName(sprite));
	msg.WriteFloat(fStartScale);
	msg.WriteFloat(fEndScale);
	msg.WriteByte(bBlend);
	msg.WriteFloat(fLifetime);
	msg.WriteFloat(fMinTime);
	msg.WriteFloat(fMaxTime);
	msg.WriteFloat(fSpread);
	msg.WriteFloat(fMinVel);
	msg.WriteFloat(fMaxVel);
	msg.WriteCompVector(vForward);
	msg.WriteVector(vGravity);
	msg.WriteByte(bOriented);
	msg.WriteFloat(fStartRadius);
	msg.WriteFloat(fStartAlpha);
	msg.WriteFloat(fEndAlpha);

	SetOn(m_bOn);
}
