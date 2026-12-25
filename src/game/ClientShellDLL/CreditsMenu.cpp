// CreditsMenu.cpp -- the names of the people who made the game.
//
// cshell.dll 0x20001030 to 0x20004180. The names are ours.

#include <windows.h>
#include <stdio.h>
#include "CreditsMenu.h"
#include "ClientUtil.h"
#include "ConVar.h"
#include "DisplayMgr.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MotionMath.h"
#include "MusicMgr.h"
#include "ObjectCreate.h"
#include "Random.h"

#define PI			3.14159274f
#define PITCH_LIMIT	1.47079635f

static char	*g_LogoNodes[NUM_LOGO_NODES] =		// 0x20109460
{
	"#BottomPoint",
	"#RightPoint",
	"#LeftPoint",
	"#TriTop",
	"#TriRight",
	"#TriLeft",
	"#InnerBottom",
	"#InnerRight",
	"#InnerLeft"
};

static Star	*g_pNearStars[MAX_NEAR_STARS];		// 0x201280f0: the stars with a light
static int	g_nFrame;							// 0x20128130


CreditsMenu::CreditsMenu()
{
	memset(m_pStarLights, 0, sizeof(m_pStarLights));
	memset(m_pBolts, 0, sizeof(m_pBolts));
	m_pStarField = 0;
	m_bLoaded = false;
	m_fOldFogEnable = 0.0f;
}


CreditsMenu::~CreditsMenu()
{
	CreditsMenu::Term();
}


// It does not call Menu::Term.
void CreditsMenu::Term()
{
	char sValue[0x40];
	int i;

	m_Camera.Term();
	m_Logo.Term();
	if(m_pStarField)
	{
		delete m_pStarField;
		m_pStarField = 0;
	}
	m_Lights.Term();
	m_Objects.Clear();
	m_pMenuMgr->m_bDrawRoot = true;
	for(i=0; i < MAX_NEAR_STARS; i++)
	{
		if(m_pStarLights[i])
		{
			delete m_pStarLights[i];
			m_pStarLights[i] = 0;
		}
	}
	for(i=0; i < NUM_CREDITS_BOLTS; i++)
	{
		if(m_pBolts[i])
		{
			delete m_pBolts[i];
			m_pBolts[i] = 0;
		}
	}
	m_Text.Clear();

	if(m_bLoaded == true)
	{
		_snprintf(sValue, sizeof(sValue)-1, "%.2f", m_fOldFogEnable);
		g_pCommonLT->SetConVar("FogEnable", sValue);
		_snprintf(sValue, sizeof(sValue)-1, "%.2f", m_fOldFarZ);
		g_pCommonLT->SetConVar("FarZ", sValue);
	}
}


void CreditsMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void CreditsMenu::Load()
{
	Term();
	g_nFrame = 0;
	Menu::Load();
	m_pStarField = new StarField(2048.0f);

	DDWORD nWidth = m_pDisplay->m_nWidth;
	DDWORD nHeight = m_pDisplay->m_nHeight;
	m_Logo.Create();
	m_Camera.Create(m_Logo.m_hObject, nWidth, nHeight, 0.224399477f, 0.52359879f);
	m_Camera.Update(0.0f);
	CreateStars();
	CreateLights();
	m_pMenuMgr->m_bDrawRoot = false;
	m_pDisplay->RequestClear();
	m_pCursor->ForgetBackground();
	g_pClientDE->RenderUnknownF8(1);
	g_pCommonLT->RunConsoleString("SkyBox textures/credits/sky");
	m_Font.Init(g_pClientDE, m_pDisplay, "interface/menu_big.pcf", true);

	m_Text.Add(CREDITS_PICTURE, "Textures/credits/ThirdlawLogo.pcx");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "2D Art and Modeling");
	m_Text.Add(CREDITS_TEXT, "Andy Chang");
	m_Text.Add(CREDITS_TEXT, "Mark Morgan");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Level Design");
	m_Text.Add(CREDITS_TEXT, "Matt Hooper");
	m_Text.Add(CREDITS_TEXT, "Sverre Kvernmo");
	m_Text.Add(CREDITS_TEXT, "David Namaksy");
	m_Text.Add(CREDITS_TEXT, "Steve Rescoe");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Modeling and Animation");
	m_Text.Add(CREDITS_TEXT, "Ronn Harbin");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Music and Sound");
	m_Text.Add(CREDITS_TEXT, "Will Loconto");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Programming");
	m_Text.Add(CREDITS_TEXT, "Mike Maynard");
	m_Text.Add(CREDITS_TEXT, "Jonathan Wright");
	m_Text.Add(CREDITS_TEXT, "Adam Hayek", "Adam \"Broken\" Hayek");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Producer and Biz");
	m_Text.Add(CREDITS_TEXT, "Pamela Wolford");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Voice Acting");
	m_Text.Add(CREDITS_TEXT, "Jason Hall");
	m_Text.Add(CREDITS_TEXT, "Asci Lapp");
	m_Text.Add(CREDITS_TEXT, "Ada Lynn");
	m_Text.Add(CREDITS_TEXT, "Coco Penny");
	m_Text.Add(CREDITS_TEXT, "Duncan Quarterway");
	m_Text.Add(CREDITS_TEXT, "Sparky Vanderford");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Manual");
	m_Text.Add(CREDITS_TEXT, "William Haskins");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Unprofessional Internet Hires");
	m_Text.Add(CREDITS_TEXT, "Cleaner");
	m_Text.Add(CREDITS_TEXT, "Dabug");
	m_Text.Add(CREDITS_TEXT, "Lazerhead");
	m_Text.Add(CREDITS_TEXT, "Nelno the Amoeba");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Galactic Domination Program");
	m_Text.Add(CREDITS_PICTURE, "textures/credits/mega.pcx");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "Based on Comic Book Elements");
	m_Text.Add(CREDITS_TITLE, "and Storylines Created By");
	m_Text.Add(CREDITS_TEXT, "Todd McFarlane");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Todd McFarlane Productions");
	m_Text.Add(CREDITS_TEXT, "Terry Fitzgerald");
	m_Text.Add(CREDITS_TEXT, "Christine Finch");
	m_Text.Add(CREDITS_TEXT, "Brian Holguin");
	m_Text.Add(CREDITS_TEXT, "Angel Medina");
	m_Text.Add(CREDITS_TEXT, "Brent Ashe");
	m_Text.Add(CREDITS_TEXT, "Ashley Wood");
	m_Text.Add(CREDITS_TEXT, "Dion Bozman");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Parity TMS");
	m_Text.Add(CREDITS_TEXT, "Antonella Esposito");
	m_Text.Add(CREDITS_TEXT, "Marie Sauvestre");
	m_Text.Add(CREDITS_TEXT, "Agnes Twyford");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Take 2 Germany");
	m_Text.Add(CREDITS_TEXT, "Lokalisation: Schneck & Deny Media");
	m_Text.Add(CREDITS_TEXT, "Christian Leibold");
	m_Text.Add(CREDITS_TEXT, "Ken Jordan");
	m_Text.Add(CREDITS_TEXT, "Svend Nissen");
	m_Text.Add(CREDITS_TEXT, "Gabriel Wunderlich");
	m_Text.Add(CREDITS_TEXT, "Allie West");
	m_Text.Add(CREDITS_TEXT, "Sajjid Majjid");
	m_Text.Add(CREDITS_TEXT, "Darren Anderson");
	m_Text.Add(CREDITS_TEXT, "John Broadbridge");
	m_Text.Add(CREDITS_TEXT, "Manab Roy");
	m_Text.Add(CREDITS_TEXT, "Rachel England-Brassy");
	m_Text.Add(CREDITS_TEXT, "Sarah Seaby");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Talsonsoft QA");
	m_Text.Add(CREDITS_TEXT, "Phil Santiago");
	m_Text.Add(CREDITS_TEXT, "Lisa Nawrot");
	m_Text.Add(CREDITS_TEXT, "Chien Yu");
	m_Text.Add(CREDITS_TEXT, "Ron Johnson");
	m_Text.Add(CREDITS_TEXT, "Chris Larkin");
	m_Text.Add(CREDITS_TEXT, "Pete Stewart");
	m_Text.Add(CREDITS_TEXT, "Mike Ma");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Code Ninjas");
	m_Text.Add(CREDITS_TEXT, "Mike Maynard");
	m_Text.Add(CREDITS_TEXT, "Jonathan Wright");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Special Thanks");
	m_Text.Add(CREDITS_TEXT, "Andrew \"Menu Ninja\" Welch");
	m_Text.Add(CREDITS_TEXT, "Mike Dussault");
	m_Text.Add(CREDITS_TEXT, "Chelsea Lanzer");
	m_Text.Add(CREDITS_TEXT, "Gabriel Hooper");
	m_Text.Add(CREDITS_TEXT, "Jacob Gilley");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TITLE, "Extra Special Thanks");
	m_Text.Add(CREDITS_TEXT, "To all the wives, family and");
	m_Text.Add(CREDITS_TEXT, "significant others who have barely");
	m_Text.Add(CREDITS_TEXT, "seen any of us for the past 18 months.");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "Guitar Samples:");
	m_Text.Add(CREDITS_TEXT, "Steve Stevens Guitar Sample Collection");
	m_Text.Add(CREDITS_TEXT, "(C) 1994 East West Communications, Inc.");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "Uses Smacker Video Technology and");
	m_Text.Add(CREDITS_TEXT, "(C) 1994-2000 Rad Game Tools, Inc.");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "Uses Miles Sound System");
	m_Text.Add(CREDITS_TEXT, "(C) 1994-2000 Rad Game Tools, Inc.");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "", "Bunny Rocks!");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_PICTURE, "textures/credits/nelno.pcx");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");
	m_Text.Add(CREDITS_TEXT, "");

	m_Text.Start(m_pDisplay, "textures/credits/underline.pcx");
	g_pMusicMgr->LoadSong("tallyscreen", 1);
	g_pMusicMgr->Play("tallyscreen");
	g_pMusicMgr->SetVolume(1);
	g_pMusicMgr->SetLoop(false);

	m_fOldFogEnable = GetVarFloat("FogEnable");
	m_fOldFarZ = GetVarFloat("FarZ");
	g_pCommonLT->SetConVar("FogEnable", "0");
	g_pCommonLT->SetConVar("FarZ", "10000");
	m_bLoaded = true;
}


