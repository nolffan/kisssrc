// BatSwarm.cpp -- see BatSwarm.h
//
// cshell.dll 0x20071b70 to 0x20072ac0.

#include <math.h>
#include "BatSwarm.h"
#include "Curve.h"
#include "FlyingGib.h"
#include "IndexFile.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "Rotation.h"

static BatSwarmCreator	g_BatSwarms;
static SfxRegister		g_RegisterBatSwarms(SFX_BATSWARM, &g_BatSwarms);

static Curve			g_BatSizeCurve;								// 0x201bf2d8: nothing uses it
static Curve			g_BatLagCurve;								// 0x201bf2e0

class BatCurveInit
{
	public:

						BatCurveInit()								// 0x20071cd0
		{
			g_BatLagCurve.SetLine(-1.0f, 160.0f, 0.0f, 0.0f);
			g_BatSizeCurve.AddPoint(0.0f, 0.3f);
			g_BatSizeCurve.AddPoint(0.3f, 0.8f);
			g_BatSizeCurve.AddPoint(1.0f, 0.0f);
		}
};

static BatCurveInit		g_BatCurveInit;

struct BatSlot
{
	int				x, y, z;										// +0x00: in units of 16
	float			m_vDir[3];										// +0x0c: the same, with a length of 1
	float			m_vSpeed[3];									// +0x18: of the small motion
};

