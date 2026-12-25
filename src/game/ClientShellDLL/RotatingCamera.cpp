// RotatingCamera.cpp -- a camera that turns around an object, in a part of the screen.
//
// cshell.dll 0x2002c160 to 0x2002c810. CRotatingCamera is in a string of the
// retail binary. The other names are ours.

#include <math.h>
#include "RotatingCamera.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "DisplayMgr.h"
#include "MenuCursor.h"
#include "ObjectCreate.h"


CRotatingCamera::CRotatingCamera()
{
	m_hCamera = 0;
	m_hTarget = 0;
	VEC_INIT(m_vTarget);
	VEC_INIT(m_vOffset);
	m_fYaw = 0;
	m_fPitch = 0;
	m_nX = 0;
	m_nY = 0;
	m_nWidth = 0;
	m_nHeight = 0;
}


CRotatingCamera::~CRotatingCamera()
{
	if(m_hCamera)
		g_pClientDE->DeleteObject(m_hCamera);
}


bool CRotatingCamera::Init(HLOCALOBJ hObject, DVector *pPos, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	if(m_hCamera)
		g_pClientDE->DeleteObject(m_hCamera);

	ObjectCreate ocs(OT_CAMERA);
	m_hCamera = CreateObject(&ocs);
	if(!m_hCamera)
		return false;

	DVector vPos;
	VEC_SET(vPos, 0.0f, 0.0f, 200.0f);
	if(hObject)
	{
		DVector vObject;
		g_pClientDE->GetObjectPos(hObject, &vObject);
		VEC_ADD(vPos, vPos, vObject);
	}
	else
	{
		vPos.x = pPos->x;
		vPos.y = pPos->y;
		vPos.z = pPos->z + 200.0f;
	}
	g_pClientDE->SetObjectPos(m_hCamera, &vPos);

	DRotation rRot;
	g_pCommonLT->SetupEuler(rRot, 0.0f, 0.0f, 0.0f);
	g_pClientDE->SetObjectRotation(m_hCamera, &rRot);

	DisplayMgr *pDisplay = g_pClientShell->m_pDisplay;
	int nRealWidth, nRealHeight, nRealX, nRealY;
	pDisplay->ScalePos(nWidth, nHeight, &nRealWidth, &nRealHeight);
	pDisplay->ScalePos(x, y, &nRealX, &nRealY);
	g_pClientDE->SetCameraRect(m_hCamera, DFALSE, nRealX, nRealY, nRealX + nRealWidth, nRealY + nRealHeight);

	float fFovX = MATH_HALFPI / (pDisplay->m_nWidth * (1.0f/640.0f) * 640.0f / (DDWORD)nRealWidth);
	g_pClientDE->SetCameraFOV(m_hCamera, fFovX, (DDWORD)nRealHeight * fFovX / (DDWORD)nRealWidth);

	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_nX = x;
	m_nY = y;
	return true;
}


bool CRotatingCamera::InitObject(HLOCALOBJ hObject, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	return Init(hObject, 0, x, y, nWidth, nHeight);
}


bool CRotatingCamera::InitPos(DVector *pPos, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	return Init(0, pPos, x, y, nWidth, nHeight);
}


DRESULT CRotatingCamera::Render(HLOCALOBJ *pObjects, int nObjects)
{
	DRESULT nResult = g_pClientDE->RenderObjects(m_hCamera, pObjects, nObjects);
	if(nResult == LT_NOTIN3D)
		ConsolePrintf("CRotatingCamera::Render: Not in 3D");
	else if(nResult == LT_NOTINITIALIZED)
		ConsolePrintf("CRotatingCamera::Render: Not in initialized");
	return nResult;
}


bool CRotatingCamera::IsMouseOver(MenuCursor *pCursor)
{
	DisplayMgr *pDisplay = g_pClientShell->m_pDisplay;
	DDWORD x = (DDWORD)(int)pCursor->m_fX;
	DDWORD y = (DDWORD)(int)pCursor->m_fY;
	float fScale = pDisplay->m_nWidth * (1.0f/640.0f);
	DDWORD nLeft = (DDWORD)(int)(m_nX * fScale);
	DDWORD nTop = (DDWORD)(int)(m_nY * (pDisplay->m_nHeight * (1.0f/480.0f)));

	if(x >= nLeft && x <= nLeft + (int)(m_nWidth * fScale) && y >= nTop && y <= nTop + (int)(m_nHeight * fScale))
		return true;
	return false;
}


void CRotatingCamera::SetDistance(float fDist)
{
	DVector vPos, vDir;

	g_pClientDE->GetObjectPos(m_hCamera, &vPos);
	if(m_hTarget)
	{
		DVector vTarget;
		g_pClientDE->GetObjectPos(m_hTarget, &vTarget);
		VEC_SUB(vDir, vPos, vTarget);
	}
	else
		VEC_SUB(vDir, vPos, m_vTarget);

	VEC_SUB(vDir, vDir, m_vOffset);
	VEC_NORM(vDir);
	VEC_MULSCALAR(vDir, vDir, fDist);
	VEC_ADD(vDir, vDir, m_vTarget);
	g_pClientDE->SetObjectPos(m_hCamera, &vDir);
}


void CRotatingCamera::Rotate(float fPitch, float fYaw)
{
	DVector vTarget;

	if(m_hTarget)
		g_pClientDE->GetObjectPos(m_hTarget, &vTarget);
	else
		vTarget = m_vTarget;
	VEC_ADD(vTarget, vTarget, m_vOffset);
	OrbitObject(m_hCamera, vTarget, &m_fPitch, fPitch, &m_fYaw, fYaw, true);
}
