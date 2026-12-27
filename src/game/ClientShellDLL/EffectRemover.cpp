// EffectRemover.cpp -- see EffectRemover.h
//
// cshell.dll 0x2005eb70 to 0x2005ec00.

#include "EffectRemover.h"

static EffectRemover		g_EffectRemover;
static SfxRegister		g_RegisterEffectRemover(SFX_REMOVEEFFECTS, &g_EffectRemover);


EffectRemover::EffectRemover()
{
}


void EffectRemover::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(object.m_hObject)
		OnSfxObjectDelete(object);
}
