// TorchFire.cpp -- see TorchFire.h
//
// cshell.dll 0x2005a180 to 0x2005ab20.

#include "TorchFire.h"
#include "ParticleSpawn.h"
#include "Print.h"
#include "Random.h"

static TorchFireCreator	g_TorchFires;
static SfxRegister		g_RegisterTorchFires(SFX_TORCH, &g_TorchFires);
static SfxRegister		g_RegisterColoredTorchFires(SFX_TORCHCOLORED, &g_TorchFires);


void TorchFireCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vColor, vEndColor;

	if(!object.m_hObject)
		return;

	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	char *pSprite = g_pSpriteIndices->GetName(nSprite);
	float fScale = g_pClientDE->ReadFromMessageFloat(hMessage) * 1.1f;
	if(nId == SFX_TORCH)
	{
		VEC_SET(vColor, 1.0f, 1.0f, 1.0f);
		VEC_SET(vEndColor, 1.0f, 1.0f, 1.0f);
	}
	else
	{
		DBYTE r = g_pClientDE->ReadFromMessageByte(hMessage);
		DBYTE g = g_pClientDE->ReadFromMessageByte(hMessage);
		DBYTE b = g_pClientDE->ReadFromMessageByte(hMessage);
		VEC_SET(vColor, (float)r * (1.0f/255.0f), (float)g * (1.0f/255.0f), (float)b * (1.0f/255.0f));
		r = g_pClientDE->ReadFromMessageByte(hMessage);
		g = g_pClientDE->ReadFromMessageByte(hMessage);
		b = g_pClientDE->ReadFromMessageByte(hMessage);
		VEC_SET(vEndColor, (float)r * (1.0f/255.0f), (float)g * (1.0f/255.0f), (float)b * (1.0f/255.0f));
	}
	if(!pSprite)
	{
		if(nId == SFX_TORCH)
			ConsolePrintf("CTorch indexes a sprite name that is invalid.  Check SpriteIndices.txt.");
		else
			ConsolePrintf("CTorchColored indexes a sprite name that is invalid.  Check SpriteIndices.txt.");
		return;
	}

	TorchFire *pTorch = new TorchFire(object, fScale, &vColor, &vEndColor, pSprite);
	if(pTorch)
	{
		if(!m_List.AddItem(pTorch))
			delete pTorch;
	}
}


void TorchFireCreator::Update(float fTime)
{
	if(m_nFrame == g_nFrame)
		return;
	m_nFrame = g_nFrame;
	g_TickCounters.Start(g_nTorchTicks);
	for(int i=0; i < m_List.m_nItems; i++)
		m_List.m_pItems[i]->Update(fTime);
	g_TickCounters.Stop(g_nTorchTicks);
}


void TorchFireCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		if(object.m_hObject == m_List.m_pItems[i]->m_Torch.m_hObject)
		{
			m_List.m_pItems[i]->OnRemove();
			m_List.DeleteItem(i);
		}
	}
}


TorchFire::TorchFire(ObjectRef &object, float fScale, DVector *pColor, DVector *pEndColor, char *pSprite) : ObjectEffect(object)
{
	m_Torch.m_hObject = object.m_hObject;
	g_pClientDE->GetObjectPos(m_Torch.m_hObject, &m_vPos);
	m_bFirst = true;
	m_fScale = fScale;
	m_fDist = 8.0f;
	VEC_COPY(m_vColor, *pColor);
	VEC_COPY(m_vEndColor, *pEndColor);
	CopySpriteName(m_Sprite, pSprite);
}


TorchFire::~TorchFire()
{
	m_Object.m_hObject = 0;
	OnRemove();
}


void TorchFire::Update(float fTime)
{
	DVector vPos;
	float fFraction, fLeft;

	g_pClientDE->GetObjectPos(m_Torch.m_hObject, &m_vPos);
	if(m_bFirst == true)
	{
		m_Tracker.Init(&m_vPos, m_fDist, 0.05f);
		m_bFirst = false;
	}
	m_Tracker.Move(&m_vPos, fTime);
	if(g_pClientDE->GetObjectUserFlags(m_Torch.m_hObject))
	{
		while(m_Tracker.GetNext(&vPos, &fFraction, &fLeft) == true)
		{
			vPos.x = Random(-3.0f, 3.0f) + m_vPos.x;
			vPos.y = Random(-2.0f, 2.0f) + m_vPos.y;
			vPos.z = Random(-3.0f, 3.0f) + m_vPos.z;
			AddFlame(&vPos);
		}
	}
}


bool TorchFire::IsDone()
{
	return false;
}


// RETAIL BUG: it does not use the end color.
void TorchFire::AddFlame(DVector *pPos)
{
	FlameSpawn spawn;

	spawn.m_fTime = Random(m_fScale * 0.75f, m_fScale);
	VEC_COPY(spawn.m_vPos, *pPos);
	VEC_SET(spawn.m_vVel, 0.0f, Random(15.0f, 30.0f), 0.0f);
	VEC_INIT(spawn.m_vAccel);
	spawn.m_fEndAlpha = 0.0f;
	spawn.m_pSprite = m_Sprite;
	float fScale = m_fScale * 0.75f;
	fScale = Random(fScale * 0.1f, fScale * 0.15f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.25f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	VEC_COPY(spawn.m_vColor, m_vColor);
	VEC_COPY(spawn.m_vEndColor, m_vEndColor);
	spawn.m_dwFlags = 0x210;
	Particle *pParticle = spawn.Create(0);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}


void TorchFire::OnRemove()
{
}
