// Effect.cpp -- the effect that owns an object, and the list of effects.
//
// cshell.dll 0x20075950 to 0x20075a80 and 0x20075dd0 to 0x20076310. The names
// are ours.

#include "Effect.h"
#include "ObjectCreate.h"
#include "StrCopy.h"


Effect::~Effect()
{
}


ObjectEffect::ObjectEffect(ObjectRef &object)
{
	SetObject(object);
}


ObjectEffect::~ObjectEffect()
{
	DeleteObject();
}


void ObjectEffect::SetObject(ObjectRef &object)
{
	m_Object.m_hObject = object.m_hObject;
}


void ObjectEffect::DeleteObject()
{
	if(m_Object.m_hObject)
		DeleteHooked(m_Object.m_hObject);
}


EffectList::EffectList(int nMax)
{
	if(nMax < 1)
		nMax = 1;
	else if(nMax > 10000)
		nMax = 10000;
	m_List.SetMax(nMax);
}


EffectList::~EffectList()
{
}


void EffectList::Update(float fTime)
{
	g_TickCounters.Start(g_nParticleTicks);

	for(int i=0; i < m_List.m_nItems; i++)
	{
		m_List.m_pItems[i]->Update(fTime);
		if(m_List.m_pItems[i]->IsDone())
		{
			m_List.DeleteItem(i);
			i--;
		}
	}

	g_TickCounters.Stop(g_nParticleTicks);
}


bool EffectList::Add(Effect *pEffect)
{
	if(!pEffect)
		return false;

	if(m_List.AddItem(pEffect))
		return true;

	delete pEffect;
	return false;
}


void EffectList::DeleteAll()
{
	m_List.DeleteAll();
}


bool EffectList::IsFull()
{
	return m_List.m_nItems >= m_List.m_nMax;
}


EffectFiles::EffectFiles()
{
	m_Filename[0] = 0;
	m_SkinName[0] = 0;
	m_vUnknown20c.Init();
	m_vUnknown218.Init(1.0f, 1.0f, 1.0f);
	m_Unknown224 = 1.0f;
	m_vPos.Init();
}


ModelEffect::ModelEffect(ObjectRef &object) : ObjectEffect(object)
{
}


ModelEffect::~ModelEffect()
{
}


ModelEffect* CreateModelEffect(EffectFiles *pFiles)
{
	ObjectCreate create(OT_MODEL);
	create.SetPos(pFiles->m_vPos);
	*create.m_pFlags = FLAG_VISIBLE;
	create.SetFilename(pFiles->m_Filename);
	create.SetSkinName(pFiles->m_SkinName);

	ObjectRef object = CreateObject(&create);
	if(!object.m_hObject)
		return 0;

	return new ModelEffect(object);
}


bool ModelEffect::IsDone()
{
	return false;
}


void ModelEffect::Update(float fTime)
{
}