static BatSlot s_Slots[MAX_BATS] =									// 0x2010e768
{
	{0, 0, 0, {0.0f, 0.0f, 1.0f}, {0.00125099998f, 0.563584983f, 0.193304002f}},
	{0, 0, 1, {0.0f, 0.0f, 1.0f}, {0.80874002f, 0.585008979f, 0.479873002f}},
	{0, -1, 0, {0.0f, -1.0f, 0.0f}, {0.350291014f, 0.895962f, 0.822839975f}},
	{0, 0, -1, {0.0f, 0.0f, -1.0f}, {0.746604979f, 0.174107999f, 0.858942986f}},
	{1, 0, 0, {1.0f, 0.0f, 0.0f}, {0.710501015f, 0.513535023f, 0.303995013f}},
	{-1, 0, 0, {-1.0f, 0.0f, 0.0f}, {0.0149849998f, 0.0914030001f, 0.364452004f}},
	{0, 1, 0, {0.0f, 1.0f, 0.0f}, {0.147312999f, 0.165898994f, 0.988524973f}},
	{-1, -1, 0, {-0.707107008f, -0.707107008f, 0.0f}, {0.445692003f, 0.119083002f, 0.00466899993f}},
	{-1, 1, 0, {-0.707107008f, 0.707107008f, 0.0f}, {0.00891099963f, 0.377880007f, 0.531663001f}},
	{-1, 0, 1, {-0.707107008f, 0.0f, 0.707107008f}, {0.57118398f, 0.601764023f, 0.607165992f}},
	{1, 0, 1, {0.707107008f, 0.0f, 0.707107008f}, {0.166234002f, 0.663044989f, 0.450789005f}},
	{0, -1, 1, {0.0f, -0.707107008f, 0.707107008f}, {0.352122992f, 0.0570390001f, 0.60768503f}},
	{1, 0, -1, {0.707107008f, 0.0f, -0.707107008f}, {0.783318996f, 0.802605987f, 0.519882977f}},
	{1, 1, 0, {0.707107008f, 0.707107008f, 0.0f}, {0.301950008f, 0.875972986f, 0.726675987f}},
	{0, -1, -1, {0.0f, -0.707107008f, -0.707107008f}, {0.955901027f, 0.925718009f, 0.539354026f}},
	{0, 1, -1, {0.0f, 0.707107008f, -0.707107008f}, {0.142337993f, 0.462080985f, 0.235328004f}},
	{-1, 0, -1, {-0.707107008f, 0.0f, -0.707107008f}, {0.862239003f, 0.209601f, 0.779655993f}},
	{1, -1, 0, {0.707107008f, -0.707107008f, 0.0f}, {0.843653977f, 0.996796012f, 0.999695003f}},
	{0, 1, 1, {0.0f, 0.707107008f, 0.707107008f}, {0.611499012f, 0.392437994f, 0.266213f}},
	{1, 1, -1, {0.57735002f, 0.57735002f, -0.57735002f}, {0.297280997f, 0.840143979f, 0.0237429999f}},
	{1, 1, 1, {0.57735002f, 0.57735002f, 0.57735002f}, {0.375865996f, 0.0926240012f, 0.67720598f}},
	{1, -1, 1, {0.57735002f, -0.57735002f, 0.57735002f}, {0.0562149994f, 0.0087890001f, 0.918789983f}},
	{-1, 1, -1, {-0.57735002f, 0.57735002f, -0.57735002f}, {0.275887012f, 0.272895992f, 0.587908983f}},
	{-1, 1, 1, {-0.57735002f, 0.57735002f, 0.57735002f}, {0.691182971f, 0.83761102f, 0.726493001f}},
	{-1, -1, -1, {-0.57735002f, -0.57735002f, -0.57735002f}, {0.484939009f, 0.205358997f, 0.743736029f}},
	{-1, -1, 1, {-0.57735002f, -0.57735002f, 0.57735002f}, {0.46845901f, 0.457960993f, 0.949155986f}},
	{1, -1, -1, {0.57735002f, -0.57735002f, -0.57735002f}, {0.744437993f, 0.108280003f, 0.599048018f}},
	{0, -2, 0, {0.0f, -1.0f, 0.0f}, {0.385235012f, 0.735008001f, 0.608965993f}},
	{0, 0, -2, {0.0f, 0.0f, -1.0f}, {0.572404981f, 0.361339003f, 0.151555002f}},
	{0, 0, 2, {0.0f, 0.0f, 1.0f}, {0.225105003f, 0.425152987f, 0.802881002f}},
	{0, 2, 0, {0.0f, 1.0f, 0.0f}, {0.517105997f, 0.989989996f, 0.751549006f}},
	{-2, 0, 0, {-1.0f, 0.0f, 0.0f}, {0.345560998f, 0.168981001f, 0.657307982f}},
	{2, 0, 0, {1.0f, 0.0f, 0.0f}, {0.491896987f, 0.0635399967f, 0.699759007f}},
	{-1, 0, 2, {-0.447214007f, 0.0f, 0.894427001f}, {0.504806995f, 0.147496f, 0.949582994f}},
	{0, 2, 1, {0.0f, 0.894427001f, 0.447214007f}, {0.141574994f, 0.905117989f, 0.692892015f}},
	{0, 1, 2, {0.0f, 0.447214007f, 0.894427001f}, {0.303048998f, 0.426557004f, 0.0703760013f}},
	{2, 1, 0, {0.894427001f, 0.447214007f, 0.0f}, {0.966612995f, 0.683187008f, 0.153233007f}},
	{0, 1, -2, {0.0f, 0.447214007f, -0.894427001f}, {0.877255023f, 0.821680009f, 0.582049012f}},
	{-1, 2, 0, {-0.447214007f, 0.894427001f, 0.0f}, {0.191350996f, 0.177891999f, 0.817193985f}},
	{-2, 0, 1, {-0.894427001f, 0.0f, 0.447214007f}, {0.475264996f, 0.155552998f, 0.503921986f}},
	{-2, 1, 0, {-0.894427001f, 0.447214007f, 0.0f}, {0.732016981f, 0.405591011f, 0.279579997f}},
	{0, 2, -1, {0.0f, 0.894427001f, -0.447214007f}, {0.56874299f, 0.682241023f, 0.755851984f}},
	{1, -2, 0, {0.447214007f, -0.894427001f, 0.0f}, {0.721915007f, 0.475295007f, 0.123020001f}},
	{2, 0, 1, {0.894427001f, 0.0f, 0.447214007f}, {0.367808998f, 0.834680974f, 0.0350960009f}},
	{-2, 0, -1, {-0.894427001f, 0.0f, -0.447214007f}, {0.517014027f, 0.662984014f, 0.426221997f}},
	{2, -1, 0, {0.894427001f, -0.447214007f, 0.0f}, {0.104677998f, 0.949338973f, 0.921383977f}},
	{0, -2, -1, {0.0f, -0.894427001f, -0.447214007f}, {0.549547017f, 0.345988005f, 0.471724987f}},
	{-1, 0, -2, {-0.447214007f, 0.0f, -0.894427001f}, {0.374980986f, 0.846979976f, 0.316873997f}},
	{2, 0, -1, {0.894427001f, 0.0f, -0.447214007f}, {0.456099004f, 0.271889001f, 0.982971013f}},
	{0, -1, -2, {0.0f, -0.447214007f, -0.894427001f}, {0.297800004f, 0.739189029f, 0.567278028f}},
	{1, 0, 2, {0.447214007f, 0.0f, 0.894427001f}, {0.195989996f, 0.761314988f, 0.839442015f}},
	{1, 0, -2, {0.447214007f, 0.0f, -0.894427001f}, {0.397655994f, 0.500899971f, 0.890164018f}},
	{-1, -2, 0, {-0.447214007f, -0.894427001f, 0.0f}, {0.0274669994f, 0.994629025f, 0.572588027f}},
	{-2, -1, 0, {-0.894427001f, -0.447214007f, 0.0f}, {0.050508f, 0.531327009f, 0.194067001f}},
	{1, 2, 0, {0.447214007f, 0.894427001f, 0.0f}, {0.843043029f, 0.626758993f, 0.657612979f}},
	{0, -2, 1, {0.0f, -0.894427001f, 0.447214007f}, {0.197851002f, 0.84215802f, 0.123324998f}},
	{0, -1, 2, {0.0f, -0.447214007f, 0.894427001f}, {0.109927997f, 0.743125975f, 0.314065993f}},
	{-2, -1, 1, {-0.816497028f, -0.408248007f, 0.408248007f}, {0.941069007f, 0.286080986f, 0.336313993f}},
	{1, -2, 1, {0.408248007f, -0.816497028f, 0.408248007f}, {0.140263006f, 0.733084977f, 0.834619999f}},
	{2, -1, 1, {0.816497028f, -0.408248007f, 0.408248007f}, {0.707998991f, 0.600238025f, 0.747214973f}},
	{-1, -2, 1, {-0.408248007f, -0.816497028f, 0.408248007f}, {0.252723992f, 0.144474998f, 0.00161699997f}},
	{2, 1, -1, {0.816497028f, 0.408248007f, -0.408248007f}, {0.0610070005f, 0.806237996f, 0.852626026f}},
	{2, 1, 1, {0.816497028f, 0.408248007f, 0.408248007f}, {0.210577995f, 0.115603998f, 0.553209007f}},
	{-2, -1, -1, {-0.816497028f, -0.408248007f, -0.408248007f}, {0.0142519996f, 0.113773003f, 0.454512f}},
	{1, -2, -1, {0.408248007f, -0.816497028f, -0.408248007f}, {0.752219975f, 0.686147988f, 0.543443024f}},
	{-1, -1, 2, {-0.408248007f, -0.408248007f, 0.816497028f}, {0.0738850012f, 0.436720014f, 0.201940998f}},
	{2, -1, -1, {0.816497028f, -0.408248007f, -0.408248007f}, {0.696219027f, 0.290353f, 0.436688989f}},
	{1, -1, -2, {0.408248007f, -0.408248007f, -0.816497028f}, {0.232428998f, 0.577867985f, 0.532579005f}},
	{-1, -1, -2, {-0.408248007f, -0.408248007f, -0.816497028f}, {0.628681004f, 0.160191998f, 0.504135013f}},
	{1, 2, -1, {0.408248007f, 0.816497028f, -0.408248007f}, {0.963042021f, 0.695761025f, 0.924802005f}},
	{-2, 1, -1, {-0.816497028f, 0.408248007f, -0.408248007f}, {0.189946994f, 0.33594799f, 0.178350002f}},
	{1, 1, -2, {0.408248007f, 0.408248007f, -0.816497028f}, {0.995177984f, 0.457441986f, 0.998016f}},
	{-2, 1, 1, {-0.816497028f, 0.408248007f, 0.408248007f}, {0.097507f, 0.625172019f, 0.0943939984f}},
	{1, -1, 2, {0.408248007f, -0.408248007f, 0.816497028f}, {0.437727004f, 0.931515992f, 0.0484329984f}},
	{1, 2, 1, {0.408248007f, 0.816497028f, 0.408248007f}, {0.894620001f, 0.290017009f, 0.227302f}},
	{-1, -2, -1, {-0.408248007f, -0.816497028f, -0.408248007f}, {0.769065976f, 0.410717994f, 0.201970994f}},
	{-1, 2, 1, {-0.408248007f, 0.816497028f, 0.408248007f}, {0.62807101f, 0.604143977f, 0.451613009f}},
	{-1, 2, -1, {-0.408248007f, 0.816497028f, -0.408248007f}, {0.466352999f, 0.597827017f, 0.634724021f}},
	{-1, 1, 2, {-0.408248007f, 0.408248007f, 0.816497028f}, {0.854793012f, 0.828791022f, 0.624774992f}},
	{1, 1, 2, {0.408248007f, 0.408248007f, 0.816497028f}, {0.720907986f, 0.565752029f, 0.375133991f}},
	{-1, 1, -2, {-0.408248007f, 0.408248007f, -0.816497028f}, {0.184270993f, 0.737906992f, 0.555131972f}},
	{-2, 0, 2, {-0.707107008f, 0.0f, 0.707107008f}, {0.905086994f, 0.242865995f, 0.188940004f}},
	{2, 0, 2, {0.707107008f, 0.0f, 0.707107008f}, {0.60472399f, 0.698508024f, 0.584613025f}},
	{-2, 2, 0, {-0.707107008f, 0.707107008f, 0.0f}, {0.351298988f, 0.494461f, 0.0803859979f}},
	{0, -2, -2, {0.0f, -0.707107008f, -0.707107008f}, {0.740745008f, 0.612048984f, 0.620379984f}},
	{2, -2, 0, {0.707107008f, -0.707107008f, 0.0f}, {0.691121995f, 0.804529011f, 0.149112999f}},
	{-2, 0, -2, {-0.707107008f, 0.0f, -0.707107008f}, {0.57603699f, 0.867733002f, 0.911557019f}},
	{2, 0, -2, {0.707107008f, 0.0f, -0.707107008f}, {0.614704013f, 0.727683008f, 0.0432140008f}},
	{2, 2, 0, {0.707107008f, 0.707107008f, 0.0f}, {0.667775989f, 0.976531029f, 0.315012008f}},
	{0, -2, 2, {0.0f, -0.707107008f, 0.707107008f}, {0.569200993f, 0.305826008f, 0.173924997f}},
	{-2, -2, 0, {-0.707107008f, -0.707107008f, 0.0f}, {0.108553998f, 0.869045019f, 0.851221979f}},
	{0, 2, 2, {0.0f, 0.707107008f, 0.707107008f}, {0.744315982f, 0.154881001f, 0.326914012f}},
	{0, 2, -2, {0.0f, 0.707107008f, -0.707107008f}, {0.0793479979f, 0.0766009986f, 0.640980005f}},
	{1, 2, 2, {0.333332986f, 0.666666985f, 0.666666985f}, {0.820002019f, 0.545090973f, 0.448255986f}},
	{-2, -2, -1, {-0.666666985f, -0.666666985f, -0.333332986f}, {0.408978999f, 0.29874599f, 0.465559989f}},
	{1, 2, -2, {0.333332986f, 0.666666985f, -0.666666985f}, {0.501205981f, 0.152654007f, 0.323038012f}},
	{2, 2, 1, {0.666666985f, 0.666666985f, 0.333332986f}, {0.737999022f, 0.313883007f, 0.826685011f}},
	{0, 3, 0, {0.0f, 1.0f, 0.0f}, {0.959074974f, 0.873347998f, 0.725027978f}},
	{-2, -2, 1, {-0.666666985f, -0.666666985f, 0.333332986f}, {0.300058007f, 0.943998992f, 0.127232f}},
	{-2, -1, -2, {-0.666666985f, -0.333332986f, -0.666666985f}, {0.0657370016f, 0.784967005f, 0.524582982f}}
};


