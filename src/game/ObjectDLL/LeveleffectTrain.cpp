// LeveleffectTrain.cpp -- CLeveleffectTrain, the demon train, which moves along a path.
//
// object.lto 0x10045fa0 to 0x10047180.

#include <math.h>
#include <string.h>
#include "LeveleffectTrain.h"
#include "CacheList.h"
#include "CharMgr.h"
#include "CinematicPath.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "StrCopy.h"
#include "TrainBounds.h"


BEGIN_CLASS(CLeveleffectTrain)
	ADD_STRINGPROP_FLAG(path_name, "", 0)
	ADD_REALPROP_FLAG(Speed_Multiplier, 1.5f, 0)
END_CLASS_DEFAULT_FLAGS(CLeveleffectTrain, CBaseClass, NULL, NULL, 0)

IMPLEMENT_FROMHANDLE(CLeveleffectTrain)


// The code of the special effect: the train.
#define SFX_TRAIN				0x54			// name ours

#define MAX_TRAIN_FRAME_TIME	0.2f
#define TRAIN_CURVE_STEP		400.0f
#define TRAIN_HEAR_DIST			1024.0f

static char		*s_BreathSounds[] =				// 0x1012fd00
{
	"sounds/environment/demontrain/breath1.wav",
	"sounds/environment/demontrain/breath2.wav",
	"sounds/environment/demontrain/breath3.wav",
};
#define NUM_BREATH_SOUNDS		3

static NamedList<CLeveleffectTrain>	s_List(50);		// 0x10153950
static bool		s_bNew;		// 0x10153a04: PreCreate ran, but InitialUpdate did not


static void AddToList(CLeveleffectTrain *pItem)
{
	s_List.Add(pItem);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CLeveleffectTrain *pItem)
{
	s_List.Remove(pItem);
}


static PreStart	s_Reset(ClearList);		// 0x10153948


CLeveleffectTrain::CLeveleffectTrain() : CBaseClass(OT_MODEL)
{
	m_bPathFound = false;
	m_pPath = 0;
	m_bMove = true;
	m_nPoint = 1;
	m_fDist = 0.0f;
	m_fLength = 0.0f;
	m_bLoaded = false;
	m_fSpeed = 2.0f;
	m_fNextBreath = 0.0f;
	m_fNextScream = 0.0f;
	m_hFront = 0;
	m_hMiddle = 0;
	m_hBack = 0;
}


CLeveleffectTrain::~CLeveleffectTrain()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CLeveleffectTrain object \"%s\"", m_Name);
		s_bNew = false;
	}

	RemoveFromList(this);
	m_WheelSound.Stop();
}


void CLeveleffectTrain::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_FULLPOSITIONRES | FLAG_GOTHRUWORLD | FLAG_FORCECLIENTUPDATE;
		pCreate->SetFilename("models/decos/demontrain.abc");
		pCreate->SetSkinName("skins/decos/demontrain.dtx");

		PropReader prop;
		char *pText;
		prop.GetFloat(&m_fSpeed, "Speed_Multiplier");
		prop.GetString(&pText, "path_name");
		CopyText(m_PathName, pText, sizeof(m_PathName)-1);
		prop.GetString(&pText, "Name");
		CopyText(m_Name, pText, sizeof(m_Name)-1);
	}

	g_CacheList.Add(FT_SPRITE, "sprites/flares/eyeflare.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/flares/trainflame.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/pipefire.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/effects/stackfire.spr");
	g_CacheList.Add(FT_SOUND, "sounds/environment/demontrain/trainwheels.wav");
	g_CacheList.Add(FT_SOUND, "sounds/environment/demontrain/scream1.wav");
	for(int i=0; i < NUM_BREATH_SOUNDS; i++)
		g_CacheList.Add(FT_SOUND, s_BreathSounds[i]);
}


