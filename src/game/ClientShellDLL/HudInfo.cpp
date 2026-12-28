// HudInfo.cpp -- the messages of the crystal ball: a text, a voice and a model of the ball.
//
// cshell.dll 0x200a49b0 to 0x200a7170. The names are ours.

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "HudInfo.h"
#include "ClientShell.h"
#include "PlayerDecls.h"
#include "Random.h"
#include "Settings.h"
#include "Sound.h"
#include "VectorNorm.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#endif

typedef char CheckHudInfo[sizeof(HudInfo) == 0x488 ? 1 : -1];

#define PLAYER_MESSAGE			"[player]"

#define INFO_SOUND_FLAGS		0x400
#define INFO_SOUND_PRIORITY		2
#define ARROW_TIME				0.1f
#define SHOW_SPEED				0.1f		// seconds for each character
#define MAX_LINE				0x80
#define USERFLAG_MASK			0x40000

enum
{
	SURFACE_BACKDROP	= 2,
	SURFACE_UP			= 4,
	SURFACE_UP_ON,
	SURFACE_DOWN,
	SURFACE_DOWN_ON
};

static HudSurface s_InfoSurfaces[] =		// 0x20113ed0
{
	{"hud/info/info_hotkey.pcx", 0},
	{"hud/info/info_titlebar.pcx", 0},
	{"hud/info/info_backdrop.pcx", 0},
	{"hud/info/info_detail.pcx", 0},
	{"hud/inventory/hud_invup_a.pcx", 0},
	{"hud/inventory/hud_invup_b.pcx", 0},
	{"hud/inventory/hud_invdown_a.pcx", 0},
	{"hud/inventory/hud_invdown_b.pcx", 0},
	{0, 0}
};


HudInfo::HudInfo(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_InfoSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(639, 352, HUDPOS_SCALEY);

	m_nMessage = -1;
	m_nMessages = 0;
	for(int i=0; i < MAX_INFO_MESSAGES; i++)
	{
		m_Messages[i].m_Name[0] = 0;
		m_Messages[i].m_bSound = true;
		m_Messages[i].m_bNew = true;
	}
	m_Text[0] = 0;
	m_nTextStart = 0;
	m_fNextTime = 0.0f;
	m_fPrevTime = 0.0f;
	m_bOn = false;
	m_bEnd = true;
	m_nLine = 0;
	m_bPlayer = false;
	m_pPlayer = 0;
	m_hSound = 0;
	m_fCameraAngle = 0.0f;
}


HudInfo::~HudInfo()
{
	DeleteObjects();
}


void HudInfo::Command(char *pCommand, void *pData)
{
	if(stricmp(pCommand, "info_msg") == 0)
	{
		int nMessage = AddMessage((char*)pData);
		if(nMessage != -1)
			OpenMessage(nMessage);
	}
	else if(stricmp(pCommand, "next_msg") == 0)
	{
		if(!m_bEnd)
		{
			m_nLine++;
			m_fNextTime = ARROW_TIME;
		}
	}
	else if(stricmp(pCommand, "prev_msg") == 0)
	{
		if(m_nLine)
		{
			m_nLine--;
			m_fPrevTime = ARROW_TIME;
		}
	}
	else if(stricmp(pCommand, "slide_done") == 0)
	{
		if(!IsVisible())
			DeleteObjects();
	}
	else if(stricmp(pCommand, "toggle") == 0)
	{
		if(!m_ShowTimer.IsActive() || !m_bSpeaks)
		{
			m_ShowTimer.SetActive(false);
			HudItem::Command(pCommand, pData);
			if(m_hSound && (bool)g_pClientDE->IsDone(m_hSound))
				m_hSound = 0;
		}

		if(m_ShowTimer.IsActive())
		{
			m_fSlideStop = 0.0f;
			m_ShowTimer.SetActive(false);
			HudItem::Command(pCommand, pData);
			if(m_hSound)
			{
				g_pClientDE->KillSound(m_hSound);
				m_hSound = 0;
			}
		}
	}
	else if(stricmp(pCommand, "close") == 0)
	{
		if(IsVisible())
		{
			m_SlideTimer.Start(0.001f);
			UpdateSlide(0.01f);
			m_bOn = false;
		}
	}
	else
		HudItem::Command(pCommand, pData);
}