void CreditsMenu::Apply()
{
	Term();
	g_pClientDE->RenderUnknownF8(0);
	g_pMusicMgr->LoadSong("menu", 2);
	g_pMusicMgr->Play("menu");
	g_pMusicMgr->SetVolume(1);
	g_pMusicMgr->SetLoop(false);
}


void CreditsMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	g_nFrame++;
	m_Nodes.Clear();
	UpdateScene();
	FillObjects();
	DrawScene();
	m_Text.Draw(hDest, m_pDisplay, &m_Font, g_pClientDE->GetFrameTime());
}


void CreditsMenu::Update()
{
}


bool CreditsMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive && (nKey == VK_ESCAPE || nKey == VK_RBUTTON))
	{
		Apply();
		m_pMenuMgr->SetMenu(m_pParent);
	}
	return true;
}


void CreditsMenu::Start()
{
	if(m_bActive)
		m_nSelected = 0;
}


bool CreditsMenu::IsMouseOverItem()
{
	return false;
}


void CreditsMenu::CreateStars()
{
	DVector vPos;

	m_pStarField->m_nCellSize = 384;
	m_pStarField->SetRadius(1536.0f);
	g_pClientDE->GetObjectPos(m_Camera.m_hCamera, &vPos);
	m_pStarField->SetPos(&vPos);
	m_pStarField->Fill();
}


void CreditsMenu::CreateLights()
{
	int i;

	SceneLight *pLight = new SceneLight;
	pLight->Create(0);
	pLight->SetMove(LIGHTMOVE_WITH, m_Camera.m_hCamera);
	pLight->SetColor(0.75f, 0.75f, 0.75f);
	pLight->SetRadius(8192.0f);
	m_Lights.Add(pLight);

	for(i=0; i < MAX_NEAR_STARS; i++)
	{
		pLight = new SceneLight;
		pLight->Create(0);
		pLight->SetMove(LIGHTMOVE_WITH, 0);
		pLight->SetColor(0.25f, 0.25f, 1.0f);
		pLight->SetRadius(128.0f);
		m_pStarLights[i] = pLight;
	}

	for(i=0; i < NUM_CREDITS_BOLTS; i++)
		m_pBolts[i] = new CreditsBolt;
}


void CreditsMenu::FillObjects()
{
	m_Objects.Clear();
	m_Objects.Add(m_Logo.m_hObject);
	AddStars();
	AddLights();
	AddBolts();
}


