// MeanieBeanie.cpp -- see MeanieBeanie.h
//
// cshell.dll 0x2003b080 to 0x2003be80.

#include "MeanieBeanie.h"
#include "ObjectCreate.h"

static MeanieBeanieCreator	g_MeanieBeanies;							// 0x20128708
static SfxRegister			g_RegisterMeanieBeanies(SFX_MEANIEBEANIE, &g_MeanieBeanies);	// 0x20128700

#define BLADE_LENGTH	24.0f
#define BLADE_WIDTH		6.0f


MeanieBeanieCreator::~MeanieBeanieCreator()
{
	DeletePool();
}


void MeanieBeanieCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	int nType = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);

	if(nType == PROPELLER_REMOVE)
	{
		OnObjectRemove(object);
		return;
	}

	MeanieBeanie *pBeanie;
	for(pBeanie = m_pPool->m_pActive; pBeanie; pBeanie = (MeanieBeanie*)pBeanie->m_pNextActive)
	{
		if(pBeanie->m_hObject == object.m_hObject)
		{
			pBeanie->Clear();
			break;
		}
	}
	if(!pBeanie)
		pBeanie = m_pPool->Alloc();
	if(pBeanie)
		pBeanie->Setup(object, nType);
}


MeanieBeanie::~MeanieBeanie()
{
	Clear();
}


void MeanieBeanie::Setup(ObjectRef &object, int nType)
{
	m_hObject = object.m_hObject;
	g_pClientDE->GetObjectRotation(m_hObject, &m_Rot);

	if(nType == PROPELLER_SPRITE)
		CreateSprites();
	else if(nType == PROPELLER_MODEL)
		CreateModel();
}


void MeanieBeanie::MoveBlades(float fTime)
{
	DVector vUp, vRight, vForward;

	g_pClientDE->GetModelNodeTransform(m_hObject, "rotor", &m_vPos, &m_Rot);
	g_pClientDE->GetRotationVectors(&m_Rot, &vUp, &vRight, &vForward);

	m_fAngle -= fTime * (MATH_CIRCLE * 8.0f);
	if(m_fAngle > MATH_CIRCLE)
		m_fAngle -= MATH_CIRCLE;
	else if(m_fAngle < 0.0f)
		m_fAngle += MATH_CIRCLE;
	g_pClientDE->RotateAroundAxis(&m_Rot, &vForward, m_fAngle);
}


// The blade is a triangle: the point 3 of the line is not used.
void MeanieBeanie::SetBlade(DELine *pLine, DVector *pPos, DVector *pSide, DVector *pWidth)
{
	VEC_COPY(pLine->m_Points[0].m_Pos, *pPos);
	VEC_SET(pLine->m_Points[0].m_TexCoord, 1.0f, 1.0f, 0.0f);

	VEC_ADD(pLine->m_Points[1].m_Pos, *pPos, *pSide);
	VEC_SET(pLine->m_Points[1].m_TexCoord, 0.0f, 1.0f, 0.0f);

	VEC_ADD(pLine->m_Points[3].m_Pos, pLine->m_Points[1].m_Pos, *pWidth);
	VEC_SET(pLine->m_Points[3].m_TexCoord, 0.0f, 0.0f, 0.0f);
}


void MeanieBeanie::CreateSprites()
{
	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY;
	create.SetSkinName("sprites/MeanieProp/Prop_Blue.spr");
	MoveBlades(0.0f);
	*create.m_pPos = m_vPos;
	m_hLines = CreateObject(&create);
	if(!m_hLines)
		return;

	DVector vUp, vRight, vLength;
	g_pClientDE->GetRotationVectors(&m_Rot, &vUp, &vRight, &vLength);
	VEC_MULSCALAR(vLength, vUp, BLADE_LENGTH);
	VEC_MULSCALAR(vRight, vRight, BLADE_WIDTH);

	DELine line;
	line.m_Flags = 5;
	for(int i=0; i < 3; i++)
	{
		line.m_Points[i].r = 1.0f;
		line.m_Points[i].g = 1.0f;
		line.m_Points[i].b = 1.0f;
		line.m_Points[i].a = 1.0f;
	}

	SetBlade(&line, &m_vPos, &vLength, &vRight);
	m_hBlue = g_pClientDE->AddLine(m_hLines, &line);
	g_pClientDE->SetLineSprite(m_hBlue, "sprites/MeanieProp/Prop_Blue.spr");

	VEC_MULSCALAR(vLength, vLength, -1.0f);
	VEC_MULSCALAR(vRight, vRight, -1.0f);
	SetBlade(&line, &m_vPos, &vLength, &vRight);
	m_hRed = g_pClientDE->AddLine(m_hLines, &line);
	g_pClientDE->SetLineSprite(m_hRed, "sprites/MeanieProp/Prop_red.spr");
}


void MeanieBeanie::UpdateSprites(float fTime)
{
	MoveBlades(fTime);

	DVector vUp, vRight, vForward;
	g_pClientDE->GetRotationVectors(&m_Rot, &vUp, &vRight, &vForward);
	VEC_MULSCALAR(vForward, vUp, BLADE_LENGTH);
	VEC_MULSCALAR(vRight, vRight, BLADE_WIDTH);

	DELine line;
	line.m_Flags = 0;
	g_pClientDE->GetLineInfo(m_hBlue, &line);
	SetBlade(&line, &m_vPos, &vForward, &vRight);
	g_pClientDE->SetLineInfo(m_hBlue, &line);

	VEC_MULSCALAR(vForward, vForward, -1.0f);
	VEC_MULSCALAR(vRight, vRight, -1.0f);
	g_pClientDE->GetLineInfo(m_hRed, &line);
	SetBlade(&line, &m_vPos, &vForward, &vRight);
	g_pClientDE->SetLineInfo(m_hRed, &line);
}


void MeanieBeanie::CreateModel()
{
	ObjectCreate create(OT_MODEL);
	*create.m_pFlags = FLAG_VISIBLE;
	create.SetFilename("models/creatures/propeller.abc");
	create.SetSkinName("skins/creatures/meaniebeanie.dtx");
	g_pClientDE->GetModelNodeTransform(m_hObject, "rotor", &m_vPos, &m_Rot);
	*create.m_pRotation = m_Rot;
	create.SetPos(m_vPos);
	m_hModel = CreateObject(&create);
}


void MeanieBeanie::UpdateModel(float fTime)
{
	g_pClientDE->GetModelNodeTransform(m_hObject, "rotor", &m_vPos, &m_Rot);
	g_pClientDE->SetObjectPos(m_hModel, &m_vPos);
	g_pClientDE->SetObjectRotation(m_hModel, &m_Rot);
}


void MeanieBeanie::Update(float fTime)
{
	if(m_hLines)
		UpdateSprites(fTime);
	else if(m_hModel)
		UpdateModel(fTime);
}


void MeanieBeanie::Clear()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
	if(m_hModel)
	{
		g_pClientDE->DeleteObject(m_hModel);
		m_hModel = 0;
	}
}
