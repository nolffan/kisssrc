// NightmareEye.cpp -- see NightmareEye.h
//
// cshell.dll 0x2004d890 to 0x2004e000.

#include <math.h>
#include "NightmareEye.h"
#include "CameraStates.h"
#include "ObjectCreate.h"

static NightmareEyeCreator	g_NightmareEyes;
static SfxRegister			g_RegisterNightmareEyes(SFX_NIGHTMAREEYE, &g_NightmareEyes);


NightmareEye::NightmareEye(ObjectRef &object) : ObjectEffect(object)
{
	Rotation rot;
	DVector vRight;

	g_pClientDE->GetObjectPos(object.m_hObject, &m_vPos);
	g_pClientDE->GetObjectRotation(object.m_hObject, &rot);
	rot.GetVectors(&m_vForward, &m_vUp, &vRight);

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename("models\\creatures\\eyeball.abc");
	create.SetSkinName("skins\\creatures\\eyeball.dtx");
	*create.m_pFlags = FLAG_VISIBLE;
	create.m_pScale->z = create.m_pScale->y = create.m_pScale->x = 1.0f;
	*create.m_pPos = m_vPos;
	m_Eye.m_hObject = CreateObject(&create);

	DVector vMax, vMin;
	vMax.z = vMax.y = vMax.x = 30.0f;
	vMin.z = vMin.y = vMin.x = -30.0f;
	g_pPhysicsLT->SetObjectDims(m_Eye.m_hObject, &vMax, &vMin, 0);
}


NightmareEye::~NightmareEye()
{
	DeleteObjectRef(m_Eye);
}


bool NightmareEye::Create(HMESSAGEREAD hMessage)
{
	return true;
}


void NightmareEye::Update(float fTime)
{
	DVector vView, vDir;
	GetCameraStatePos(&vView);
	VEC_SUB(vDir, vView, m_vPos);
	float fMag = VEC_MAGSQR(vDir);
	if(fMag < 0.0001f)
	{
		VEC_SET(vDir, 0.0f, 0.0f, 1.0f);
	}
	else
	{
		fMag = 1.0f / (float)sqrt(fMag);
		VEC_MULSCALAR(vDir, vDir, fMag);
	}

	Rotation rot;
	rot.Align(&vDir, &m_vUp);
	g_pClientDE->SetObjectRotation(m_Eye.m_hObject, &rot);
}


bool NightmareEye::IsDone()
{
	return false;
}


void NightmareEyeCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	NightmareEye *pEye = new NightmareEye(object);
	if(!pEye->Create(hMessage))
	{
		delete pEye;
		return;
	}
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	if(!m_Eyes.AddItem(pEye))
		delete pEye;
}


void NightmareEyeCreator::Update(float fTime)
{
	for(int i=0; i < m_Eyes.m_nItems; i++)
		m_Eyes.m_pItems[i]->Update(fTime);
}


void NightmareEyeCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < m_Eyes.m_nItems; i++)
	{
		if(!m_Eyes.m_pItems[i])
			return;
		if(m_Eyes.m_pItems[i]->m_Object.m_hObject == object.m_hObject)
		{
			m_Eyes.DeleteItem(i);
			return;
		}
	}
}
