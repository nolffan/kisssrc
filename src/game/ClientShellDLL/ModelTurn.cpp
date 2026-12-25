// ModelTurn.cpp -- see ModelTurn.h
//
// cshell.dll 0x20063ed0 to 0x20064430.

#include "ModelTurn.h"

static ModelTurnCreator	g_ModelTurns;
static SfxRegister		g_RegisterModelTurns(SFX_MODELTURN, &g_ModelTurns);


void ModelTurnCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vSpeed;

	if(!object.m_hObject)
		return;
	g_pClientDE->ReadFromMessageVector(hMessage, &vSpeed);
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	ModelTurn *pTurn = m_pPool->Alloc();
	if(pTurn)
		pTurn->Setup(object, &vSpeed);
}


ModelTurn::~ModelTurn()
{
	Clear();
}


void ModelTurn::Term()
{
	Clear();
}


void ModelTurn::Setup(ObjectRef &object, DVector *pSpeed)
{
	m_hObject = object.m_hObject;
	VEC_COPY(m_vSpeed, *pSpeed);
}


void ModelTurn::Update(float fTime)
{
	DRotation rot;

	g_pClientDE->GetObjectRotation(m_hObject, &rot);
	g_pClientDE->EulerRotateX(&rot, fTime * m_vSpeed.x);
	g_pClientDE->EulerRotateY(&rot, fTime * m_vSpeed.y);
	g_pClientDE->EulerRotateZ(&rot, fTime * m_vSpeed.z);
	g_pClientDE->SetObjectRotation(m_hObject, &rot);
}


bool ModelTurn::IsDone()
{
	return false;
}


void ModelTurn::Clear()
{
}
