// ParticleSystem.cpp -- CParticleSystem, an object that emits particles.
//
// object.lto 0x1004a190 to 0x1004ad10.

#include "ParticleSystem.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"


BEGIN_CLASS(CParticleSystem)
	ADD_BOOLPROP_FLAG(StartOn, 1, 0)
	ADD_LONGINTPROP_FLAG(ParticleFlags, 0, 0)
	ADD_REALPROP_FLAG(BurstWait, 0.0f, 0)
	ADD_REALPROP_FLAG(ParticlesPerSecond, 0.0f, 0)
	ADD_REALPROP_FLAG(EmissionRadius, 0.0f, PF_RADIUS)
	ADD_REALPROP_FLAG(MinimumVelocity, 0.0f, 0)
	ADD_REALPROP_FLAG(MaximumVelocity, 0.0f, 0)
	ADD_REALPROP_FLAG(VelocityOffset, 0.0f, 0)
	ADD_REALPROP_FLAG(ParticleLifetime, 5.0f, 0)
	ADD_REALPROP_FLAG(ParticleRadius, 1000.0f, 0)
	ADD_REALPROP_FLAG(ParticleGravity, -500.0f, 0)
	ADD_REALPROP_FLAG(RotationVelocity, 0.0f, 0)
	ADD_STRINGPROP_FLAG(TextureName, "SpecialFX\\ParticleTextures\\particle.dtx", 0)
	ADD_COLORPROP_FLAG(Color1, 255.0f, 255.0f, 255.0f, 0)
	ADD_COLORPROP_FLAG(Color2, 255.0f, 0.0f, 0.0f, 0)
END_CLASS_DEFAULT_FLAGS(CParticleSystem, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


// The code of the special effect: the particle system.
#define SFX_PARTICLESYSTEM		0x26			// name ours

#define USERFLAG_PARTICLES_ON	2				// name ours

static NamedList<CParticleSystem>	s_List(64);		// 0x10154128


static void AddToList(CParticleSystem *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CParticleSystem *pItem)		// 0x1004ace0
{
	if(pName && pItem)
		return stricmp(pName, pItem->m_Name) == 0;
	return false;
}


CParticleSystem* CParticleSystem::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static ResetFunction	s_Reset(ClearList);		// 0x10154120


CParticleSystem::CParticleSystem()
{
	m_nFlags = 0;
	m_fBurstWait = 0.0f;
	m_fPerSecond = 0.0f;
	m_fEmissionRadius = 0.0f;
	m_fMinVel = 0.0f;
	m_fMaxVel = 0.0f;
	m_fVelOffset = 0.0f;
	m_fLifetime = 0.0f;
	m_fRadius = 1000.0f;
	m_fGravity = -500.0f;
	m_fRotationVel = 0.0f;
	m_Texture[0] = 0;
	m_bOn = true;
	m_vColor1.x = m_vColor1.y = m_vColor1.z = 0.0f;
	m_vColor2.x = m_vColor2.y = m_vColor2.z = 0.0f;
}


CParticleSystem::~CParticleSystem()
{
}


void CParticleSystem::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1 || nType == 2)
	{
		*pCreate->m_pFlags = FLAG_FULLPOSITIONRES | FLAG_FORCECLIENTUPDATE;

		PropReader prop;
		char *pText;
		prop.GetByte(&m_bOn, "StartOn");
		prop.GetLong(&m_nFlags, "ParticleFlags");
		prop.GetFloat(&m_fBurstWait, "BurstWait");
		prop.GetFloat(&m_fPerSecond, "ParticlesPerSecond");
		prop.GetFloat(&m_fEmissionRadius, "EmissionRadius");
		prop.GetFloat(&m_fMinVel, "MinimumVelocity");
		prop.GetFloat(&m_fMaxVel, "MaximumVelocity");
		prop.GetFloat(&m_fVelOffset, "VelocityOffset");
		prop.GetFloat(&m_fLifetime, "ParticleLifetime");
		prop.GetVector(&m_vColor1, "Color1");
		prop.GetVector(&m_vColor2, "Color2");
		prop.GetFloat(&m_fRadius, "ParticleRadius");
		prop.GetFloat(&m_fGravity, "ParticleGravity");
		prop.GetFloat(&m_fRotationVel, "RotationVelocity");

		prop.GetString(&pText, "TextureName");
		if(!pText)
		{
			PrintAll("Invalid texture name specified for %s", pCreate->m_pName);
			return;
		}
		CopyPathName(m_Texture, pText);

		prop.GetString(&pText, "Name");
		if(pText)
		{
			strncpy(m_Name, pText, sizeof(m_Name)-1);
			m_Name[sizeof(m_Name)-1] = 0;
		}
		else
			PrintAll("CParticleSystem has no name!");
	}
}


void CParticleSystem::InitialUpdate(int nType)
{
	AddToList(this);

	if(nType == 3)
		return;

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	DDWORD dwFlags = m_bOn ? USERFLAG_PARTICLES_ON : 0;
	g_pServerDE->SetObjectUserFlags(m_hObject, dwFlags);

	ObjectMessage msg(this);
	msg.WriteByte(SFX_PARTICLESYSTEM);
	msg.WriteVector(m_vColor1);
	msg.WriteVector(m_vColor2);
	msg.WriteDWord(m_nFlags);
	msg.WriteFloat(m_fBurstWait);
	msg.WriteFloat(m_fPerSecond);
	msg.WriteFloat(m_fEmissionRadius);
	msg.WriteFloat(m_fMinVel);
	msg.WriteFloat(m_fMaxVel);
	msg.WriteFloat(m_fVelOffset);
	msg.WriteFloat(m_fLifetime);
	msg.WriteFloat(m_fRadius);
	msg.WriteFloat(m_fGravity);
	msg.WriteFloat(m_fRotationVel);
	msg.WriteString(m_Texture);
	msg.SetSFXMessage();
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CParticleSystem::Stop()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, 0);
	m_bOn = false;
}


void CParticleSystem::Start()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, USERFLAG_PARTICLES_ON);
	m_bOn = true;
}


void CParticleSystem::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	if(g_pServerDE && hWrite)
		g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
}


void CParticleSystem::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	if(g_pServerDE && hRead)
		m_bOn = g_pServerDE->ReadFromMessageByte(hRead);
}
