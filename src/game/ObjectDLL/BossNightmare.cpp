// BossNightmare.cpp -- the boss of the nightmare: its controller, the first form of the child, and its eyes.
//
// object.lto 0x10021ec0 to 0x10022ed0. The names are ours, but for the names
// of the classes and of the properties.

#include <stdarg.h>
#include <stdio.h>
#include "BossNightmare.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SafeRef.h"
#include "SaveLoad.h"
#include "ServerShell.h"

#define FLESH_SCRIPTS		7
#define EYE_OPEN_TIME		2.0f
#define EYE_CLOSED_TIME		5.0f


BEGIN_CLASS(CBossControllerNightmare)
	ADD_VECTORPROP_VAL_FLAG(start_position, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_ROTATIONPROP_FLAG(start_facing, 0)
END_CLASS_DEFAULT_FLAGS(CBossControllerNightmare, CBossController, NULL, NULL, 0)


static SafeRef	s_hChild;					// 0x101505c0
static int		s_nNextFlesh = 1;			// 0x1012c380: the number of the next "flesh" script


static char* FormatString16(char *pDest, char *pFormat, ...);


CBossControllerNightmare::CBossControllerNightmare()
{
	m_Unknown58 = 0;
}


CBossControllerNightmare::~CBossControllerNightmare()
{
}


void CBossControllerNightmare::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossController::PreCreate(pCreate, nType);
}


void CBossControllerNightmare::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		PropReader props;
		DVector vStart;
		Rotation rFacing;

		props.GetVector(&vStart, "start_position");
		props.GetRotation(&rFacing, "start_facing");
		s_nNextFlesh = 1;
		s_hChild.Set(CBossCharacterChild1::Spawn(&vStart, &rFacing));
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBossControllerNightmare::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBossControllerNightmare::OnEyeDead()
{
	if(s_nNextFlesh >= 1 && s_nNextFlesh <= FLESH_SCRIPTS)
	{
		char Name[16];
		RunScriptObject(FormatString16(Name, "flesh%d", s_nNextFlesh));
		s_nNextFlesh++;
		CBossCharacterChild1 *pChild = CBossCharacterChild1::FromHandle(s_hChild.m_hObject);
		if(pChild)
			pChild->PlayPain();
	}
}


void CBossControllerNightmare::OnChildDead()
{
	RunScriptObject("stage1over");
}


void CBossControllerNightmare::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossController::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageDWord(hWrite, s_nNextFlesh);
}


void CBossControllerNightmare::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossController::LoadObject(hRead, dwParam);
	s_nNextFlesh = g_pServerDE->ReadFromMessageDWord(hRead);
}


// 0x100222a0
static char* FormatString16(char *pDest, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(pDest, 16, pFormat, args);
	va_end(args);
	pDest[15] = 0;
	return pDest;
}


BEGIN_CLASS(CBossCharacterChild1)
END_CLASS_DEFAULT_FLAGS(CBossCharacterChild1, CBossCharacter, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(CBossCharacterChild1)


static DamageBar	s_ChildBar(2, 1000.0f, "Nightmare Child", 999.0f);		// 0x10150640

static HMODELANIM	s_hChildAmbient = (HMODELANIM)-1;				// 0x1012c408
static HMODELANIM	s_hChildPain = (HMODELANIM)-1;					// 0x1012c40c


CBossCharacterChild1::CBossCharacterChild1()
{
	m_fHealth = 1000.0f;
	m_bDead = 0;
	m_fPainTime = 999.0f;
}


CBossCharacterChild1::~CBossCharacterChild1()
{
}


CBossCharacterChild1* CBossCharacterChild1::Spawn(DVector *pPos, DRotation *pRot)
{
	ObjectCreate create((DBYTE)OT_MODEL);

	create.SetFilename("models\\creatures\\child2.abc");
	*create.m_pFlags = 0x280081;
	create.m_pScale->x = create.m_pScale->y = create.m_pScale->z = 1.0f;
	create.SetSkinName("skins\\creatures\\nightmare.dtx");
	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;
	return Create(&create);
}


void CBossCharacterChild1::InitialUpdate(int nType)
{
	CBossCharacter::InitialUpdate(nType);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	static int s_nFirst = 1;			// 0x1012c410
	if(s_nFirst-- == 1)
	{
		s_hChildAmbient = g_pServerDE->GetAnimIndex(m_hObject, "AmbA");
		s_hChildPain = g_pServerDE->GetAnimIndex(m_hObject, "Pain");
	}

	if(nType != 3)
	{
		SetClipFlags(0x40);
		SetClipToFlags(0);
		DVector vMin, vMax;
		vMax.x = vMax.y = vMax.z = 100.0f;
		vMin.x = vMin.y = vMin.z = -100.0f;
		g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		m_Anim.SetLooping(s_hChildAmbient, this);
	}
}


void CBossCharacterChild1::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fTime = LimitFrameTime(g_pServerDE->GetFrameTime());
	if(!m_bDead)
	{
		m_fPainTime += fTime;
		m_Anim.Update(this);
	}
}


