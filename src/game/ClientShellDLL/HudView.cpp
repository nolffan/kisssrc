// HudView.cpp -- the fonts of the HUD, and a camera that shows models in a part of the screen.
//
// cshell.dll 0x200a7170 to 0x200a7a60. The names are ours.

#include <math.h>
#include <string.h>
#include "HudView.h"
#include "ClientShell.h"
#include "Print.h"
#include "ObjectCreate.h"

typedef char CheckHudFonts[sizeof(HudFonts) == 0x3460 ? 1 : -1];
typedef char CheckHudView[sizeof(HudView) == 0xd0 ? 1 : -1];

#define VIEW_LIGHT_RADIUS	512.0f
#define LIGHTMOVE_WITH		1			// the light moves with the camera

HudFonts	g_HudFonts;			// 0x201c1398


HudFonts::HudFonts()
{
}


void HudFonts::SetDisplay(DisplayMgr *pDisplay)
{
	m_pDisplay = pDisplay;
}


int HudFonts::Load(char *pName)
{
	if(m_nFonts >= MAX_HUDFONTS)
	{
		ConsolePrintf("MAX HUD FONTS EXCEEDED!!!");
		return -1;
	}

	char name[0x40];
	BitmapFont *pFont = m_Fonts;
	char *pFile = pName + strlen(pName);
	while(pFile > pName && *pFile != '/' && *pFile != '\\')
		pFile--;
	strcpy(name, pFile + 1);

	for(int i=0; i < m_nFonts; i++)
	{
		if(stricmp(name, pFont->m_Data.m_Picture) == 0)
			break;
		pFont++;
	}

	if(i == m_nFonts)
	{
		if(pFont->Init(g_pClientDE, m_pDisplay, pName, true))
			m_nFonts++;
	}
	return i;
}


void HudFonts::Remove(char *pName)
{
	BitmapFont *pFont = m_Fonts;
	for(int i=0; i < m_nFonts; i++)
	{
		if(stricmp(pName, pFont->m_Data.m_Picture) == 0)
		{
			pFont->Term();
			return;
		}
		pFont++;
	}
}


void HudFonts::RemoveAll()
{
	for(int i=0; i < m_nFonts; i++)
		m_Fonts[i].Term();
}


HudView::HudView()
{
	memset(m_hObjects, 0, sizeof(m_hObjects));
	m_pDisplay = g_pClientShell->m_pDisplay;
	m_hCamera.m_hObject = 0;
	m_pLight = 0;
}


HudView::~HudView()
{
	DeleteCamera();
	DeleteLight();
}


void HudView::Start(DRect rect, float fFovX, bool bLight)
{
	m_nObjects = 0;
	if(CreateCamera())
	{
		m_Rect = rect;
		m_nWidth = m_Rect.right - m_Rect.left;
		m_nHeight = m_Rect.bottom - m_Rect.top;
		SetFOV(fFovX, m_nWidth, m_nHeight);
		g_pClientDE->SetCameraRect(m_hCamera.m_hObject, DFALSE, rect.left, rect.top, rect.right, rect.bottom);
		AddObject(m_hCamera, true);
	}

	if(bLight)
	{
		if(CreateLight())
			AddObject(ObjectRef(m_pLight->m_hLight), true);
	}
}


void HudView::AddObject(ObjectRef object, bool bShow)
{
	if(m_nObjects < MAX_VIEW_OBJECTS && object.m_hObject)
	{
		int i = m_nObjects++;
		m_hObjects[i] = object.m_hObject;
		if(bShow)
		{
			DDWORD dwFlags = g_pClientDE->GetObjectFlags(object.m_hObject);
			g_pClientDE->SetObjectFlags(object.m_hObject, dwFlags | FLAG_VISIBLE);
		}
	}
}


void HudView::UpdateLight(float fTime)
{
	if(m_pLight)
		m_pLight->Update(fTime);
}


void HudView::Draw()
{
	DRESULT result = g_pClientDE->RenderObjects(m_hCamera, m_hObjects, m_nObjects);
	if(result == LT_NOTIN3D)
		ConsolePrintf("Not in 3D");
	else if(result == LT_NOTINITIALIZED)
		ConsolePrintf("Not in initialized");
}