// The stars near the camera get a light and lightning.
void CreditsMenu::AddStars()
{
	DVector vCamera, vStar, vDist, vScale;

	StarPool *pPool = m_pStarField->m_pStars;
	g_pClientDE->GetObjectPos(m_Camera.m_hCamera, &vCamera);
	float fMaxDist = m_pStarField->m_fDiagonal;
	float fTime = g_pClientDE->GetTime();
	float fNearest = 256.0f;
	int i;

	if(pPool)
	{
		for(Star *pStar=pPool->m_pUsed; pStar; pStar=pStar->m_pNext)
		{
			g_pClientDE->GetObjectPos(pStar->m_hObject, &vStar);
			VEC_SUB(vDist, vCamera, vStar);
			float fDist = VEC_MAG(vDist);

			int nLight = -1;
			for(i=0; i < MAX_NEAR_STARS; i++)
			{
				if(pStar == g_pNearStars[i])
				{
					nLight = i;
					break;
				}
			}
			if(nLight >= 0 && fDist > 512.0f)
				g_pNearStars[nLight] = 0;
			else if(fDist < fNearest && nLight < 0)
			{
				fNearest = fDist;
				for(i=0; i < MAX_NEAR_STARS; i++)
				{
					if(!g_pNearStars[i])
					{
						g_pNearStars[i] = pStar;
						break;
					}
				}
			}

			float fScale = 1.0f - fDist / fMaxDist;
			if(fScale < 0.0f)
				fScale = 0.0f;
			float fFade = (fTime - pStar->m_fStartTime) * 4.0f;
			if(fFade > 1.0f)
				fFade = 1.0f;
			fScale *= fFade;
			VEC_SET(vScale, fScale, fScale, fScale);
			g_pClientDE->SetObjectScale(pStar->m_hObject, &vScale);
			m_Objects.Add(pStar->m_hObject);
		}
	}

	for(i=0; i < MAX_NEAR_STARS; i++)
	{
		if(g_pNearStars[i])
		{
			m_pStarLights[i]->SetMove(LIGHTMOVE_WITH, g_pNearStars[i]->m_hObject);
			Strike(g_pNearStars[i]);
		}
		else
			m_pStarLights[i]->SetMove(LIGHTMOVE_WITH, 0);
	}
}


void CreditsMenu::AddLights()
{
	int i;

	for(i=0; i < m_Lights.m_nLights; i++)
	{
		SceneLight *pLight = m_Lights.m_pLights[i];
		if(pLight)
		{
			if(pLight->m_hLight)
				m_Objects.Add(pLight->m_hLight);
			if(pLight->m_hSprite)
				m_Objects.Add(pLight->m_hSprite);
		}
	}

	for(i=0; i < MAX_NEAR_STARS; i++)
	{
		if(m_pStarLights[i]->m_hObject)
		{
			if(m_pStarLights[i]->m_hLight)
				m_Objects.Add(m_pStarLights[i]->m_hLight);
		}
	}
}


void CreditsMenu::AddBolts()
{
	for(int i=0; i < NUM_CREDITS_BOLTS; i++)
	{
		HLOCALOBJ hLines = m_pBolts[i]->m_pLightning->m_hLines;
		if(hLines && m_pBolts[i]->m_pStar && m_pBolts[i]->m_nFrame == g_nFrame)
		{
			m_Objects.Add(hLines);
			if(m_pBolts[i]->m_pLightning->m_hEndFlare)
				m_Objects.Add(m_pBolts[i]->m_pLightning->m_hEndFlare);
		}
	}
}


void CreditsMenu::MoveStars(float fTime)
{
	DVector vPos;

	g_pClientDE->GetObjectPos(m_Camera.m_hCamera, &vPos);
	m_pStarField->Move(&vPos);
}


void CreditsMenu::UpdateLights(float fTime)
{
	int i;

	for(i=0; i < m_Lights.m_nLights; i++)
	{
		if(m_Lights.m_pLights[i])
			m_Lights.m_pLights[i]->Update(fTime);
	}
	for(i=0; i < MAX_NEAR_STARS; i++)
	{
		if(m_pStarLights[i] && m_pStarLights[i]->m_hObject)
			m_pStarLights[i]->Update(fTime);
	}
}


void CreditsMenu::UpdateScene()
{
	float fTime = g_pClientDE->GetFrameTime();

	if(fTime > 0.1f)
		fTime = 0.1f;
	MoveStars(fTime);
	m_Logo.Update(fTime);
	m_Camera.Update(fTime);
	UpdateLights(fTime);
}


void CreditsMenu::DrawScene()
{
	g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, 0);
	g_pClientDE->EndOptimized2D();
	g_pClientDE->RenderObjects(m_Camera.m_hCamera, m_Objects.m_hObjects, m_Objects.m_nObjects);
	g_pClientDE->StartOptimized2D();
}