// RETAIL BUG: the constructor fills the structure for a flare, but does not
// make the object, and does not set m_hFlare.
BatSwarm::BatSwarm(ObjectRef &object) : ObjectEffect(object)
{
	m_fAngle = 0.0f;
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_SPRITE;
	*create.m_pFlags = FLAG_VISIBLE | 0x10;
	create.SetFilename("sprites\\flares\\blueflare.spr");
	*create.m_pScale = g_vQuarter;

	for(int i=0; i < MAX_BATS; i++)
	{
		m_Bats[i].m_fNextAnim = -1.0f;
		m_Bats[i].m_bDead = false;
		m_Bats[i].m_fDeadTime = 0.0f;
	}
}


BatSwarm::~BatSwarm()
{
	if(m_hFlare)
	{
		DeleteObjectHandle(m_hFlare);
		m_hFlare = 0;
	}
	for(int i=0; i < MAX_BATS; i++)
	{
		if(m_Bats[i].m_hObject)
		{
			DeleteObjectHandle(m_Bats[i].m_hObject);
			m_Bats[i].m_hObject = 0;
		}
	}
}


bool BatSwarm::Read(HMESSAGEREAD hMessage)
{
	DVector vPos;

	m_nBats = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject);
	if(m_nBats < 0)
		m_nBats = 0;
	if(m_nBats > MAX_BATS)
		m_nBats = MAX_BATS;
	for(int i=0; i < m_nBats; i++)
		AddBat(i);
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	m_Velocity.Init(&vPos);
	return true;
}


