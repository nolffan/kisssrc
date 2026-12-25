// CitySquareFountain.cpp -- CCitySquareFountain, the fountain of the city square.
//
// object.lto 0x100382b0 to 0x10038a70.

#include "CitySquareFountain.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "ScriptObject.h"


BEGIN_CLASS(CCitySquareFountain)
	ADD_VECTORPROP_VAL_FLAG(height_water, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(height_railing, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(height_ground, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(height_pedistal, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_STRINGPROP_FLAG(flames_off_script, "", 0)
	ADD_STRINGPROP_FLAG(flames_on_script, "", 0)
END_CLASS_DEFAULT_FLAGS(CCitySquareFountain, CBaseClass, NULL, NULL, 0)


#define MAX_FOUNTAIN_FRAME_TIME		0.2f

// The height of the water that nobody can see.
#define WATER_HIDDEN				-1000.0f

// The code of the special effect: the fountain.
#define SFX_FOUNTAIN				0x47			// name ours

static float	s_fEndAngle = MATH_PI / 3.0f;		// 0x1012e3c8
static float	s_fTurnSpeed = MATH_PI / 15.0f;		// 0x1012e3cc
static float	s_fStartAngle;						// 0x10152474
static float	s_fTurnTime = (s_fEndAngle - s_fStartAngle) / s_fTurnSpeed;	// 0x10152368

static CCitySquareFountain	*s_pFountain;			// 0x10152478


CCitySquareFountain::CCitySquareFountain() : CBaseClass(OT_MODEL)
{
	m_bShowWater = false;
	m_bMoving = false;
	m_fAngle = s_fStartAngle;
}


CCitySquareFountain::~CCitySquareFountain()
{
	if(s_pFountain == this)
		s_pFountain = 0;
}


void CCitySquareFountain::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		if(s_pFountain)
			PrintAll("Error: More than one CitySquare Fountain in this level.  Don't be silly.");

		pCreate->SetFilename("models\\decos\\fountain.abc");
		pCreate->SetSkinName("skins\\decos\\fountain.dtx");
		*pCreate->m_pFlags |= FLAG_VISIBLE;

		PropReader prop;
		prop.GetVector(&m_vWater, "height_water");
		prop.GetVector(&m_vRailing, "height_railing");
		prop.GetVector(&m_vGround, "height_ground");
		prop.GetVector(&m_vPedestal, "height_pedistal");
		prop.GetString16(m_FlamesOffScript, "flames_off_script");
		prop.GetString16(m_FlamesOnScript, "flames_on_script");
	}

	s_pFountain = this;
	Stop();
}


void CCitySquareFountain::InitialUpdate(int nType)
{
	DVector vMax(300.0f, 300.0f, 300.0f);
	DVector vMin(-300.0f, -300.0f, -300.0f);
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	SetClipFlags(0);
	SetClipToFlags(0);

	ObjectMessage msg(this);
	msg.WriteByte(SFX_FOUNTAIN);
	msg.WriteFloat(m_vWater.y);
	SetWaterHeight(m_vGround.y);
	SetNextUpdate(0.001f);
}


void CCitySquareFountain::Update()
{
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_FOUNTAIN_FRAME_TIME)
		fTime = MAX_FOUNTAIN_FRAME_TIME;

	float fHeight;
	if(!m_bMoving)
	{
		m_fAngle = s_fStartAngle;
		fHeight = m_vWater.y;
	}
	else
	{
		if(m_fTime < 6.8f && fTime + m_fTime >= 6.8f)
			RunOffScript();

		m_fTime = fTime + m_fTime;
		if(m_fTime < 0.0f)
			m_fTime = 0.0f;

		if(m_fTime < s_fTurnTime)
			m_fAngle = s_fTurnSpeed * m_fTime + s_fStartAngle;
		else
			m_fAngle = s_fEndAngle;

		if(m_fTime >= 3.8f)
			fHeight = m_vPedestal.y;
		else if(m_fTime >= 1.0f)
			fHeight = m_vGround.y;
		else if(m_fTime >= 0.2f)
			fHeight = m_vRailing.y;
		else
			fHeight = m_vWater.y;
	}
	SetWaterHeight(fHeight);

	Rotation rot;
	rot.SetEuler(m_fAngle, 0.0f, 0.0f);
	g_pServerDE->SetObjectRotation(m_hObject, &rot);

	SetNextUpdate(0.001f);
}


void CCitySquareFountain::Start()
{
	if(s_pFountain && s_pFountain->m_bMoving != true)
	{
		s_pFountain->m_bMoving = true;
		s_pFountain->m_fTime = 0.0f;
	}
}


void CCitySquareFountain::Stop()
{
	if(s_pFountain)
	{
		s_pFountain->m_bMoving = false;
		s_pFountain->RunOnScript();
	}
}


void CCitySquareFountain::RunOffScript()
{
	RunScriptObject(m_FlamesOffScript);
}


void CCitySquareFountain::RunOnScript()
{
	RunScriptObject(m_FlamesOnScript);
}


void CCitySquareFountain::HideWater()
{
	if(s_pFountain)
		s_pFountain->m_bShowWater = false;
}


void CCitySquareFountain::ShowWater()
{
	if(s_pFountain)
		s_pFountain->m_bShowWater = true;
}


// The clients get the height in the user flags.
void CCitySquareFountain::SetWaterHeight(float fHeight)
{
	DDWORD dwFlags;
	if(m_bShowWater == true)
		*(float*)&dwFlags = fHeight;
	else
		*(float*)&dwFlags = WATER_HIDDEN;
	g_pServerDE->SetObjectUserFlags(m_hObject, dwFlags);
}


void CCitySquareFountain::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShowWater);
	g_pServerDE->WriteToMessageString(hWrite, m_FlamesOffScript);
	g_pServerDE->WriteToMessageString(hWrite, m_FlamesOnScript);
	SaveFloat(hWrite, m_fAngle);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vWater);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vRailing);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vGround);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPedestal);
	g_pServerDE->WriteToMessageByte(hWrite, m_bMoving);
	SaveFloat(hWrite, m_fTime);
}


void CCitySquareFountain::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_bShowWater = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_FlamesOffScript.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_FlamesOnScript.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vWater);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vRailing);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vGround);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPedestal);
	m_bMoving = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
