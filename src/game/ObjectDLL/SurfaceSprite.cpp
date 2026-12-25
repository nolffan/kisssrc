// SurfaceSprite.cpp -- the sprites on the surfaces of the level.
//
// object.lto 0x10102130 to 0x101024b0. The name is ours.

#include "BaseClass.h"
#include "Gib.h"
#include "IndexFile.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "Random.h"

#define SPRITE_UPDATE_TIME	0.05f

// A sprite that becomes black and goes away. No function makes one: the clients
// do this now (AddSurfaceSprite). The size is 0x5c.
class CSurfaceSprite : public CBaseClass
{
	public:

						CSurfaceSprite()	{m_fFadeTime = 1.0f; m_fStartTime = 0.0f;}

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10102250
		virtual void	InitialUpdate(int nType);						// 0x101022a0
		virtual void	Update();										// 0x101022d0

		float			m_fFadeTime;		// +0x54
		float			m_fStartTime;		// +0x58
};


BEGIN_CLASS(CSurfaceSprite)
END_CLASS_DEFAULT_FLAGS(CSurfaceSprite, CBaseClass, NULL, NULL, CF_HIDDEN)


void CSurfaceSprite::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	pCreate->m_pStruct->m_ObjectType = OT_SPRITE;
	*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_SPRITE_REMOVE | FLAG_ROTATEABLESPRITE;
	float fScale = Random(0.1f, 0.15f);
	VEC_SET(*pCreate->m_pScale, fScale, fScale, fScale);
}


void CSurfaceSprite::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


void CSurfaceSprite::Update()
{
	float fTime = g_pServerDE->GetTime() - m_fStartTime;
	if(fTime >= m_fFadeTime)
	{
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	g_pServerDE->SetObjectColor(m_hObject, 0.0f, 0.0f, 0.0f, 1.0f - fTime / m_fFadeTime);
	g_pServerDE->SetNextUpdate(m_hObject, SPRITE_UPDATE_TIME);
}


void AddSurfaceSprite(HPOLY hPoly, DVector *pNormal, DDWORD dwFlags, DVector *pPos, char *pSprite)
{
	if(hPoly == (HPOLY)INVALID_HPOLY || !dwFlags || !pSprite)
		DebugPrintf("AddSurfaceSprite: Invalid parameters.");

	ObjectMessage msg(0);
	msg.WriteByte(2);
	msg.WriteByte((DBYTE)g_pSpriteIndices->FindName(pSprite));
	msg.WriteDWord((DDWORD)hPoly);
	msg.WriteVector(*pPos);
	msg.WriteCompVector(*pNormal);
	msg.SendSFX(*pPos);
}