void CreditsMenu::Strike(Star *pStar)
{
	DVector vStar, vNode, vDist;
	DRotation rNode;
	int i;

	if(!pStar)
		return;

	g_pClientDE->GetObjectPos(pStar->m_hObject, &vStar);
	float fNearest = 10000.0f;
	int nNode = NUM_LOGO_NODES;
	for(i=0; i < NUM_LOGO_NODES; i++)
	{
		if(!m_Nodes.m_Nodes[i].m_bValid)
		{
			g_pClientDE->GetModelNodeTransform(m_Logo.m_hObject, g_LogoNodes[i], &m_Nodes.m_Nodes[i].m_vPos, &rNode);
			m_Nodes.m_Nodes[i].m_bValid = true;
		}
		VEC_COPY(vNode, m_Nodes.m_Nodes[i].m_vPos);
		VEC_SUB(vDist, vNode, vStar);
		float fDist = VEC_MAG(vDist);
		if(fDist < fNearest)
		{
			fNearest = fDist;
			nNode = i;
		}
	}
	if(nNode == NUM_LOGO_NODES)
		return;

	if(!m_Nodes.m_Nodes[nNode].m_bValid)
	{
		g_pClientDE->GetModelNodeTransform(m_Logo.m_hObject, g_LogoNodes[nNode], &m_Nodes.m_Nodes[nNode].m_vPos, &rNode);
		m_Nodes.m_Nodes[nNode].m_bValid = true;
	}
	VEC_COPY(vNode, m_Nodes.m_Nodes[nNode].m_vPos);

	int nFree = -1;
	bool bFound = false;
	for(i=0; i < NUM_CREDITS_BOLTS; i++)
	{
		if(nFree == -1 && (!m_pBolts[i]->m_pStar || m_pBolts[i]->m_nFrame != g_nFrame))
			nFree = i;
		if(m_pBolts[i]->m_pStar == pStar)
		{
			bFound = true;
			break;
		}
	}

	if(i == NUM_CREDITS_BOLTS && nFree != -1 && !bFound)
	{
		i = nFree;
		m_pBolts[i]->m_pStar = pStar;
		m_pBolts[i]->m_pLightning->m_fWidth = Random(3.0f, 5.0f) * 0.5f;
		m_pBolts[i]->m_pLightning->Create(&vStar, &vNode);
	}
	else if(bFound)
	{
		if(m_pBolts[i]->m_nNode == nNode)
			m_pBolts[i]->m_pLightning->Update(g_pClientDE->GetFrameTime(), &vStar, &vNode);
		else
			m_pBolts[i]->m_pLightning->Create(&vStar, &vNode);
	}
	else
		return;
	m_pBolts[i]->m_nNode = nNode;
	m_pBolts[i]->m_nFrame = g_nFrame;
}


void CreditsLights::Add(SceneLight *pLight)
{
	if(m_nLights >= MAX_CREDITS_LIGHTS)
	{
		if(pLight)
			delete pLight;
		return;
	}
	m_pLights[m_nLights] = pLight;
	m_nLights++;
}


void CreditsLights::Term()
{
	for(int i=0; i < m_nLights; i++)
	{
		SceneLight *pLight = m_pLights[i];
		if(pLight)
			delete pLight;
		m_pLights[i] = 0;
	}
	m_nLights = 0;
}


static inline void AddAngle(float *pAngle, float fChange)
{
	*pAngle += fChange;
	if(*pAngle < 0.0f)
		*pAngle += PI * 2.0f;
	else if(*pAngle > PI * 2.0f)
		*pAngle -= PI * 2.0f;
}


// Nothing uses this function. If fDist is less than 0, it keeps the distance.
void OrbitObject2(HLOCALOBJ hObject, DVector vCenter, float *pPitch, float fPitchChange, float *pYaw, float fYawChange, float fDist, bool bLimitPitch)
{
	DVector vPos, vNew, vDir, vUp, vRight;
	DRotation rRot;

	g_pClientDE->GetObjectPos(hObject, &vPos);
	VEC_SUB(vDir, vPos, vCenter);
	if(fDist < 0.0f)
		fDist = VEC_MAG(vDir);
	float fScale = VEC_INVMAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fScale);

	AddAngle(pYaw, fYawChange);
	if(bLimitPitch == true)
	{
		*pPitch += fPitchChange;
		if(*pPitch > PITCH_LIMIT)
			*pPitch = PITCH_LIMIT;
		else if(*pPitch < -PITCH_LIMIT)
			*pPitch = -PITCH_LIMIT;
	}
	else
		AddAngle(pPitch, fPitchChange);

	g_pClientDE->SetupEuler(&rRot, *pPitch, *pYaw, 0.0f);
	g_pClientDE->GetRotationVectors(&rRot, &vUp, &vRight, &vDir);
	g_pClientDE->SetObjectRotation(hObject, &rRot);
	VEC_MULSCALAR(vNew, vDir, fDist);
	VEC_MULSCALAR(vNew, vNew, -1.0f);
	VEC_ADD(vNew, vNew, vCenter);
	g_pClientDE->SetObjectPos(hObject, &vNew);
}