void BatSwarm::Update(float fTime)
{
	DVector vPos;

	m_fAngle += fTime * 6.0f;
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	int nBats = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject);
	if(nBats < 0)
		nBats = 0;
	else if(nBats > MAX_BATS)
		nBats = MAX_BATS;
	UpdateAnims(fTime);
	KillBats(nBats);
	for(int i=m_nBats; i < nBats; i++)
		AddBat(i);
	m_nBats = nBats;
	m_Velocity.Update(&vPos, fTime);
	PlaceBats(&vPos);
	DeleteDeadBats(fTime);
}


void BatSwarm::PlaceBats(DVector *pPos)
{
	DVector vDir;

	m_Velocity.GetVelocity(&vDir);
	float fMagSqr = VEC_MAGSQR(vDir);
	if(fMagSqr < 0.0001f)
	{
		VEC_SET(vDir, 0.0f, 0.0f, 1.0f);
	}
	else
	{
		float fScale = 1.0f / (float)sqrt(fMagSqr);
		VEC_MULSCALAR(vDir, vDir, fScale);
	}
	Rotation rot;
	rot.Align(&vDir, &g_vUp);
	for(int i=0; i < MAX_BATS; i++)
	{
		if(!m_Bats[i].m_hObject)
			break;
		PlaceBat(i, pPos, &vDir, &rot);
	}
}


