// NodeSphere.cpp -- see NodeSphere.h
//
// cshell.dll 0x20062580 to 0x20062fe0.

#include "NodeSphere.h"

static NodeSphereCreator	g_NodeSpheres;
static SfxRegister			g_RegisterObjectSpheres(SFX_OBJECTSPHERE, &g_NodeSpheres);
static SfxRegister			g_RegisterNodeSpheres(SFX_NODESPHERE, &g_NodeSpheres);


void NodeSphereCreator::AddSphere(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale)
{
	if(!object.m_hObject)
		return;
	NodeSphere *pSphere = m_pPool->Alloc();
	if(pSphere)
		pSphere->Setup(object, pSprite, pTurnSpeed, fScale);
}


void NodeSphereCreator::AddNodeSphere(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale, float fDuration, DBYTE nNode)
{
	if(!object.m_hObject)
		return;
	NodeSphere *pSphere = m_pPool->Alloc();
	if(pSphere)
		pSphere->Setup(object, pSprite, pTurnSpeed, fScale, fDuration, nNode);
}


void NodeSphereCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vTurnSpeed;

	if(!object.m_hObject)
		return;

	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	char *pSprite = g_pSpriteIndices->GetName(nSprite);
	g_pClientDE->ReadFromMessageVector(hMessage, &vTurnSpeed);
	float fScale = (float)g_pClientDE->ReadFromMessageByte(hMessage) * (2.0f/255.0f);
	if(nId == SFX_OBJECTSPHERE)
		AddSphere(object, pSprite, &vTurnSpeed, fScale);
	else if(nId == SFX_NODESPHERE)
	{
		float fDuration = (float)g_pClientDE->ReadFromMessageByte(hMessage) * (2.0f/255.0f);
		DBYTE nNode = g_pClientDE->ReadFromMessageByte(hMessage);
		AddNodeSphere(object, pSprite, &vTurnSpeed, fScale, fDuration, nNode);
	}
}


void NodeSphereCreator::Update(float fTime)
{
	if(g_nFrame == m_nFrame)
		return;
	m_nFrame = g_nFrame;
	NodeSphere *pNext;
	for(NodeSphere *pSphere = m_pPool->m_pActive; pSphere; pSphere = pNext)
	{
		pNext = (NodeSphere*)pSphere->m_pNextActive;
		if(pSphere->IsDone() == true)
		{
			pSphere->Clear();
			m_pPool->Free(pSphere);
		}
		else
			pSphere->Update(fTime);
	}
}


NodeSphere::~NodeSphere()
{
	Clear();
}


void NodeSphere::Term()
{
	Clear();
}


void NodeSphere::Setup(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale)
{
	DVector vPos;

	m_hObject = object.m_hObject;
	VEC_COPY(m_vTurnSpeed, *pTurnSpeed);
	g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
	m_Sphere.Create(pSprite, &vPos, 32, 0.5f, fScale * 32.0f, 0.95f, 0);
	m_nNode = -1;
}


void NodeSphere::Setup(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale, float fDuration, DBYTE nNode)
{
	DVector vPos;
	DRotation rot;

	Setup(object, pSprite, pTurnSpeed, fScale);
	int nIndex = nNode;
	g_pClientDE->GetModelNodeTransform(m_hObject, g_pNodeIndices->GetName(nIndex), &vPos, &rot);
	m_Sphere.Update(&vPos, &rot, 0.01f);
	m_nNode = nIndex;
	m_fDuration = fDuration;
	m_fTime = 0.0f;
	ROT_INIT(m_Rot);
}


// RETAIL BUG: the node 0 is an object without a node here, but not in IsDone.
void NodeSphere::Update(float fTime)
{
	DVector vPos;
	DRotation rot;

	if(m_nNode > 0)
	{
		g_pClientDE->GetModelNodeTransform(m_hObject, g_pNodeIndices->GetName(m_nNode), &vPos, &rot);
		g_pClientDE->EulerRotateX(&m_Rot, fTime * m_vTurnSpeed.x);
		g_pClientDE->EulerRotateY(&m_Rot, fTime * m_vTurnSpeed.y);
		g_pClientDE->EulerRotateZ(&m_Rot, fTime * m_vTurnSpeed.z);
		m_fTime += fTime;
		m_Sphere.m_fScale = m_fTime / m_fDuration;
		m_Sphere.Update(&vPos, &m_Rot, fTime);
	}
	else
	{
		g_pClientDE->GetObjectPos(m_hObject, &vPos);
		g_pClientDE->GetObjectRotation(m_hObject, &rot);
		g_pClientDE->EulerRotateX(&rot, fTime * m_vTurnSpeed.x);
		g_pClientDE->EulerRotateY(&rot, fTime * m_vTurnSpeed.y);
		g_pClientDE->EulerRotateZ(&rot, fTime * m_vTurnSpeed.z);
		g_pClientDE->SetObjectRotation(m_hObject, &rot);
		m_Sphere.Update(&vPos, &rot, fTime);
	}
}


bool NodeSphere::IsDone()
{
	if(m_nNode >= 0 && m_fTime >= m_fDuration)
		return true;
	return false;
}


void NodeSphere::Clear()
{
	m_Sphere.Clear();
}