void CBossCharacterChild1::Unknown20(DamageInfo *pDamage)
{
	if(m_bDead)
		return;

	m_fHealth = m_fHealth - pDamage->m_fDamage;
	if(m_fHealth < 0.0f)
		m_fHealth = 0.0f;
	ShowDamageBar(&m_hObject, m_fHealth, &s_ChildBar);
	if(m_fHealth > 0.0f)
	{
		if(m_fPainTime > 2.0f)
		{
			m_fPainTime = 0.0f;
			PlayPain();
		}
	}
	else
	{
		m_bDead = 1;
		HideDamageBar(&m_hObject);
		CBossControllerNightmare::OnChildDead();
	}
}


void CBossCharacterChild1::PlayPain()
{
	m_Anim.PlayOnce(s_hChildPain, this);
}


void CBossCharacterChild1::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossCharacter::SaveObject(hWrite, dwParam);
	m_Anim.Save(hWrite, dwParam);
}


void CBossCharacterChild1::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossCharacter::LoadObject(hRead, dwParam);
	m_Anim.Load(hRead, dwParam);
}


BEGIN_CLASS(CBossCharacterEyeTurret)
END_CLASS_DEFAULT_FLAGS(CBossCharacterEyeTurret, CBossCharacter, NULL, NULL, 0)


static DamageBar	s_EyeBar(2, 200.0f, "Eye Turret", 999.0f);		// 0x101506a8

static HMODELANIM	s_hEyeOpen = (HMODELANIM)-1;						// 0x1012c4a8
static HMODELANIM	s_hEyeClose = (HMODELANIM)-1;					// 0x1012c4ac
static HMODELANIM	s_hEyeStaticClosed = (HMODELANIM)-1;				// 0x1012c4b0
static float		s_fStartTime = -2.0f;			// 0x1012c4b4: thus the eyes do not open together


// 0x10022a00
static void ResetStartTime()
{
	s_fStartTime = -2.0f;
}

static PreStart	s_ResetStartTime(ResetStartTime);		// 0x101506a0


CBossCharacterEyeTurret::CBossCharacterEyeTurret()
{
	m_fHealth = 200.0f;
	m_bAlive = true;
	m_bOpen = false;
	m_fTime = s_fStartTime;
	s_fStartTime += 1.0f;
}


CBossCharacterEyeTurret::~CBossCharacterEyeTurret()
{
}


void CBossCharacterEyeTurret::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossCharacter::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->SetFilename("models\\creatures\\eyelids.abc");
		*pCreate->m_pFlags |= 0x282081;
		pCreate->m_pScale->x = pCreate->m_pScale->y = pCreate->m_pScale->z = 1.0f;
		pCreate->SetSkinName("skins\\creatures\\eyeball.dtx");
	}
}


void CBossCharacterEyeTurret::InitialUpdate(int nType)
{
	CBossCharacter::InitialUpdate(nType);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	static int s_nFirst = 1;			// 0x1012c4b8
	if(s_nFirst-- == 1)
	{
		s_hEyeOpen = g_pServerDE->GetAnimIndex(m_hObject, "Open");
		s_hEyeClose = g_pServerDE->GetAnimIndex(m_hObject, "Close");
		s_hEyeStaticClosed = g_pServerDE->GetAnimIndex(m_hObject, "static-closed");
	}

	if(nType != 3)
	{
		SetClipFlags(0x40);
		SetClipToFlags(0);
		DVector vMin, vMax;
		vMax.x = vMax.y = vMax.z = 20.0f;
		vMin.x = vMin.y = vMin.z = -20.0f;
		g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);

		ObjectMessage msg(this);
		msg.WriteByte(0x5c);
		m_Anim.SetLooping(s_hEyeStaticClosed, this);
	}
}


void CBossCharacterEyeTurret::Update()
{
	if(!m_bAlive)
		return;

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	m_fTime += LimitFrameTime(g_pServerDE->GetFrameTime());
	if(m_bOpen == true)
	{
		if(m_fTime > EYE_OPEN_TIME)
		{
			m_bOpen = false;
			m_fTime = 0.0f;
			m_Anim.PlayFinal(s_hEyeClose, this);
		}
	}
	else if(m_fTime >= EYE_CLOSED_TIME)
	{
		m_bOpen = true;
		m_fTime = 0.0f;
		m_Anim.PlayFinal(s_hEyeOpen, this);
	}
}


// Only an open eye gets damage.
void CBossCharacterEyeTurret::Unknown20(DamageInfo *pDamage)
{
	if(m_bAlive && m_bOpen)
	{
		m_fHealth -= pDamage->m_fDamage;
		if(m_fHealth < 0.0f)
			m_fHealth = 0.0f;
		ShowDamageBar(&m_hObject, m_fHealth, &s_EyeBar);
		if(m_fHealth <= 0.0f)
		{
			m_bAlive = false;
			m_Anim.PlayFinal(s_hEyeStaticClosed, this);
			HideDamageBar(&m_hObject);
			CBossControllerNightmare::OnEyeDead();
		}
	}
}


void CBossCharacterEyeTurret::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossCharacter::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageByte(hWrite, m_bAlive);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpen);
	SaveFloat(hWrite, m_fTime);
	m_Anim.Save(hWrite, dwParam);
}


void CBossCharacterEyeTurret::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossCharacter::LoadObject(hRead, dwParam);

	m_bAlive = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOpen = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Anim.Load(hRead, dwParam);
}