void BatSwarm::UpdateAnims(float fTime)
{
	for(int i=0; i < m_nBats; i++)
	{
		if(m_Bats[i].m_fNextAnim >= 0.0f)
		{
			m_Bats[i].m_fNextAnim -= fTime;
			if(m_Bats[i].m_fNextAnim < 0.0f)
			{
				g_pClientDE->ResetModelAnimation(m_Bats[i].m_hObject);
				m_Bats[i].m_fNextAnim = RandomOffset(2.0f, 0.0f);
			}
		}
	}
}


void BatSwarm::KillBats(int nBats)
{
	for(int i=nBats; i < m_nBats; i++)
	{
		DVector vPos, vVel;
		DRotation rot;
		Bat *pBat = &m_Bats[i];

		pBat->m_bDead = true;
		pBat->m_fDeadTime = 0.0f;
		g_pClientDE->GetObjectPos(pBat->m_hObject, &vPos);
		m_Velocity.GetVelocity(&vVel);
		float fSpeed = VEC_MAG(vVel);
		float fScale = 1.0f / fSpeed;
		VEC_MULSCALAR(vVel, vVel, fScale);
		g_pClientDE->GetObjectRotation(pBat->m_hObject, &rot);
		g_FlyingGibs.AddNumber(&vPos, &vVel, (Rotation*)&rot, g_pGibIndices->FindFile("models/creatures/batwing.abc"), 0, fSpeed, 1.0f);
		if(pBat->m_hObject)
		{
			DeleteObjectHandle(pBat->m_hObject);
			pBat->m_hObject = 0;
		}
	}
}