void TurnVector(DVector *pVector, float fPitch, float fYaw, float fRoll, float fTime, DVector *pOut)
{
	DVector vUp, vRight;
	DRotation rRot;
	float y;

	float fLength = VEC_MAG(*pVector);
	float fScale = 1.0f / fLength;
	pVector->x *= fScale;
	pVector->y = y = pVector->y * fScale;
	pVector->z *= fScale;
	if(y > 0.95f || y < -0.95f)
		g_pClientDE->AlignRotation(&rRot, pVector, &g_vAxisZ);
	else
		g_pClientDE->AlignRotation(&rRot, pVector, &g_vUp);

	if(fYaw != 0.0f)
		g_pClientDE->RotateAroundAxis(&rRot, &g_vUp, fYaw * fTime);
	if(fPitch != 0.0f)
		g_pClientDE->RotateAroundAxis(&rRot, &g_vUnitX, fPitch * fTime);
	if(fRoll != 0.0f)
		g_pClientDE->RotateAroundAxis(&rRot, &g_vAxisZ, fRoll * fTime);
	g_pClientDE->GetRotationVectors(&rRot, &vUp, &vRight, pOut);
	VEC_MULSCALAR(*pOut, *pOut, fLength);
}


void CreditsCamera::Create(HLOCALOBJ hTarget, DDWORD nWidth, DDWORD nHeight, float fPitchSpeed, float fYawSpeed)
{
	DVector vTarget, vPos;
	DRotation rRot;

	ObjectCreate create(OT_CAMERA);
	m_hCamera = CreateObject(&create);
	if(!m_hCamera)
		return;

	m_fYawSpeed = fYawSpeed;
	m_fPitchSpeed = fPitchSpeed;
	m_hTarget = hTarget;
	VEC_SET(m_vOffset, 0.0f, 0.0f, -128.0f);
	g_pClientDE->GetObjectPos(hTarget, &vTarget);
	VEC_ADD(vPos, vTarget, m_vOffset);
	g_pClientDE->SetObjectPos(m_hCamera, &vPos);
	g_pCommonLT->SetupEuler(rRot, 0.0f, 0.0f, 0.0f);
	g_pClientDE->SetObjectRotation(m_hCamera, &rRot);
	g_pClientDE->SetCameraRect(m_hCamera, DTRUE, 0, 0, nWidth, nHeight);
	g_pClientDE->SetCameraFOV(m_hCamera, PI / 2.0f, nHeight * (PI / 2.0f) / nWidth);
}


void CreditsCamera::Term()
{
	if(m_hCamera)
	{
		g_pClientDE->DeleteObject(m_hCamera);
		m_hCamera = 0;
	}
}


void CreditsCamera::PointAt(HLOCALOBJ hObject)
{
	DVector vPos, vTarget, vDir;
	DRotation rRot;

	if(!hObject)
		return;
	g_pClientDE->GetObjectPos(m_hCamera, &vPos);
	g_pClientDE->GetObjectPos(hObject, &vTarget);
	VEC_SUB(vDir, vTarget, vPos);
	float fScale = VEC_INVMAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fScale);
	g_pClientDE->AlignRotation(&rRot, &vDir, &g_vUp);
	g_pClientDE->SetObjectRotation(m_hCamera, &rRot);
}


void CreditsCamera::Update(float fTime)
{
	DVector vPos;

	if(!m_hTarget)
		return;
	TurnVector(&m_vOffset, m_fPitchSpeed, m_fYawSpeed, 0.0f, fTime, &m_vOffset);
	g_pClientDE->GetObjectPos(m_hTarget, &vPos);
	VEC_ADD(vPos, vPos, m_vOffset);
	g_pClientDE->SetObjectPos(m_hCamera, &vPos);
	PointAt(m_hTarget);
}


void CreditsLogo::Create()
{
	DVector vPos;
	DRotation rRot;

	ObjectCreate create(OT_MODEL);
	create.SetFilename("models/credits/thirdlaw.abc");
	create.SetSkinName("textures/envmap_only.dtx");
	create.SetEnvMapName("textures/elec.dtx");
	*create.m_pFlags = FLAG_VISIBLE | 0x08 | FLAG_ENVIRONMENTMAP;
	m_hObject = CreateObject(&create);
	if(!m_hObject)
		return;

	VEC_SET(vPos, 0.0f, 0.0f, 1000.0f);
	g_pClientDE->SetObjectPos(m_hObject, &vPos);
	g_pClientDE->SetupEuler(&rRot, 0.0f, 0.0f, 0.0f);
	g_pClientDE->SetObjectRotation(m_hObject, &rRot);
	VEC_SET(m_vVelocity, 0.0f, 0.0f, 512.0f);
	m_fNextTurn = g_pClientDE->GetTime() + 1.0f;

	DVector vDir;
	VEC_SET(vDir, 0.0f, 0.0f, 1.0f);
	g_pClientDE->AlignRotation(&m_rTurn, &vDir, &g_vUp);
}


