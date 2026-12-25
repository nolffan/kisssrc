// DemoPlayerModel.cpp -- CDemoPlayerModel, a player that is made of 15 parts.
//
// object.lto 0x100d7d80 to 0x100d81d0.

#include "DemoPlayerModel.h"
#include "BaseAI.h"
#include "ObjectCreate.h"

static char s_PartModels[NUM_DEMOPARTS][64] =
{
	"models/player/demon_waist.abc",
	"models/player/demon_Torso.abc",
	"models/player/demon_Head.abc",
	"models/player/demon_L_Uparm.abc",
	"models/player/demon_L_Forearm.abc",
	"models/player/demon_L_Hand.abc",
	"models/player/demon_R_Uparm.abc",
	"models/player/demon_R_Forearm.abc",
	"models/player/demon_R_Hand.abc",
	"models/player/demon_L_Thigh.abc",
	"models/player/demon_L_Calf.abc",
	"models/player/demon_L_Foot.abc",
	"models/player/demon_R_Thigh.abc",
	"models/player/demon_R_Calf.abc",
	"models/player/demon_R_Foot.abc",
};

// The nodes of the parts. No function uses the table, so it cannot be static.
char	g_DemoPartNodes[NUM_DEMOPARTS][16] =					// 0x10141780
{
	"waist",
	"torso",
	"head",
	"L_Uparm",
	"L_Forearm",
	"L_Hand",
	"R_Uparm",
	"R_Forearm",
	"R_Hand",
	"L_Thigh",
	"L_Calf",
	"L_Foot",
	"R_Thigh",
	"R_Calf",
	"R_Foot"
};

BEGIN_CLASS(CDemoPlayerModel)
END_CLASS_DEFAULT(CDemoPlayerModel, CBaseClass, NULL, NULL)


CDemoPlayerModel::CDemoPlayerModel(DBYTE nType) : CBaseClass(nType)
{
	m_Unknowncc = 0;
	for(int i=0; i < NUM_DEMOPARTS; i++)
	{
		m_hParts[i] = 0;
		m_hAttachments[i] = 0;
	}
}


CDemoPlayerModel::~CDemoPlayerModel()
{
	for(int i=0; i < NUM_DEMOPARTS; i++)
	{
		g_pServerDE->RemoveObject(m_hParts[i]);
		if(m_hAttachments[i])
			g_pServerDE->RemoveAttachment(m_hAttachments[i]);
	}
}


void CDemoPlayerModel::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	pCreate->SetFilename("models/player/gabe.abc");
	pCreate->SetSkinName("skins/player/gabe.dtx");
	*pCreate->m_pFlags = 0x1064089;
}


void CDemoPlayerModel::InitialUpdate(int nType)
{
	DVector vMin, vMax;
	SetDimsToAnim(m_hObject, &vMin, &vMax);

	for(int i=0; i < NUM_DEMOPARTS; i++)
	{
		ObjectCreate create;
		create.m_pStruct->m_ObjectType = OT_MODEL;
		create.SetFilename(s_PartModels[i]);
		create.SetSkinName("skins/player/demon.dtx");
		CBaseClass *pPart = CBaseClass::Create(&create);
		if(pPart)
			m_hParts[i] = pPart->m_hObject;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// The model falls. When it stands on something, the gravity stops.
void CDemoPlayerModel::Update()
{
	CollisionInfo info;
	g_pServerDE->GetStandingOn(m_hObject, &info);
	if(info.m_hObject)
	{
		g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
		DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
		g_pServerDE->SetObjectFlags(m_hObject, dwFlags & ~FLAG_GRAVITY);
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	}
	else
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}