void CLeveleffectTrain::InitialUpdate(int nType)
{
	s_bNew = false;
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	if(nType == 3)
		return;

	DVector vPos;
	DRotation rot;

	// Three boxes give the damage: the front, the middle and the back.
	ObjectCreate create;
	CTrainBounds *pFront = CTrainBounds::Create(&create);
	CTrainBounds *pMiddle = CTrainBounds::Create(&create);
	CTrainBounds *pBack = CTrainBounds::Create(&create);

	if(pFront)
	{
		pFront->m_hTrain = m_hObject;
		pFront->AddOther(pMiddle->m_hObject);
		pFront->AddOther(pBack->m_hObject);
		m_hFront = pFront->m_hObject;

		GetNodePos(m_hObject, "#front", &vPos, &rot);
		g_pPhysicsLT->MoveObject(m_hFront, &vPos, 0);
	}

	if(pMiddle)
	{
		pMiddle->m_hTrain = m_hObject;
		pMiddle->AddOther(pFront->m_hObject);
		pMiddle->AddOther(pBack->m_hObject);
		m_hMiddle = pMiddle->m_hObject;

		GetNodePos(m_hObject, "#mid", &vPos, &rot);
		g_pPhysicsLT->MoveObject(m_hMiddle, &vPos, 1);
	}

	if(pBack)
	{
		pBack->m_hTrain = m_hObject;
		pBack->AddOther(pFront->m_hObject);
		pBack->AddOther(pMiddle->m_hObject);
		m_hBack = pBack->m_hObject;

		GetNodePos(m_hObject, "#back", &vPos, &rot);
		g_pPhysicsLT->MoveObject(m_hBack, &vPos, 1);
	}

	ObjectMessage msg(this);
	msg.WriteByte(SFX_TRAIN);

	g_pPhysicsLT->SetClipToFlags(m_hObject, 0);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0x40);

	DVector vMin, vMax;
	vMax.x = vMax.y = vMax.z = 200.0f;
	vMin.x = vMin.y = vMin.z = -200.0f;
	SetObjectDims(m_hObject, &vMin, &vMax, 0);

	m_WheelSound.PlayLoop("sounds/environment/DemonTrain/trainwheels.wav", m_hObject, 1, SOUNDRADIUS_LARGE);
	SetNextUpdate(0.001f);
}


void CLeveleffectTrain::Update()
{
	if(!m_bPathFound)
	{
		m_pPath = CCinematicPath::Find(m_PathName);
		if(!m_pPath)
			PrintAll("Could not find m_pPath with m_strName \"%s\" for train hazard.", m_PathName);

		if(m_pPath && m_pPath->GetNumPoints() < 3)
		{
			PrintAll("Train m_pPath must have at least 3 points.  \"%s\".", m_PathName);
			m_pPath = 0;
		}

		if(m_pPath && !m_bLoaded)
			StartCurve();

		m_bPathFound = true;
		m_bLoaded = false;
	}

	if(!m_pPath)
		return;

	SetNextUpdate(0.001f);

	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_TRAIN_FRAME_TIME)
		fTime = MAX_TRAIN_FRAME_TIME;

	float fMove = fTime * m_fSpeed;
	if(m_bMove == true)
	{
		while(fMove + m_fDist >= m_fLength)
			NextPoint();
		m_fDist += fMove;
	}

	DVector vPos;
	m_Curve.GetPos(m_fDist, &vPos);
	g_pServerDE->SetObjectPos(m_hObject, &vPos);

	if(VEC_DISTSQR(m_vLastPos, vPos) > 0.0001f)
	{
		float fX = vPos.x - m_vLastPos.x;
		float fY = vPos.y - m_vLastPos.y;
		float fZ = vPos.z - m_vLastPos.z;

		Rotation rot;
		float fScale = 1.0f / (float)sqrt(fX*fX + fY*fY + fZ*fZ);
		m_vDir.x = fX * fScale;
		m_vDir.y = fY * fScale;
		m_vDir.z = fZ * fScale;
		rot.Align(&m_vDir, &g_vUp);
		g_pServerDE->SetObjectRotation(m_hObject, &rot);
		m_vLastPos = vPos;
	}

	float fNow = g_pServerDE->GetTime();
	if(fNow >= m_fNextBreath)
	{
		int nSound = RandomInt(0, NUM_BREATH_SOUNDS-1);
		SoundInfo sound;
		sound.Play3D(s_BreathSounds[nSound], &vPos, 1, SOUNDRADIUS_MEDIUM, 0);
		m_fNextBreath = Random(1.0f, 5.0f) + fNow;
	}

	// The train screams when a player is near.
	if(fNow >= m_fNextScream)
	{
		HOBJECT hPlayer = g_pCharMgr->GetFirst(CHAR_PLAYER);
		while(hPlayer)
		{
			DVector vPlayer;
			g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
			if(VEC_DISTSQR(vPlayer, vPos) < TRAIN_HEAR_DIST * TRAIN_HEAR_DIST)
			{
				SoundInfo sound;
				sound.Play3D("sounds/environment/demontrain/scream1.wav", &vPos, 1, SOUNDRADIUS_MEDIUM, 0);
				m_fNextScream = fNow + 7.0f;
				break;
			}
			hPlayer = g_pCharMgr->GetNext(CHAR_PLAYER);
		}
	}

	// Retail uses "#back" in InitialUpdate, but "#rear" here.
	DVector vNode;
	DRotation nodeRot;

	if(m_hFront)
	{
		g_pServerDE->GetModelNodeTransform(m_hObject, "#front", &vNode, &nodeRot);
		g_pPhysicsLT->MoveObject(m_hFront, &vNode, 0);
	}

	if(m_hMiddle)
	{
		g_pServerDE->GetModelNodeTransform(m_hObject, "#mid", &vNode, &nodeRot);
		g_pPhysicsLT->MoveObject(m_hMiddle, &vNode, 0);
	}

	if(m_hBack)
	{
		g_pServerDE->GetModelNodeTransform(m_hObject, "#rear", &vNode, &nodeRot);
		g_pPhysicsLT->MoveObject(m_hBack, &vNode, 0);
	}
}