void CreditsLogo::Update(float fTime)
{
	DVector vPos, vMove, vDir, vUp, vRight;
	DRotation rTurn;

	float fSpeed = VEC_MAG(m_vVelocity);
	float fNow = g_pClientDE->GetTime();
	if(fNow >= m_fNextTurn)
	{
		RandomizeRotation(&m_rTurn, &rTurn, PI / 2.0f);
		m_rTurn = rTurn;
		m_fNextTurn = Random(0.0f, 2.0f) + fNow + 0.5f;
	}
	g_pClientDE->GetRotationVectors(&m_rTurn, &vUp, &vRight, &vDir);

	float fChange = fTime * 250.0f;
	VEC_MULSCALAR(vDir, vDir, fChange);
	VEC_ADD(vMove, vDir, m_vVelocity);
	float fScale = VEC_INVMAG(vMove);
	VEC_MULSCALAR(vMove, vMove, fScale);
	VEC_MULSCALAR(m_vVelocity, vMove, fSpeed);
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	VEC_MULSCALAR(vMove, m_vVelocity, fTime);
	VEC_ADD(vPos, vPos, vMove);
	g_pClientDE->SetObjectPos(m_hObject, &vPos);
}


CreditsBolt::CreditsBolt()
{
	m_pStar = 0;
	m_nNode = NUM_LOGO_NODES;
	m_pLightning = new Lightning;
	m_pLightning->m_fDelay = 0.1f;
	m_pLightning->m_fMinLength = 16.0f;
	m_nFrame = g_nFrame-1;
}


CreditsBolt::~CreditsBolt()
{
	m_pStar = 0;
	if(m_pLightning)
	{
		delete m_pLightning;
		m_pLightning = 0;
	}
}


void CreditsText::Start(DisplayMgr *pDisplay, char *pUnderline)
{
	m_fTime = 0.0f;
	if(m_hUnderline)
		g_pClientDE->DeleteSurface(m_hUnderline);
	m_hUnderline = g_pClientDE->CreateSurfaceFromBitmap(pUnderline);
	if(m_hUnderline)
	{
		HDECOLOR hColor = g_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
		g_pClientDE->OptimizeSurface(m_hUnderline, hColor);
	}
}


void CreditsText::Draw(HSURFACE hDest, DisplayMgr *pDisplay, BitmapFont *pFont, float fTime)
{
	if(GetAsyncKeyState(VK_SHIFT) & 0x80)
		fTime *= 10.0f;
	m_fTime += fTime;
	if(m_fTime > pFont->GetHeight() * m_nLines * 1.5f / m_fSpeed)
		m_fTime = 0.0f;

	DDWORD nHeight = pDisplay->m_nHeight;
	DDWORD nWidth = pDisplay->m_nWidth;
	float y = nHeight - m_fTime * m_fSpeed;
	for(CreditsLine *pLine=m_pFirst; pLine; pLine=pLine->m_pNext)
		pLine->Draw(hDest, pFont, nWidth, nHeight, &y, m_hUnderline);
}


void CreditsText::Add(int nType, char *pText, char *pSecretText)
{
	CreditsLine *pLine = new CreditsLine;
	if(!pLine)
		return;

	m_nLines++;
	pLine->m_nType = nType;
	CopyName(pLine->m_Text, pText);
	if(!pSecretText)
		pLine->m_SecretText[0] = 0;
	else
		CopyName(pLine->m_SecretText, pSecretText);

	if(nType == CREDITS_PICTURE)
	{
		pLine->m_hPicture = g_pClientDE->CreateSurfaceFromBitmap(pText);
		pLine->m_hTransparent = g_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
		if(pLine->m_hPicture)
			g_pClientDE->OptimizeSurface(pLine->m_hPicture, pLine->m_hTransparent);
	}

	if(!m_pFirst)
	{
		m_pFirst = pLine;
		return;
	}
	CreditsLine *pLast = m_pFirst;
	while(pLast->m_pNext)
		pLast = pLast->m_pNext;
	pLast->m_pNext = pLine;
}


void CreditsText::Add(int nType, char *pText)
{
	Add(nType, pText, 0);
}