void BatSwarm::DeleteDeadBats(float fTime)
{
	for(int i=m_nBats; i < MAX_BATS; i++)
	{
		Bat *pBat = &m_Bats[i];
		if(pBat->m_hObject)
		{
			pBat->m_fDeadTime += fTime;
			if(pBat->m_fDeadTime > 1.0f)
			{
				if(pBat->m_hObject)
				{
					DeleteObjectHandle(pBat->m_hObject);
					pBat->m_hObject = 0;
				}
			}
		}
	}
}


bool BatSwarm::IsDone()
{
	return false;
}


void BatSwarm::AddBat(int i)
{
	if(i < 0 || i >= MAX_BATS)
		return;

	Bat *pBat = &m_Bats[i];
	if(pBat->m_hObject)
	{
		DeleteObjectHandle(pBat->m_hObject);
		pBat->m_hObject = 0;
	}

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_MODEL;
	*create.m_pFlags = FLAG_VISIBLE;
	create.SetFilename("models\\creatures\\batwing.abc");
	create.SetSkinName("skins\\creatures\\batwing.dtx");
	VEC_SET(*create.m_pScale, 1.0f, 1.0f, 1.0f);
	HLOCALOBJ hObject = CreateObject(&create);
	if(!hObject)
		return;
	pBat->m_hObject = hObject;
	g_pClientDE->SetObjectColor(hObject, 1.0f, 1.0f, 1.0f, 0.9f);
	g_pClientDE->SetModelAnimation(hObject, g_pClientDE->GetAnimIndex(hObject, "Fly"));
	m_Bats[i].m_fNextAnim = RandomOffset(2.0f, 0.0f);
	m_Bats[i].m_bDead = false;
}


void BatSwarm::PlaceBat(int i, DVector *pPos, DVector *pDir, Rotation *pRot)
{
	DVector vPos;

	if(i < 0 || i >= MAX_BATS)
		return;
	if(!m_Bats[i].m_hObject)
		return;

	BatSlot *pSlot = &s_Slots[i];
	float x = pSlot->x * 16.0f;
	float y = pSlot->y * 16.0f;
	float z = pSlot->z * 16.0f;
	float fLag = -(g_BatLagCurve.Get(pDir->x * pSlot->m_vDir[0] + pDir->y * pSlot->m_vDir[1] + pDir->z * pSlot->m_vDir[2]) * m_nBats * 0.01f);
	VEC_SET(vPos, fLag * pDir->x + x, fLag * pDir->y + y, fLag * pDir->z + z);
	vPos.x += (float)sin(pSlot->m_vSpeed[0] * m_fAngle) * 8.0f;
	vPos.y += (float)sin(pSlot->m_vSpeed[1] * m_fAngle) * 8.0f;
	vPos.z += (float)sin(pSlot->m_vSpeed[2] * m_fAngle) * 8.0f;
	VEC_ADD(vPos, vPos, *pPos);
	g_pClientDE->SetObjectRotation(m_Bats[i].m_hObject, pRot);
	g_pClientDE->SetObjectPos(m_Bats[i].m_hObject, &vPos);
}
