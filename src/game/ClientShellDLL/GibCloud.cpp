// GibCloud.cpp -- see GibCloud.h
//
// cshell.dll 0x20060340 to 0x20060a90.

#include "GibCloud.h"
#include "Canvas.h"
#include "GoreSetting.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "Rotation.h"

GibCloudCreator		g_GibClouds;
static SfxRegister	g_RegisterGibClouds(SFX_GIBCLOUD, &g_GibClouds);


void GibCloudCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vMin, vMax;

	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageVector(hMessage, &vMin);
	g_pClientDE->ReadFromMessageVector(hMessage, &vMax);
	float fScale = g_pClientDE->ReadFromMessageFloat(hMessage);
	CreateCloud(&vPos, &vMin, &vMax, fScale);
}


void GibCloudCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		m_List.m_pItems[i]->Update(fTime);
		if(m_List.m_pItems[i]->IsDone() == true)
		{
			m_List.DeleteItem(i);
			i--;
		}
	}
}


// The counter does not stop if there is no cloud.
void GibCloudCreator::CreateCloud(DVector *pPos, DVector *pMin, DVector *pMax, float fScale)
{
	DVector vSize;

	g_TickCounters.Start(g_nGibCloudTicks);
#ifdef KISSSRC_MODERN
	if(!GORE_LEVEL())
	{
		g_TickCounters.Stop(g_nGibCloudTicks);
		return;
	}
#else
	if(!GORE_LEVEL())
		return;
#endif

	VEC_MULSCALAR(*pMin, *pMin, fScale);
	VEC_MULSCALAR(*pMax, *pMax, fScale);
	VEC_SUB(vSize, *pMax, *pMin);
	VEC_ADD(*pPos, *pPos, *pMin);
	int nSprites = (int)(fScale * 8.0f);
	if(nSprites > 8)
		nSprites = 8;
	else if(nSprites < 4)
		nSprites = 4;
	if(m_List.m_nItems >= MAX_GIBCLOUDS)
		return;

	GibCloud *pCloud = new GibCloud(pPos, &vSize, fScale, nSprites);
	if(pCloud)
		m_List.AddItem(pCloud);
	g_TickCounters.Stop(g_nGibCloudTicks);
}


GibCloud::GibCloud(DVector *pPos, DVector *pSize, float fScale, int nSprites)
{
	Rotation rot;
	m_pCanvas = CreateCanvas(pPos, &rot, "sprites/surface/splat1.spr", 0x211, DrawCanvas, 48);
	if(!m_pCanvas)
		return;

	MistSpawn spawn;
	spawn.m_fAlpha = 1.0f;
	spawn.m_fEndAlpha = 0.0f;
	VEC_INIT(spawn.m_vVel);
	VEC_INIT(spawn.m_vAccel);
	for(; nSprites > 0; nSprites--)
	{
		spawn.m_vPos.x = Random(0.0f, pSize->x) + pPos->x;
		spawn.m_vPos.y = Random(0.0f, pSize->y) + pPos->y;
		spawn.m_vPos.z = Random(0.0f, pSize->z) + pPos->z;
		int nRandom = RandomInt(0, 99);
		if(nRandom < 33)
			spawn.m_pSprite = "sprites/surface/splat1.spr";
		else if(nRandom < 66)
			spawn.m_pSprite = "sprites/surface/splat2.spr";
		else
			spawn.m_pSprite = "sprites/surface/splat3.spr";
		spawn.m_fTime = Random(0.0f, 0.5f) + 0.25f;
		float fSize = Random(0.5f, 1.5f) * fScale;
		VEC_SET(spawn.m_vScale, fSize, fSize, fSize);
		fSize *= 0.5f;
		VEC_SET(spawn.m_vEndScale, fSize, fSize, fSize);
		CanvasSprite *pSprite = (CanvasSprite*)spawn.Create(m_pCanvas);
		if(pSprite)
			m_pCanvas->Add(pSprite);
	}
}


inline GibCloud::~GibCloud()
{
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


void GibCloud::Update(float fTime)
{
	if(m_pCanvas)
		m_pCanvas->Update(fTime);
}


bool GibCloud::IsDone()
{
	if(!m_pCanvas)
		return true;
	return m_pCanvas->GetCount() <= 0 ? true : false;
}
