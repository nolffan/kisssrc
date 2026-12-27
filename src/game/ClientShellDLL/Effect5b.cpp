// Effect5b.cpp -- see Effect5b.h
//
// cshell.dll 0x2004d7d0 to 0x2004d890.

#include "Effect5b.h"

static Effect5bCreator	g_Effect5b;
static SfxRegister		g_RegisterEffect5b(SFX_5B, &g_Effect5b);


Effect5bCreator::Effect5bCreator()
{
}


void Effect5bCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
}


void Effect5bCreator::Update(float fTime)
{
	UpdateObject(fTime);
}


void Effect5bCreator::OnObjectRemove(ObjectRef &object)
{
	if(object.m_hObject == m_Object.m_hObject)
		m_Object.m_hObject = 0;
}


void Effect5bCreator::Clear()
{
	m_Object.m_hObject = 0;
}


void Effect5bCreator::UpdateObject(float fTime)
{
}
