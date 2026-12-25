// Leak.cpp -- see Leak.h
//
// cshell.dll 0x20073d30 to 0x20074950.

#include "Leak.h"
#include "ClientGlobals.h"
#include "FormatName.h"
#include "MapErrors.h"
#include "MotionMath.h"
#include "Random.h"

static LeakCreator	g_Leaks;
static SfxRegister	g_RegisterLeaks(SFX_LEAK, &g_Leaks);


Leak::Leak(ObjectRef &object) : ObjectEffect(object)
{
	m_Puffs.Create(400);
	m_bError = false;
}


Leak::~Leak()
{
	m_Puffs.DeleteAll();
}


bool Leak::Read(HMESSAGEREAD hMessage)
{
	DVector vDir;

	g_pClientDE->ReadFromMessageVector(hMessage, &m_vPos);
	g_pClientDE->ReadFromMessageVector(hMessage, &vDir);
	m_fSpeed = g_pClientDE->ReadFromMessageFloat(hMessage);
	if(m_fSpeed < 0.01f)
		m_fSpeed = 0.01f;
	m_fSpread = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fInterval = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fPuffTime = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fRise = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_Sprite.Set(g_pClientDE->ReadFromMessageString(hMessage));
	m_fScale = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_bUnlit = g_pClientDE->ReadFromMessageByte(hMessage);
	m_Rot.Align(&vDir, &g_vUp);
	m_Time.Add(RandomOffset(m_fInterval, 0.0f));
	return true;
}


Leak* CreateLeak(LeakInfo *pInfo, DVector *pDir)
{
	ObjectCreate create((DBYTE)0);

	*create.m_pFlags = FLAG_VISIBLE;
	ObjectRef object(CreateObject(&create));
	if(!object.m_hObject)
		return 0;

	Leak *pLeak = new Leak(object);
	pLeak->SetInfo(pInfo);
	pLeak->SetDir(pDir);
	return pLeak;
}


void Leak::SetInfo(LeakInfo *pInfo)
{
	m_vPos = pInfo->m_vPos;
	m_fSpeed = pInfo->m_fSpeed;
	m_fSpread = pInfo->m_fSpread;
	m_fInterval = 6.0f / m_fSpeed / ((m_fSpread < 1.0f) ? 1.0f : m_fSpread);
}


void Leak::SetRotation(DRotation *pRot)
{
	ROT_COPY(m_Rot, *pRot);
}


void Leak::SetDir(DVector *pDir)
{
	m_Rot.Align(pDir, &g_vUp);
}


void Leak::SetPos(DVector *pPos)
{
	m_vPos = *pPos;
}


void Leak::Update(float fTime)
{
	float fLeft;

	m_Time.Add(fTime);
	bool bOn = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject) != 0;
	while(m_Time.Take(m_fInterval, &fLeft) == true)
	{
		if(bOn)
		{
			Rotation rot;
			DVector vDir;
			RandomizeRotation(&m_Rot, &rot, m_fSpread);
			rot.GetForward(&vDir);
			AddPuff(&vDir, fLeft);
		}
	}

	for(int i=0; i < m_Puffs.m_nItems; i++)
	{
		Particle *pPuff = m_Puffs.m_pItems[i];
		pPuff->Update(fTime);
		if(pPuff->IsDone())
		{
			m_Puffs.DeleteItem(i);
			i--;
		}
	}
}


bool Leak::IsDone()
{
	return false;
}


void Leak::AddPuff(DVector *pDir, float fTime)
{
	Random();
	FadeVisualInfo visual;
	float fScale = m_fScale;
	VEC_SET(visual.m_vScale, fScale, fScale, fScale);
	visual.m_vPos = m_vPos;
	visual.m_bLoop = true;
	memcpy(visual.m_Filename, m_Sprite.m_Text, sizeof(visual.m_Filename));
	if(m_bUnlit == 1)
		visual.m_dwFlags |= 0x10;
	visual.m_vEndScale = visual.m_vScale;
	visual.m_fAlpha = 1.0f;
	visual.m_fEndAlpha = 0.0f;
	visual.m_fTime = RandomOffset(0.4f, -0.8f) * m_fPuffTime;
	Visual *pVisual = CreateFadeVisual(&visual);
	if(!pVisual)
	{
		if(!m_bError)
		{
			FormatName error("Could not create particles for CLeak.  Sprite name was \"%s\"", m_Sprite.m_Text);
			AddMapError(error.m_Text);
			m_bError = true;
		}
		return;
	}

	BlendMotionInfo motion;
	motion.m_vPos = m_vPos;
	motion.m_vVel = *pDir;
	motion.m_fTime = visual.m_fTime;
	VEC_MULSCALAR(motion.m_vVel, motion.m_vVel, m_fSpeed);
	VEC_MULSCALAR(motion.m_vEndVel, motion.m_vVel, 0.75f);
	motion.m_vEndVel.y += m_fRise;
	Particle *pPuff = CreateParticle(CreateBlendMotion(&motion), pVisual, 0);
	if(pPuff)
	{
		pPuff->Update(fTime);
		if(!m_Puffs.AddItem(pPuff))
			delete pPuff;
	}
}