void CreditsLine::Draw(HSURFACE hDest, BitmapFont *pFont, DDWORD nWidth, DDWORD nHeight, float *pY, HSURFACE hUnderline)
{
	if(m_nType == CREDITS_TEXT || m_nType == CREDITS_TITLE)
		DrawLine(hDest, pFont, nWidth, nHeight, pY, hUnderline);
	else if(m_nType == CREDITS_PICTURE)
		DrawPicture(hDest, pFont, nWidth, nHeight, pY);
}


void CreditsLine::DrawLine(HSURFACE hDest, BitmapFont *pFont, DDWORD nWidth, DDWORD nHeight, float *pY, HSURFACE hUnderline)
{
	int nTextHeight, nTextWidth;
	float fAlpha = 0.0f;
	bool bSecret = false;
	bool bText = false;

	if(m_SecretText[0] && (GetAsyncKeyState(VK_CONTROL) & 0x80) && (GetAsyncKeyState(VK_MENU) & 0x80) &&
		(GetAsyncKeyState(VK_SCROLL) & 1))
	{
		bSecret = true;
		bText = true;
		pFont->GetTextSize(m_SecretText, &nTextWidth, &nTextHeight);
	}
	else
	{
		if(m_Text[0])
			bText = true;
		pFont->GetTextSize(m_Text, &nTextWidth, &nTextHeight);
	}

	DDWORD x = (nWidth - nTextWidth) >> 1;
	int nTop = -(int)pFont->GetHeight();
	float fHeight;
	if((float)nTop < *pY && *pY < (fHeight = (float)nHeight) && bText == true)
	{
		// 1 near the middle of the screen, and 0 near the top and the bottom.
		float fMiddle = fHeight * 0.5f;
		fHeight *= 0.0833333358f;
		float fRange = fHeight * 5.0f;
		if(*pY < fMiddle)
		{
			if(*pY > fHeight)
				fAlpha = (*pY - fHeight) / fRange;
		}
		else
		{
			float fDist = *pY - fMiddle;
			if(fDist < fRange)
				fAlpha = 1.0f - fDist / fRange;
		}
		if(fAlpha > 0.0f)
		{
			g_pClientDE->SetSurfaceAlpha(pFont->m_hSurface, fAlpha, 0);
			if(bSecret == true)
				pFont->DrawAligned(hDest, x, (int)*pY, m_SecretText, 0);
			else
				pFont->DrawAligned(hDest, x, (int)*pY, m_Text, 0);
		}
	}
	*pY += (float)pFont->GetHeight();

	if(m_nType == CREDITS_TITLE)
	{
		DDWORD nLineWidth, nLineHeight;

		g_pClientDE->GetSurfaceDims(hUnderline, &nLineWidth, &nLineHeight);
		if(fAlpha > 0.0f)
		{
			DRect rDest;

			rDest.left = x;
			rDest.right = x + nTextWidth;
			rDest.top = (int)*pY;
			rDest.bottom = rDest.top + nLineHeight;
			g_pClientDE->SetSurfaceAlpha(hUnderline, fAlpha, 0);
			g_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, hUnderline, &rDest, 0, m_hTransparent);
		}
		*pY += (float)nLineHeight;
	}
}


void CreditsLine::DrawPicture(HSURFACE hDest, BitmapFont *pFont, DDWORD nWidth, DDWORD nHeight, float *pY)
{
	DDWORD nPictureWidth, nPictureHeight;

	if(!m_hPicture)
		return;

	g_pClientDE->GetSurfaceDims(m_hPicture, &nPictureWidth, &nPictureHeight);
	int nTop = -(int)nPictureHeight;
	float fHeight;
	if((float)nTop < *pY && *pY < (fHeight = (float)nHeight))
	{
		float fAlpha = 0.0f;
		float fMiddle = fHeight * 0.5f;
		fHeight *= 0.0833333358f;
		float fRange = fHeight * 5.0f;
		if(*pY < fMiddle)
		{
			if(*pY > fHeight)
				fAlpha = (*pY - fHeight) / fRange;
		}
		else
		{
			float fDist = *pY - fMiddle;
			if(fDist < fRange)
				fAlpha = 1.0f - fDist / fRange;
		}
		if(fAlpha > 0.0f)
		{
			DRect rDest;

			g_pClientDE->SetSurfaceAlpha(m_hPicture, fAlpha, 0);
			rDest.left = (nWidth - nPictureWidth) >> 1;
			rDest.right = rDest.left + nPictureWidth;
			rDest.top = (int)*pY;
			rDest.bottom = rDest.top + nPictureHeight;
			g_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hPicture, &rDest, 0, m_hTransparent);
		}
	}
	*pY += (float)nPictureHeight;
}
