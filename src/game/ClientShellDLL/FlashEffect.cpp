// FlashEffect.cpp -- a copy of a model that flashes three times, again and again.
//
// See FlashEffect.h.

#include <string.h>
#include "FlashEffect.h"

typedef char CheckFlashEffect[sizeof(FlashEffect) == 0x3c ? 1 : -1];

#define FLASH_TIME			0.25f
#define FLASH_PAUSE			2.0f
#define FLASH_NEXT			0.15f		// of FLASH_PAUSE
#define FLASH_RADIUS		80.0f

static FlashEffectCreator	g_FlashEffects;											// 0x201bf7e8
static SfxRegister			g_RegisterFlashEffects(SFX_FLASH, &g_FlashEffects);		// 0x201bf7e0


FlashEffectCreator::~FlashEffectCreator()
{
}


// Retail does not delete the effect if the list is full.
void FlashEffectCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	FlashEffect *pEffect = new FlashEffect(object);
	if(pEffect && m_List.AddItem(pEffect))
		g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
}


void FlashEffectCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		FlashEffect *pEffect = m_List.GetItem(i);
		if(pEffect)
			pEffect->Update(fTime);
	}
}


void FlashEffectCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		FlashEffect *pEffect = m_List.GetItem(i);
		if(pEffect && pEffect->m_hObject == object.m_hObject)
		{
			m_List.DeleteItem(i);
			return;
		}
	}
}


FlashEffect::FlashEffect(ObjectRef object)
{
	m_hObject = object.m_hObject;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_MODEL;
	create.m_Flags = FLAG_VISIBLE;
	g_pClientDE->GetObjectScale(m_hObject, &create.m_Scale);
	g_pClientDE->GetObjectPos(m_hObject, &create.m_Pos);
	g_pClientDE->GetObjectRotation(m_hObject, &create.m_Rotation);
	strcpy(create.m_Filename, (char*)g_pClientDE->GetModelUnknown_0xc(m_hObject));
	create.m_Flags = g_pClientDE->GetObjectFlags(m_hObject) | FLAG_NOLIGHT;
	create.m_Flags2 = g_pClientDE->GetObjectFlags2(m_hObject);
	m_hModel = MakeObject(&create);
	m_Timer.Start(0.001f);

	create.Clear();
	create.m_ObjectType = OT_LIGHT;
	create.m_Flags = 0;
	g_pClientDE->GetObjectPos(m_hObject, &create.m_Pos);
	m_hLight = MakeObject(&create);
	if(m_hLight)
	{
		g_pClientDE->SetLightRadius(m_hLight, 0.0f);
		g_pClientDE->SetObjectColor(m_hLight, 0.0f, 0.0f, 0.0f, 0.0f);
	}
}


FlashEffect::~FlashEffect()
{
	DELETE_OBJECT(m_hModel);
	DELETE_OBJECT(m_hLight);
}


void FlashEffect::Update(float fTime)
{
	if(m_Timer.IsActive())
	{
		if(m_Timer.IsDone(fTime))
		{
			m_FlashTimer.Start(FLASH_TIME);
			m_Timer.Start(FLASH_PAUSE);
			m_nFlashes = 2;
		}
		else if(m_nFlashes > 0 && m_Timer.GetFraction() > FLASH_NEXT)
		{
			m_nFlashes--;
			m_FlashTimer.Start(FLASH_TIME);
			m_Timer.Start(FLASH_PAUSE);
		}
	}

	float fAlpha = 1.0f;
	float fRadius = 0.0f;
	DVector vColor;
	vColor.Init(0.0f, 0.0f, 0.0f);
	if(m_FlashTimer.UpdateActive(fTime))
	{
		float fFraction = m_FlashTimer.GetFraction();
		float fLeft = m_FlashTimer.GetFractionLeft();
		fAlpha = fFraction * fFraction;
		fRadius = fLeft * FLASH_RADIUS;
		float fColor = (fLeft + 1.0f) * 0.5f;
		vColor.Init(fColor, fColor, fColor);
		DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_hLight);
		g_pClientDE->SetObjectFlags(m_hLight, dwFlags | FLAG_VISIBLE);
	}
	else
	{
		DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_hLight);
		g_pClientDE->SetObjectFlags(m_hLight, dwFlags & ~FLAG_VISIBLE);
	}

	g_pClientDE->SetObjectColor(m_hObject, 0.0f, 0.0f, 0.0f, fAlpha);
	if(m_hLight)
	{
		g_pClientDE->SetLightRadius(m_hLight, fRadius);
		g_pClientDE->SetObjectColor(m_hLight, vColor.x, vColor.y, vColor.z, 0.0f);
	}
}
