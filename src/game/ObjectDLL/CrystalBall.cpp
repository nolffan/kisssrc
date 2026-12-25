// CrystalBall.cpp -- CrystalBall, the ball of Raven.
//
// object.lto 0x10038c10 to 0x10038ec0.

#include "CrystalBall.h"
#include "ObjectCreate.h"
#include "PropReader.h"


BEGIN_CLASS(CrystalBall)
	ADD_STRINGPROP_FLAG(EnvMapTexture, "textures/metal.dtx", 0)
	ADD_BOOLPROP_FLAG(GouraudShade, 1, 0)
	ADD_BOOLPROP_FLAG(NoLight, 0, 0)
	ADD_BOOLPROP_FLAG(Scroll, 0, 0)
END_CLASS_DEFAULT_FLAGS(CrystalBall, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


CrystalBall::CrystalBall(DBYTE nType) : CBaseClass(nType)
{
}


void CrystalBall::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_ENVIRONMENTMAP | FLAG_REALLYCLOSE;
	pCreate->SetFilename("models/player/raven/ravenball.abc");
	pCreate->SetSkinName("skins/player/raven/raventable.dtx");

	PropReader prop;

	char *pEnvMap;
	prop.GetString(&pEnvMap, "EnvMapTexture");
	pCreate->SetEnvMapName(pEnvMap);

	bool bGouraud = false;
	prop.GetByte((DBYTE*)&bGouraud, "GouraudShade");
	if(bGouraud == true)
		*pCreate->m_pFlags |= FLAG_MODELGOURAUDSHADE;

	bool bNoLight = false;
	prop.GetByte((DBYTE*)&bNoLight, "NoLight");
	if(bNoLight == true)
		*pCreate->m_pFlags |= FLAG_NOLIGHT;

	bool bScroll = false;
	prop.GetByte((DBYTE*)&bScroll, "Scroll");
	if(bScroll == true)
		*pCreate->m_pFlags2 |= 0x20;
}


void CrystalBall::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


void CrystalBall::Update()
{
	DRotation rot;
	g_pServerDE->GetObjectRotation(m_hObject, &rot);
	g_pServerDE->EulerRotateY(&rot, g_pServerDE->GetFrameTime() * MATH_CIRCLE);
	g_pServerDE->SetObjectRotation(m_hObject, &rot);
	SetNextUpdate(0.001f);
}