bool HudInfo::CreateObjects()
{
	if(m_hBall)
		return true;

	m_fLightAngles[0] = Random(0.0f, 360.0f);
	m_fLightAngles[1] = Random(0.0f, 360.0f);
	m_fLightAngles[2] = Random(0.0f, 360.0f);
	m_FlickerTimer.Start(Random(2.0f, 6.0f));

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_MODEL;
	create.m_Flags = FLAG_REALLYCLOSE | FLAG_MODELGOURAUDSHADE;
	strcpy(create.m_Filename, "models/player/raven/ravenball.abc");
	strcpy(create.m_SkinName, "skins/player/raven/raventable.dtx");
	m_Unknown480 = false;
	create.m_Flags |= FLAG_ENVIRONMENTMAP;
	strcpy(create.m_EnvMapName, "skins/player/raven/ravenball.dtx");
	m_hBall.m_hObject = MakeObject(&create);
	if(!m_hBall)
		return false;
	DDWORD dwFlags = g_pClientDE->GetObjectFlags2(m_hBall);
	g_pClientDE->SetObjectFlags2(m_hBall, dwFlags | 8);

	ObjectCreateStruct createBase;
	createBase.Clear();
	createBase.m_ObjectType = OT_MODEL;
	createBase.m_Flags = FLAG_REALLYCLOSE | FLAG_MODELGOURAUDSHADE;
	strcpy(createBase.m_Filename, "models/player/raven/ballbase.abc");
	strcpy(createBase.m_SkinName, "skins/player/raven/raventable.dtx");
	m_hBase.m_hObject = MakeObject(&createBase);
	if(!m_hBase.m_hObject)
		return false;
	dwFlags = g_pClientDE->GetObjectFlags2(m_hBase.m_hObject);
	g_pClientDE->SetObjectFlags2(m_hBase.m_hObject, dwFlags | 8);

	ObjectCreateStruct createContainer;
	createContainer.Clear();
	createContainer.m_ObjectType = OT_LINESYSTEM;
	createContainer.m_Flags = FLAG_REALLYCLOSE;
	m_hContainer.m_hObject = MakeObject(&createContainer);
	if(!m_hContainer.m_hObject)
	{
		DeleteObjects();
		return false;
	}
	dwFlags = g_pClientDE->GetObjectFlags2(m_hContainer.m_hObject);
	g_pClientDE->SetObjectFlags2(m_hContainer.m_hObject, dwFlags | 8);

	m_Background.m_Corners[0].SetColor(0.0f, 0.0f, 0.0f, 1.0f);
	m_Background.m_Corners[1].SetColor(0.0f, 0.0f, 0.0f, 1.0f);
	m_Background.m_Corners[2].SetColor(0.0f, 0.0f, 0.0f, 1.0f);
	m_Background.m_Corners[3].SetColor(StripColor(0.0f, 0.0f, 0.0f, 1.0f));
	if(!m_Background.Create(m_hContainer.m_hObject))
	{
		DeleteObjects();
		return false;
	}
	CreatePlayer();
	return true;
}


void HudInfo::DeleteObjects()
{
	DELETE_OBJECT(m_hBall);
	DELETE_OBJECT(m_hBase);
	if(m_hContainer.m_hObject)
	{
		m_Background.Remove();
		DeleteHooked(m_hContainer.m_hObject);
	}
	DeletePlayer();
}


bool HudInfo::CreatePlayer()
{
	return false;
}


void HudInfo::DeletePlayer()
{
	if(m_pPlayer)
	{
		if(m_pPlayer->m_hObject)
		{
			g_pClientDE->DeleteObject(m_pPlayer->m_hObject);
			m_pPlayer->m_hObject = 0;
		}
		m_pPlayer->Term();
		if(m_pPlayer)
		{
			delete m_pPlayer;
			m_pPlayer = 0;
		}
	}
}


// There is only one message: a new message takes the place of the old one.
// The window does not open for a message that has "intro" in its name.
int HudInfo::AddMessage(char *pName)
{
	m_Messages[0].m_bSound = true;
	if(strstr(pName, "intro"))
		m_Messages[0].m_bNew = false;
	else
		m_Messages[0].m_bNew = true;
	strcpy(m_Messages[0].m_Name, pName);
	m_nMessages = 1;
	m_bEnd = true;
	m_nLine = 0;
	return 0;
}


