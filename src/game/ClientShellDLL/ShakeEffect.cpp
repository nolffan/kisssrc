// ShakeEffect.cpp -- see ShakeEffect.h
//
// cshell.dll 0x20052f10 to 0x20052fa0.

#include "ShakeEffect.h"
#include "CameraStates.h"

static ShakeCreator	g_Shakes;
static SfxRegister	g_RegisterShakes(SFX_SHAKE, &g_Shakes);


ShakeCreator::ShakeCreator()
{
}


void ShakeCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos;
	g_pClientDE->ReadFromMessageVector(hMessage, &vPos);
	float fSize = g_pClientDE->ReadFromMessageFloat(hMessage);
	ShakeCamera(&vPos, fSize);
}
