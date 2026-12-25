// Model.cpp -- CModel, a model without a function in the game.
//
// object.lto 0x1003f7d0 to 0x10040100.

#include "Model.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "SaveLoad.h"


BEGIN_CLASS(CModel)
	ADD_STRINGPROP_FLAG(model_name, "models\\", 0)
	ADD_STRINGPROP_FLAG(skin_name, "skins\\", 0)
	ADD_REALPROP_FLAG(scale, 1.0f, 0)
	ADD_BOOLPROP_FLAG(gravity, 0, 0)
	ADD_BOOLPROP_FLAG(envmap, 0, 0)
	ADD_BOOLPROP_FLAG(alpha_skin, 0, 0)
	ADD_BOOLPROP_FLAG(show_in_mirrors, 1, 0)
	ADD_STRINGPROP_FLAG(initial_animation, "", 0)
	ADD_BOOLPROP_FLAG(solid, 0, 0)
	ADD_BOOLPROP_FLAG(gouraud_shade, 0, 0)
END_CLASS_DEFAULT_FLAGS(CModel, CBaseClass, NULL, NULL, 0)


static NamedList<CModel>	s_List(200);		// 0x10152e20
static bool		s_bNew;		// 0x10152fc4: PreCreate ran, but InitialUpdate did not


static void AddToList(CModel *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CModel *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CModel* CModel::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CModel *pItem)
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10152e18


CModel::CModel() : CBaseClass(OT_MODEL)
{
}


CModel::~CModel()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CModel object \"%s\"", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


void CModel::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	s_bNew = true;

	if(nType == 1)
	{
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_SOLID | FLAG_BOXPHYSICS | FLAG_NOLIGHT | FLAG_ANIMTRANSITION;

		PropReader prop;
		FixedString<256> name;
		bool bGravity, bMirrors, bAlpha, bEnvMap, bGouraud;

		prop.GetString256(m_Name, "Name");
		prop.GetString256(name, "model_name");
		pCreate->SetFilename(name);
		prop.GetString256(name, "skin_name");
		pCreate->SetSkinName(name);

		prop.GetByte((DBYTE*)&bGravity, "gravity");
		if(bGravity == true)
			*pCreate->m_pFlags |= FLAG_GRAVITY;
		prop.GetByte((DBYTE*)&bMirrors, "show_in_mirrors");
		if(!bMirrors)
			*pCreate->m_pFlags2 |= 8;
		prop.GetByte((DBYTE*)&bEnvMap, "envmap");
		if(bEnvMap == true)
			*pCreate->m_pFlags |= FLAG_ENVIRONMENTMAP;
		prop.GetByte((DBYTE*)&bGouraud, "gouraud_shade");
		if(bGouraud == true)
			*pCreate->m_pFlags |= FLAG_MODELGOURAUDSHADE;
	}
}


void CModel::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);
	CBaseClass::InitialUpdate(nType);

	if(nType == 3)
		return;

	DVector vMin, vMax;
	HMODELANIM hCurAnim = GetCurAnim(m_hObject);
	GetDimsOfAnim(m_hObject, &vMin, &vMax, hCurAnim);

	PropReader prop;
	float fScale = 1.0f;
	prop.GetFloat(&fScale, "scale");
	VEC_MULSCALAR(vMin, vMin, fScale);
	VEC_MULSCALAR(vMax, vMax, fScale);
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);

	DVector vScale;
	vScale.x = vScale.y = vScale.z = fScale;
	g_pServerDE->ScaleObject(m_hObject, &vScale);

	bool bSolid;
	prop.GetByte((DBYTE*)&bSolid, "solid");
	if(!bSolid)
		SetClipFlags(0);
	else
		SetClipFlags(2);

	bool bGravity;
	prop.GetByte((DBYTE*)&bGravity, "gravity");
	if(bGravity == true)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		if(g_pPhysicsLT->TestBoxInWorld(&vPos, &vMin, &vMax) == DE_INSIDE)
		{
			PropReader nameProp;
			char *pName;
			nameProp.GetString(&pName, "Name");
			PrintAll("Model %s has gravity and is stuck in the world.", pName);
		}
	}

	bool bAlpha;
	prop.GetByte((DBYTE*)&bAlpha, "alpha_skin");
	if(bAlpha == true)
	{
		float r, g, b, a;
		if(GetColor(m_hObject, &r, &g, &b, &a))
			SetColor(m_hObject, r, g, b, 0.9f);
	}

	SetClipToFlags(1);

	FixedString<32> anim;
	prop.GetString32(anim, "initial_animation");
	HMODELANIM hAnim;
	if(anim.m_Text[0])
	{
		hAnim = GetAnim(m_hObject, anim);
		if(hAnim == (HMODELANIM)-1)
			hAnim = GetCurAnim(m_hObject);
	}
	else
		hAnim = GetCurAnim(m_hObject);
	m_Anim.SetLooping(hAnim, this);

	SetNextUpdate(Random(0.0f, 0.25f));
}


void CModel::Update()
{
	SetNextUpdate(0.1f);
	m_Anim.Update(this);
}


bool CModel::LoopAnim(char *pAnim)
{
	if(pAnim && pAnim[0])
	{
		HMODELANIM hAnim = GetAnim(m_hObject, pAnim);
		if(hAnim != (HMODELANIM)-1)
		{
			m_Anim.SetLooping(hAnim, this);
			return true;
		}
	}
	return false;
}


bool CModel::PlayAnim(char *pAnim)
{
	if(pAnim && pAnim[0])
	{
		HMODELANIM hAnim = GetAnim(m_hObject, pAnim);
		if(hAnim != (HMODELANIM)-1)
		{
			m_Anim.PlayOnce(hAnim, this);
			return true;
		}
	}
	return false;
}


void CModel::Hide()
{
	SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_VISIBLE);
}


void CModel::Show()
{
	SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_VISIBLE);
}


char* CModel::GetName()
{
	return m_Name;
}


void CModel::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


void CModel::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