void HudInfo::OpenMessage(int nMessage)
{
	char name[0x80];
	sprintf(name, "mapdata/%s.txt", m_Messages[nMessage].m_Name);

	int nSize = 0;
	DStream *pStream;
	if(g_pClientDE->OpenFile(name, &pStream) == LT_OK)
	{
		DDWORD nLength;
		pStream->GetLen(&nLength);
		nSize = nLength;
		if(nSize >= MAX_INFO_TEXT)
			nSize = MAX_INFO_TEXT-1;
		if(pStream->Read(m_Text, nSize) != LT_OK)
			nSize = 0;
		pStream->Release();
	}

	if(strstr(m_Text, PLAYER_MESSAGE))
	{
		// This goes to the end of the text, because one of the two tests is
		// always true. Then no text is on the screen.
		char *pText = m_Text + strlen(PLAYER_MESSAGE);
		while(*pText && (*pText != 'n' || *pText != 'r'))
			pText++;
		while(*pText && (*pText == 'n' || *pText == 'r'))
			pText++;
		m_bPlayer = true;
		m_nTextStart = pText - m_Text;
	}
	else
		m_bPlayer = false;

	m_Text[nSize] = 0;
	m_nMessage = nMessage;
	if(!m_Messages[nMessage].m_bNew)
		return;

	bool bSpeech = (char)g_pSettings->m_Group0444[4].m_fValue && !g_pSettings->IsOn(&g_pSettings->m_Group0d74[0]);
	if(!IsVisible())
	{
		Command("toggle", 0);
		if(bSpeech)
		{
			// The window opens a part, until the voice starts.
			m_fSlideStop = 0.29f;
			m_ShowTimer.Start(0.25f);
		}
		else
			m_ShowTimer.Start(nSize * SHOW_SPEED);
	}
	if(!bSpeech)
	{
		m_hSound = 0;
		m_Messages[m_nMessage].m_bSound = false;
	}
	m_Messages[nMessage].m_bNew = false;
	m_bSpeaks = false;

	if(m_Messages[m_nMessage].m_bSound)
	{
		char file[0x40];
		sprintf(file, "mapdata/%s.wav", m_Messages[m_nMessage].m_Name);
		SoundInfo sound;
		if(!m_hSound)
			m_hSound = sound.PlayLocal(file, INFO_SOUND_PRIORITY, INFO_SOUND_FLAGS);
		m_bSpeaks = m_hSound != 0;
		m_Messages[m_nMessage].m_bSound = false;
	}
}


void HudInfo::GetSize(int *pWidth, int *pHeight)
{
	*pHeight = m_pSurfaces[1].m_nHeight;
	*pWidth = m_pSurfaces[2].m_nWidth + m_pSurfaces[1].m_nWidth + m_pSurfaces[0].m_nWidth;
}


void HudInfo::Update(float fTime)
{
	if(!IsVisible())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	DrawSurface(m_pSurfaces[0].m_nWidth - m_nWidth + m_pSurfaces[1].m_nWidth + x, y, HUDDRAW_MIDDLE, SURFACE_BACKDROP);

	int nPicture;
	if(m_fPrevTime >= 0.0f)
	{
		m_fPrevTime -= fTime;
		nPicture = SURFACE_UP_ON;
	}
	else
		nPicture = SURFACE_UP;
	DrawSurface(x - 188, y + 35, 0, nPicture);

	if(m_fNextTime >= 0.0f)
	{
		m_fNextTime -= fTime;
		nPicture = SURFACE_DOWN_ON;
	}
	else
		nPicture = SURFACE_DOWN;
	DrawSurface(x - 22, y + 35, 0, nPicture);

	if(!m_Text[0] && !m_Messages[m_nMessage].m_bSound && !m_ShowTimer.IsActive())
		return;

	DrawLines(m_Text + m_nTextStart);
	if(m_bSpeaks)
	{
		if(!(bool)g_pClientDE->IsDone(m_hSound))
			return;
		m_hSound = 0;
	}
	if(m_ShowTimer.IsDone(fTime))
	{
		m_fSlideStop = 0.0f;
		Command("toggle", 0);
	}
}


