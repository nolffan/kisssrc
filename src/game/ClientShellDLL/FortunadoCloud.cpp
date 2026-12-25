// FortunadoCloud.cpp -- see FortunadoCloud.h
//
// cshell.dll 0x2004d030 to 0x2004d7d0.

#include "FortunadoCloud.h"
#include "MotionMath.h"
#include "Particle.h"
#include "Random.h"

static FortunadoCloudCreator	g_FortunadoClouds;
static SfxRegister				g_RegisterFortunadoClouds(SFX_FORTUNADOCLOUD, &g_FortunadoClouds);


void FortunadoCloudCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	switch(g_pClientDE->ReadFromMessageByte(hMessage))
	{
		case 1:
		{
			DVector vPos;
			g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
			AddCloud(&vPos);
			break;
		}
		case 2:
			if(m_Smokes.m_nItems < MAX_FORTUNADOSMOKES)
				m_Smokes.AddItem(new FortunadoSmoke(object));
			break;
	}
}


void FortunadoCloudCreator::Update(float fTime)
{
	for(int i=0; i < m_Smokes.m_nItems; i++)
		m_Smokes.m_pItems[i]->Update(fTime);
	m_Effects.Update(fTime);
}


void FortunadoCloudCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < m_Smokes.m_nItems; i++)
	{
		FortunadoSmoke *pSmoke = m_Smokes.m_pItems[i];
		if(pSmoke && pSmoke->m_Object.m_hObject == object.m_hObject)
		{
			m_Smokes.DeleteItem(i);
			i--;
		}
	}
}


void FortunadoCloudCreator::Clear()
{
	m_Smokes.DeleteAll();
	m_Effects.DeleteAll();
}


void FortunadoCloudCreator::AddCloud(DVector *pPos)
{
	for(int i=0; i < 30; i++)
	{
		DVector vDir;
		RandomDirection(&vDir);
		float fDist = Random(20.0f, 40.0f);
		DVector vPos, vVel;
		VEC_MULSCALAR(vPos, vDir, fDist);
		VEC_ADD(vPos, vPos, *pPos);
		VEC_MULSCALAR(vVel, vDir, 100.0f);

		FadeVisualInfo visual;
		visual.m_vScale = g_vOne;
		visual.m_vEndScale = g_vOne;
		visual.m_fAlpha = 0.5f;
		visual.m_fEndAlpha = 0.0f;
		visual.m_bLoop = false;
		visual.SetFilename("sprites\\particles\\fortunadocloud.spr");
		visual.m_fTime = 2.0f;
		Visual *pVisual = CreateFadeVisual(&visual);

		BlendMotionInfo motion;
		motion.m_vPos = vPos;
		motion.m_vVel = vVel;
		motion.m_vEndVel = vVel;
		motion.m_fTime = 2.0f;
		Particle *pParticle = CreateParticle(CreateBlendMotion(&motion), pVisual, 0);
		if(pParticle)
			m_Effects.Add(pParticle);
	}
}


FortunadoSmoke::FortunadoSmoke(ObjectRef &object) : ObjectEffect(object)
{
	DVector vPos;
	g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
	m_Tracker.Init(&vPos, 12.0f, 0.2f);
}


FortunadoSmoke::~FortunadoSmoke()
{
}


void FortunadoSmoke::Update(float fTime)
{
	DVector vPos, vPoint;
	float fFraction, fLeft;

	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	m_Tracker.Move(&vPos, fTime);
	while(m_Tracker.GetNext(&vPoint, &fFraction, &fLeft) == true)
	{
		SmokeSpawn spawn;
		VEC_COPY(spawn.m_vPos, vPoint);
		spawn.m_vScale.z = spawn.m_vScale.y = spawn.m_vScale.x = 0.3f;
		spawn.m_vEndScale.z = spawn.m_vEndScale.y = spawn.m_vEndScale.x = 0.3f;
		Particle *pParticle = spawn.Create(0);
		if(pParticle)
			AddEffect(pParticle);
	}
}


bool FortunadoSmoke::IsDone()
{
	return false;
}
