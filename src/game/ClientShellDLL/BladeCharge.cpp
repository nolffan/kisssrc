// BladeCharge.cpp -- see BladeCharge.h
//
// cshell.dll 0x2003ce60 to 0x2003d6a0.

#include <math.h>
#include "BladeCharge.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "Random.h"

static BladeChargeCreator	g_BladeCharges;										// 0x20128730
static SfxRegister			g_RegisterBladeCharges(SFX_BLADECHARGE, &g_BladeCharges);


void BladeChargeCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	BladeCharge *pCharge = new BladeCharge(object);
	if(pCharge)
	{
		if(!m_List.AddItem(pCharge))
			delete pCharge;
	}
}


void BladeChargeCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		if(m_List.m_pItems[i]->IsDone() == true)
		{
			m_List.DeleteItem(i);
			i--;
		}
		else
			m_List.m_pItems[i]->Update(fTime);
	}
}


void BladeChargeCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		if(object.m_hObject == m_List.m_pItems[i]->m_hMaster)
			m_List.DeleteItem(i);
	}
}


BladeCharge::BladeCharge(ObjectRef &object) : ObjectEffect(object)
{
	m_bFirst = true;
	m_hMaster = object.m_hObject;
	m_fEndTime = g_pClientDE->GetTime() + 1.0f;

	DVector vPos;
	g_pClientDE->GetObjectPos(object.m_hObject, &vPos);

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_SPRITE;
	create.SetFilename("sprites/flares/redflare.spr");
	*create.m_pFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY | FLAG_NOLIGHT;
	create.SetPos(vPos);
	m_hFlare = CreateObject(&create);
	m_fAngle = 0.0f;
	m_fAngleSpeed = MATH_PI;
}


BladeCharge::~BladeCharge()
{
	m_Object.m_hObject = 0;
	DeleteFlare();
}


void BladeCharge::Update(float fTime)
{
	DVector vPos;
	DRotation rot;
	g_pClientDE->GetModelNodeTransform(m_hMaster, "node_rhand", &vPos, &rot);

	if(m_bFirst == true)
	{
		m_Tracker.Init(&vPos, 2.0f, 0.05f);
		m_bFirst = false;
	}

	DVector vPoint;
	float fFraction, fLeft;
	m_Tracker.Move(&vPos, fTime);
	while(m_Tracker.GetNext(&vPoint, &fFraction, &fLeft) == true)
	{
		vPoint.x = Random(-4.0f, 4.0f) + vPos.x;
		vPoint.y = Random(-4.0f, 4.0f) + vPos.y;
		vPoint.z = Random(-4.0f, 4.0f) + vPos.z;
		AddFlame(&vPoint);
	}

	if(m_hFlare)
	{
		m_fAngle += fTime * m_fAngleSpeed;
		g_pClientDE->SetObjectColor(m_hFlare, 1.0f, 1.0f, 1.0f, (float)sin(m_fAngle));
		g_pClientDE->SetObjectPos(m_hFlare, &vPos);
	}
}


bool BladeCharge::IsDone()
{
	if(g_pClientDE->GetTime() > m_fEndTime)
		return true;
	return false;
}


void BladeCharge::AddFlame(DVector *pPos)
{
	FlameSpawn spawn;

	spawn.m_fTime = Random(0.35f, 0.55f);
	spawn.m_fEndAlpha = 0.0f;
	VEC_COPY(spawn.m_vPos, *pPos);
	VEC_INIT(spawn.m_vVel);
	VEC_SET(spawn.m_vAccel, 0.0f, 50.0f, 0.0f);
	spawn.m_pSprite = "sprites/flares/redflare.spr";
	float fScale = Random(0.3f, 0.35f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.5f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	spawn.m_dwFlags = FLAG_SPRITECHROMAKEY | FLAG_NOLIGHT;

	Particle *pParticle = spawn.Create(0);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}


void BladeCharge::DeleteFlare()
{
	if(m_hFlare)
	{
		g_pClientDE->DeleteObject(m_hFlare);
		m_hFlare = 0;
	}
}