void HudInfo::Draw(float fTime)
{
	if(!CreateObjects())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	float fLightX = (float)sin(DEG_TO_RAD(m_fLightAngles[0]));
	float fLightY = (float)sin(DEG_TO_RAD(m_fLightAngles[1]));
	float fLightZ = (float)sin(DEG_TO_RAD(m_fLightAngles[2]));
	int nWidth, nHeight;
	GetSize(&nWidth, &nHeight);

	DRect rect;
	rect.left = (int)m_fSlideX + x - 255;
	rect.top = y - nHeight / 2;
	rect.right = rect.left + 62;
	rect.bottom = rect.top + 126;
	ClipRect(&rect);
	float fHalfWidth = (float)(rect.right - rect.left);
	float fHalfHeight = (float)(rect.bottom - rect.top);

	HudView *pView = &m_pMgr->m_View;
	pView->Start(rect, DEG_TO_RAD(10.0f), true);

	Rotation rView;
	DVector vCamera;
	DVector vForward, vUp, vRight;
	if(m_Unknown480)
	{
		vCamera = DVector(0.0f, 0.0f, 0.0f);
		g_pClientDE->SetObjectPos(pView->m_hCamera.m_hObject, &vCamera);
		Rotation rCamera;
		g_pCommonLT->SetupEuler(rCamera, 0.0f, MATH_PI, 0.0f);
		g_pClientDE->SetObjectRotation(pView->m_hCamera.m_hObject, &rCamera);
		g_pClientDE->GetObjectPos(pView->m_hCamera.m_hObject, &vCamera);
		g_pClientDE->GetObjectRotation(pView->m_hCamera.m_hObject, &rView);
		rView.GetVectors(&vForward, &vUp, &vRight);
	}
	else
	{
		vCamera = DVector(-250.0f, 0.0f, -250.0f);
		vCamera.x = fLightX * 500.0f - 250.0f;
		vCamera.z += (float)cos(DEG_TO_RAD(m_fLightAngles[2])) * 500.0f;
		g_pClientDE->SetObjectPos(pView->m_hCamera.m_hObject, &vCamera);
		m_fCameraAngle += fTime * 128.0f;
		if(m_fCameraAngle >= 360.0f)
			m_fCameraAngle -= 360.0f;

		Rotation rCamera;
		DVector vDir = vCamera;
		Normalize(&vDir);
		rCamera.Align(&vDir, &g_vUp);
		g_pClientDE->SetObjectRotation(pView->m_hCamera.m_hObject, &rCamera);
		rCamera.GetVectors(&vForward, &vUp, &vRight);
	}

	// A black polygon that fills the view.
	StripQuad *pLine = m_Background.m_pLine;
	if(pLine)
	{
		float fPointX, fPointY;
		pView->GetPointSize(150.0f, &fPointX, &fPointY);
		fHalfWidth = fPointX * fHalfWidth * 0.5f;
		fHalfHeight = fPointY * fHalfHeight * 0.5f;
		pLine->m_Corners[0].m_vPos = vCamera + vForward * 150.0f - vUp * fHalfHeight - vRight * fHalfWidth;
		pLine->m_Corners[1].m_vPos = vCamera + vForward * 150.0f - vUp * fHalfHeight + vRight * fHalfWidth;
		pLine->m_Corners[2].m_vPos = vCamera + vForward * 150.0f + vUp * fHalfHeight - vRight * fHalfWidth;
		pLine->m_Corners[3].m_vPos = vCamera + vForward * 150.0f + vUp * fHalfHeight + vRight * fHalfWidth;
	}
	pView->AddObject(m_Background.m_Container, true);

	DVector vPos = vCamera;
	if(!m_bPlayer)
	{
		vPos = vCamera + vForward * 110.0f;
		DVector vOffset(0.0f, 0.0f, 0.0f);
		vPos = vCamera + vForward * 114.0f + vUp * -10.0f + vOffset;
		if(!m_Unknown480)
			vPos.y += 15.0f;
		g_pClientDE->SetObjectPos(m_hBall.m_hObject, &vPos);
		DVector vScale;
		vScale.Init(1.0f, 1.0f, 1.0f);
		g_pClientDE->SetObjectScale(m_hBall.m_hObject, &vScale);
		pView->AddObject(m_hBall, true);

		DVector vBase = vPos;
		g_pClientDE->SetObjectPos(m_hBase.m_hObject, &vBase);
		vScale.Init(2.0f, 2.0f, 2.0f);
		g_pClientDE->SetObjectScale(m_hBase.m_hObject, &vScale);
		pView->AddObject(m_hBase, true);
	}
	else if(m_pPlayer)
	{
		vPos = vCamera + vForward * 110.0f;
		DVector vOffset(0.0f, 0.0f, 0.0f);
		vPos = vCamera + vForward * 110.0f + vUp * -24.0f + vOffset;
		g_pClientDE->SetObjectPos(m_pPlayer->m_hObject, &vPos);
		pView->AddObject(ObjectRef(m_pPlayer->m_hObject), true);
		pView->AddObject(ObjectRef(m_pPlayer->m_hTorso), true);
		HLOCALOBJ hTorso = m_pPlayer->m_hTorso;
		DDWORD dwFlags = g_pClientDE->GetObjectFlags(hTorso);
		g_pClientDE->SetObjectFlags(hTorso, dwFlags | FLAG_REALLYCLOSE);

		DDWORD dwNew = g_NetClient.m_Views.Find(g_NetClient.m_nID)->m_dwFlags;
		DDWORD dwOld = g_pClientDE->GetObjectUserFlags(m_pPlayer->m_hObject);
		dwNew |= USERFLAG_MASK;
		g_pClientDE->SetObjectUserFlags(m_pPlayer->m_hObject, dwNew);
		m_pPlayer->UpdateArmor(dwNew, dwOld);
		m_pPlayer->Update();

		for(int i=0; i < NUM_VIEW_PARTS; i++)
		{
			ObjectRef object = m_pPlayer->m_hParts[i];
			if(object.m_hObject)
			{
				pView->AddObject(object, true);
				DDWORD dwFlags = g_pClientDE->GetObjectFlags(object.m_hObject);
				g_pClientDE->SetObjectFlags(object.m_hObject, dwFlags | FLAG_REALLYCLOSE);
			}
		}
		for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
		{
			ObjectRef object = m_pPlayer->m_Attachments[i].m_hObject;
			if(object.m_hObject)
			{
				pView->AddObject(object, true);
				DDWORD dwFlags = g_pClientDE->GetObjectFlags(object.m_hObject);
				g_pClientDE->SetObjectFlags(object.m_hObject, dwFlags | FLAG_REALLYCLOSE);
			}
		}
	}

	// The light goes around the ball, and is dark at random times.
	pView->m_pLight->SetMove(0, 0);
	m_FlickerTimer.Update(fTime);
#ifdef KISSSRC_MODERN
	if(!m_FlickerTimer.IsActive())
	{
		// The brightness changes 30 times in a second.
		static float s_fBright = 1.0f;
		bool bFlicker = Random(0.0f, 1.0f) < ModernFrames(fTime);
		if(bFlicker)
			s_fBright = Random(0.0f, 0.25f) + 0.75f;
		float fBright = s_fBright;
#else
	if(!m_FlickerTimer.IsActive())
	{
		float fBright = Random(0.0f, 0.25f) + 0.75f;
#endif
		pView->m_pLight->SetColor(fBright, fBright, fBright);
#ifdef KISSSRC_MODERN
		if(bFlicker && Random(0.0f, 1.0f) >= 0.9f)
#else
		if(Random(0.0f, 1.0f) >= 0.9f)
#endif
			m_FlickerTimer.Start(Random(2.0f, 6.0f));
	}
	else
		pView->m_pLight->SetColor(1.0f, 1.0f, 1.0f);
	pView->m_pLight->SetRadius(512.0f);

	DVector vLight = vPos + vForward * -100.0f + vUp * 50.0f;
	vLight += vForward * fLightZ * 50.0f + vUp * fLightY + vRight * fLightX * 50.0f;
	pView->m_pLight->SetPos(&vLight);

	m_fLightAngles[0] += fTime * 80.0f;
	if(m_fLightAngles[0] >= 360.0f)
		m_fLightAngles[0] -= 360.0f;
	m_fLightAngles[1] += fTime * 45.0f;
	if(m_fLightAngles[1] >= 360.0f)
		m_fLightAngles[1] -= 360.0f;
	m_fLightAngles[2] += fTime * 100.0f;
	if(m_fLightAngles[2] >= 360.0f)
		m_fLightAngles[2] -= 360.0f;

	pView->UpdateLight(fTime);
	pView->Draw();
	pView->HideObjects();
}


// Draws the lines from m_nLine to the end of the window.
void HudInfo::DrawLines(char *pText)
{
	int x = 0, y = 0;
	GetPos(&x, &y);
	int nLine = 0;
	int nTop = 2 - m_nHeight / 2;
	int nWidth = m_pSurfaces[SURFACE_BACKDROP].m_nWidth - 68;
	int nHeight = m_pSurfaces[SURFACE_BACKDROP].m_nHeight - m_pSurfaces[SURFACE_UP].m_nHeight - g_HudFonts.m_Fonts[1].GetHeight() - 4;

	char *pEnd = pText;
	while(*pText)
	{
		if(nHeight <= 0)
			break;

		int nLineWidth = 0;
		while(nLineWidth < nWidth - 4)
		{
			if(!*pEnd || *pEnd == '\n')
				break;
			nLineWidth += g_HudFonts.m_Fonts[1].GetWidth(*pEnd++) + 1;
		}

		// Go back to the end of a word.
		char *pLast = pEnd;
		while(*pEnd && pEnd > pText && *pEnd != '\n' && *pEnd != ' ')
			pEnd--;
		if(pEnd == pText)
			pEnd = pLast - 1;

		char line[MAX_LINE];
		int nLength = pEnd - pText;
		memcpy(line, pText, nLength);
		line[nLength] = 0;
		if(nLine >= m_nLine)
		{
			DrawText(1, x - nWidth, y + nTop, line, 0);
			nTop += g_HudFonts.m_Fonts[1].GetHeight() + 1;
			nHeight -= g_HudFonts.m_Fonts[1].GetHeight() + 1;
		}

		if(*pEnd == '\n' || *pEnd == ' ')
			pEnd++;
		nLine++;
		pText = pEnd;
	}

	if(*pEnd)
		m_bEnd = false;
	else
		m_bEnd = true;
}


void HudInfo::Save(HMESSAGEWRITE hWrite)
{
	HudItem::Save(hWrite);
	g_pClientDE->WriteToMessageDWord(hWrite, m_nMessage);
	g_pClientDE->WriteToMessageDWord(hWrite, m_nMessages);
	g_pClientDE->WriteToMessageByte(hWrite, m_bPlayer);
	g_pClientDE->WriteToMessageDWord(hWrite, m_nTextStart);
	for(int i=0; i < MAX_INFO_MESSAGES; i++)
	{
		g_pClientDE->WriteToMessageString(hWrite, m_Messages[i].m_Name);
		g_pClientDE->WriteToMessageByte(hWrite, m_Messages[i].m_bNew);
		g_pClientDE->WriteToMessageByte(hWrite, m_Messages[i].m_bSound);
	}
	g_pClientDE->WriteToMessageByte(hWrite, m_bEnd);
	g_pClientDE->WriteToMessageDWord(hWrite, m_nLine);
	m_ShowTimer.Save(hWrite);
	g_pClientDE->WriteToLoadSaveMessageObject(hWrite, m_hBall.m_hObject);
	g_pClientDE->WriteToLoadSaveMessageObject(hWrite, m_hContainer.m_hObject);
}


void HudInfo::Load(HMESSAGEREAD hRead)
{
	HudItem::Load(hRead);
	m_nMessage = g_pClientDE->ReadFromMessageDWord(hRead);
	m_nMessages = g_pClientDE->ReadFromMessageDWord(hRead);
	m_bPlayer = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_nTextStart = g_pClientDE->ReadFromMessageDWord(hRead);
	for(int i=0; i < MAX_INFO_MESSAGES; i++)
	{
		strcpy(m_Messages[i].m_Name, g_pClientDE->ReadFromMessageString(hRead));
		m_Messages[i].m_bNew = g_pClientDE->ReadFromMessageByte(hRead) != 0;
		m_Messages[i].m_bSound = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	}
	m_bEnd = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_nLine = g_pClientDE->ReadFromMessageDWord(hRead);
	m_ShowTimer.Load(hRead);
	m_hBall.m_hObject = g_pClientDE->ReadFromMessageObject(hRead);
	m_hContainer.m_hObject = g_pClientDE->ReadFromMessageObject(hRead);
	m_hSound = 0;
	m_bSpeaks = false;
	OpenMessage(m_nMessage);
}