void HudView::HideObjects()
{
	for(int i=0; i < m_nObjects; i++)
	{
		DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_hObjects[i]);
		g_pClientDE->SetObjectFlags(m_hObjects[i], dwFlags & ~FLAG_VISIBLE);
	}
}


void HudView::SetFOV(float fFovX, int nWidth, int nHeight)
{
	m_fFovX = fFovX;
	m_fFovY = nHeight * fFovX / nWidth;
	g_pClientDE->SetCameraFOV(m_hCamera.m_hObject, m_fFovX, m_fFovY);
}


void HudView::GetPointSize(float fDist, float *pX, float *pY)
{
	float fHalfX = m_fFovX * 0.5f;
	float fHalfY = m_fFovY * -0.5f;
	*pY = (float)tan(fHalfY) * fDist * 2.0f / m_nHeight;
	*pY = (*pY < 0.0f) ? -*pY : *pY;
	*pX = (float)tan(fHalfX) * fDist * 2.0f / m_nWidth;
	*pX = (*pX < 0.0f) ? -*pX : *pX;
}


bool HudView::CreateCamera()
{
	if(!m_hCamera)
	{
		ObjectCreate create(OT_CAMERA);
		m_hCamera = CreateObject(&create);
		if(!m_hCamera)
			return false;

		DVector vPos(0.0f, 0.0f, 0.0f);
		g_pClientDE->SetObjectPos(m_hCamera, &vPos);
		Rotation rRot;
		g_pCommonLT->SetupEuler(rRot, 0.0f, MATH_PI, 0.0f);
		g_pClientDE->SetObjectRotation(m_hCamera, &rRot);
	}
	return true;
}


bool HudView::CreateLight()
{
	if(!m_pLight)
	{
		m_pLight = new SceneLight;
		if(!m_pLight)
			return false;

		m_pLight->Create(0);
		m_pLight->SetMove(LIGHTMOVE_WITH, m_hCamera.m_hObject);
		m_pLight->SetColor(1.0f, 1.0f, 1.0f);
		m_pLight->SetRadius(VIEW_LIGHT_RADIUS);
		DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_pLight->m_hLight);
		g_pClientDE->SetObjectFlags(m_pLight->m_hLight, dwFlags & ~FLAG_VISIBLE);
	}
	return true;
}


void HudView::DeleteCamera()
{
	DELETE_OBJECT(m_hCamera);
}


void HudView::DeleteLight()
{
	if(m_pLight)
	{
		m_pLight->Term();
		delete m_pLight;
		m_pLight = 0;
	}
}


void HudView::UpdateScale()
{
	float fWidth = (float)m_nWidth;
	m_fScaleX = fWidth / ((float)tan(m_fFovX * 0.5f) * 2.0f);
	float fHeight = (float)m_nHeight;
	m_fScaleY = fHeight / ((float)tan(m_fFovY * 0.5f) * 2.0f);
	m_fCenterX = m_Rect.left + fWidth * 0.5f;
	m_fCenterY = m_Rect.top + fHeight * 0.5f;
}


void HudView::UpdateMatrix()
{
	Rotation rRot;
	DVector vPos;
	g_pClientDE->GetObjectRotation(m_hCamera.m_hObject, &rRot);
	g_pClientDE->GetObjectPos(m_hCamera.m_hObject, &vPos);

	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	m_Matrix.SetView(&vForward, &vRight, &vUp, &vPos);
}


bool HudView::Project(DVector vPos, float *pX, float *pY, DVector *pView)
{
	((MatrixPoint*)pView)->Transform(&m_Matrix, &vPos);
	if(pView->z < 0.001f)
		return false;

	float fScale = 1.0f / pView->z;
	float y = fScale * pView->y;
	float x = fScale * pView->x;
	*pX = x * m_fScaleX + m_fCenterX;
	*pY = y * m_fScaleY + m_fCenterY;
	return true;
}
