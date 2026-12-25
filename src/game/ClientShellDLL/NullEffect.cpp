// NullEffect.cpp -- see NullEffect.h
//
// cshell.dll 0x20073960 to 0x20073d30.

#include "NullEffect.h"

static NullEffectCreator	g_NullEffects;
static SfxRegister			g_RegisterNullEffects(SFX_NULL, &g_NullEffects);


NullEffect::NullEffect(ObjectRef &object) : ObjectEffect(object)
{
}


NullEffect::~NullEffect()
{
}


bool NullEffect::Read(HMESSAGEREAD hMessage)
{
	return true;
}


void NullEffect::Update(float fTime)
{
}


bool NullEffect::IsDone()
{
	return false;
}