void CLeveleffectTrain::StartCurve()
{
	if(!m_pPath)
		return;

	DVector vPos0, vPos1, vPos2;
	m_pPath->GetPointPos(0, &vPos0);
	m_pPath->GetPointPos(1, &vPos1);
	m_pPath->GetPointPos(2, &vPos2);
	m_Curve.Start(TRAIN_CURVE_STEP, &vPos0, &vPos1, &vPos2);
	m_nPoint = 1;
	m_fDist = 0.0f;
	m_fLength = m_Curve.GetLength() * (1.0f / TRAIN_CURVE_STEP);
}


void CLeveleffectTrain::NextPoint()
{
	if(!m_pPath)
		return;

	m_nPoint++;
	if(m_nPoint >= m_pPath->GetNumPoints())
		m_nPoint = 0;
	m_fDist -= m_fLength;

	int nNext = m_nPoint + 1;
	if(nNext >= m_pPath->GetNumPoints())
		nNext = 0;

	DVector vPos;
	m_pPath->GetPointPos(nNext, &vPos);
	m_Curve.Next(TRAIN_CURVE_STEP, &vPos);
	m_fLength = m_Curve.GetLength() * (1.0f / TRAIN_CURVE_STEP);
}


void CLeveleffectTrain::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_PathName);
	g_pServerDE->WriteToMessageByte(hWrite, m_bMove);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
	SaveFloat(hWrite, m_fDist);
	SaveFloat(hWrite, m_fLength);
	SaveFloat(hWrite, m_fSpeed);
	m_Curve.Save(hWrite);
	m_WheelSound.Save(hWrite);
	SaveFloat(hWrite, m_fNextBreath);
	SaveFloat(hWrite, m_fNextScream);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hFront);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hMiddle);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hBack);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
}


void CLeveleffectTrain::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_PathName, g_pServerDE->ReadFromMessageString(hRead));
	m_bMove = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLength = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Curve.Load(hRead);
	m_WheelSound.Load(hRead);
	m_bPathFound = false;
	m_bLoaded = true;
	m_fNextBreath = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextScream = g_pServerDE->ReadFromMessageFloat(hRead);
	m_hFront = ReadHandle(hRead);
	m_hMiddle = ReadHandle(hRead);
	m_hBack = ReadHandle(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
}
