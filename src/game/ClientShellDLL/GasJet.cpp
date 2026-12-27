// GasJet.cpp -- see GasJet.h
//
// cshell.dll 0x2003e150 to 0x2003ea00.

#include "GasJet.h"
#include "IndexFile.h"
#include "ParticleSpawn.h"
#include "Random.h"

static GasJetCreator	g_GasJets;
static SfxRegister		g_RegisterGasJets(SFX_GASJET, &g_GasJets);


GasJetCreator::~GasJetCreator()
{
}


void GasJetCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	int nNode[MAX_JETNODES];
	int nDir[MAX_JETNODES];
	int i;

	DBYTE nNodes = g_pClientDE->ReadFromMessageByte(hMessage);
	DBYTE nTime = g_pClientDE->ReadFromMessageByte(hMessage);
	for(i=0; i < nNodes; i++)
	{
		nNode[i] = g_pClientDE->ReadFromMessageByte(hMessage);
		nDir[i] = g_pClientDE->ReadFromMessageByte(hMessage);
	}

	GasJet *pJet = new GasJet;
	if(pJet)
	{
		pJet->m_hObject = object.m_hObject;
		pJet->m_fEndTime = nTime;
		pJet->m_nNodes = nNodes;
		for(i=0; i < nNodes; i++)
		{
			pJet->m_nNode[i] = nNode[i];
			pJet->m_nDir[i] = nDir[i];
		}
		if(!m_List.AddItem(pJet))
			delete pJet;
	}
}


void GasJetCreator::Update(float fTime)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		m_List.m_pItems[i]->Update(fTime);
		if(m_List.m_pItems[i]->m_fTime >= m_List.m_pItems[i]->m_fEndTime)
			m_List.DeleteItem(i);
	}
}


void GasJetCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		if(m_List.m_pItems[i]->m_hObject == object.m_hObject)
			m_List.DeleteItem(i);
	}
}


GasJet::GasJet()
{
	m_fEndTime = 3.0f;
	m_fTime = 0.0f;
	m_bFirst = true;
	m_fSpeed = Random(50.0f, 100.0f);
}


void GasJet::UpdateNode(int i, float fTime)
{
	DVector vPos, vDir;
	DRotation rot;
	g_pClientDE->GetModelNodeTransform(m_hObject, g_pNodeIndices->GetName(m_nNode[i]), &vPos, &rot);

	if(m_bFirst == true)
		m_Tracker[i].Init(&vPos, 4.0f, 0.05f);
	m_Tracker[i].Move(&vPos, fTime);

	int nDir = m_nDir[i];
	DRotation rotObject;
	DVector vUp, vRight, vForward;
	g_pClientDE->GetObjectRotation(m_hObject, &rotObject);
	g_pClientDE->GetRotationVectors(&rotObject, &vUp, &vRight, &vForward);
	switch(nDir)
	{
		case JET_FORWARD:
			VEC_COPY(vDir, vForward);
			break;
		case JET_RIGHT:
			VEC_COPY(vDir, vRight);
			break;
		case JET_LEFT:
			VEC_MULSCALAR(vDir, vRight, -1.0f);
			break;
		case JET_BACKWARD:
			VEC_MULSCALAR(vDir, vForward, -1.0f);
			break;
		case JET_UP:
			VEC_COPY(vDir, vUp);
			break;
		case JET_DOWN:
			VEC_MULSCALAR(vDir, vUp, -1.0f);
			break;
		default:
			VEC_INIT(vDir);
			break;
	}
	VEC_MULSCALAR(vDir, vDir, m_fSpeed);

	DVector vPoint;
	float fLeft, fFraction;
	while(m_Tracker[i].GetNext(&vPoint, &fLeft, &fFraction) == true)
		AddGas(&vPoint, &vDir);
}


void GasJet::Update(float fTime)
{
	m_fTime += fTime;
	for(int i=0; i < m_nNodes; i++)
		UpdateNode(i, fTime);
	if(m_bFirst == true)
		m_bFirst = false;
}


void GasJet::AddGas(DVector *pPos, DVector *pVel)
{
	MistSpawn spawn;

	VEC_COPY(spawn.m_vPos, *pPos);
	VEC_COPY(spawn.m_vVel, *pVel);
	VEC_INIT(spawn.m_vAccel);
	spawn.m_pSprite = "sprites/particles/acidball.spr";
	float fScale = Random(0.1f, 0.125f);
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	fScale *= 0.5;
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	spawn.m_fEndAlpha = 0.0f;
	spawn.m_fTime = 0.33f;

	Particle *pParticle = spawn.Create(0);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}
