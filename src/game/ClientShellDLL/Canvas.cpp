// Canvas.cpp -- see Canvas.h
//
// cshell.dll 0x2006d680 to 0x2006fbe0.

#include "Canvas.h"
#include "ClientUtil.h"
#include "Matrix.h"
#include "ObjectCreate.h"
#include "StrCopy.h"


int		g_nMaxCanvasSprites;
bool	g_bDrawBiased = true;

// The order of the corners of a sprite with a rotation.
static int s_nTopLeft = 0;			// 0x2010e748
static int s_nTopRight = 1;			// 0x2010e74c
static int s_nBottomRight = 2;		// 0x2010e750
static int s_nBottomLeft = 3;		// 0x2010e754

static DVector s_vBack(0.0f, 0.0f, -1.0f);	// 0x201bf298


void CanvasParticle::Update(float fTime)
{
	if(!m_pMotion || !m_pVisual)
		return;

	m_pMotion->Update(fTime);
	if(m_pMotion->IsDone() == true)
		return;

	DVector vPos;
	Rotation rot;
	m_pMotion->GetPos(&vPos, &rot);
	m_pVisual->UpdateSprite((CanvasSprite*)this, fTime, &vPos, &rot);
	if(m_pVisual->IsDone() == true)
		return;
	if(m_pTrail)
		m_pTrail->Update(fTime, &vPos, &rot);
}


void CanvasParticle::Reset()
{
	VEC_INIT(m_vPos);
	ROT_INIT(m_Rot);
	m_fAngle = 0.0f;
	VEC_SET(m_vScale, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vColor, 1.0f, 1.0f, 1.0f);
	m_fAlpha = 1.0f;
	m_dwFlags = FLAG_VISIBLE;
	m_hSprite = CANVASSPRITE_NONE;
	m_pCanvas = 0;
	m_pMotion = 0;
	m_pVisual = 0;
	m_pTrail = 0;
}


void CanvasParticle::Release()
{
	if(m_pCanvas)
	{
		if(m_hSprite && m_hSprite != CANVASSPRITE_NONE)
			g_pClientDE->RemoveCanvasSprite(m_pCanvas->m_Object.m_hObject, m_hSprite);
		m_hSprite = CANVASSPRITE_NONE;
		m_pCanvas = 0;
	}

	if(m_pMotion)
	{
		if(m_pMotion->CanDelete() == true)
		{
			SAFE_DELETE(m_pMotion);
		}
		else
		{
			m_pMotion->Release();
			m_pMotion = 0;
		}
	}
	if(m_pVisual)
	{
		if(m_pVisual->CanDelete() == true)
		{
			SAFE_DELETE(m_pVisual);
		}
		else
		{
			m_pVisual->Release();
			m_pVisual = 0;
		}
	}
	if(m_pTrail)
	{
		if(m_pTrail->CanDelete() == true)
		{
			SAFE_DELETE(m_pTrail);
		}
		else
		{
			m_pTrail->Release();
			m_pTrail = 0;
		}
	}
}


Canvas::Canvas(int nMax)
{
	m_pSprites = new LinkedPool<CanvasSprite>(nMax);
}


int Canvas::GetCount()
{
	if(!m_pSprites)
		return 0;
	return m_pSprites->m_nItems;
}


CanvasSprite* Canvas::GetFirst()
{
	if(!m_pSprites)
		return 0;
	return m_pSprites->m_pHead;
}


void Canvas::Clear()
{
	if(m_pSprites)
		m_pSprites->FreeAll();
}


Canvas::~Canvas()
{
	DeleteObjectRef(m_Object);
	if(m_pSprites)
	{
		delete m_pSprites;
		m_pSprites = 0;
	}
}


Canvas* CreateCanvas(DVector *pPos, DRotation *pRot, char *pSprite, DDWORD dwFlags, CanvasDrawFn pfnDraw, int nMax)
{
	Canvas *pCanvas = new Canvas(nMax);
	if(!pCanvas)
		return 0;

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_CANVAS;
	*create.m_pFlags = dwFlags;
	create.SetPos(*pPos);
	ROT_COPY(*create.m_pRotation, *pRot);
	if(pSprite)
		create.SetFilename(pSprite);
	else
		create.SetFilename("sprites/beams/test.spr");

	pCanvas->m_Object.m_hObject = CreateObject(&create);
	if(!pCanvas->m_Object.m_hObject)
	{
		delete pCanvas;
		return 0;
	}

	g_pClientDE->SetCanvasFn(pCanvas->m_Object.m_hObject, pfnDraw, pCanvas);
	return pCanvas;
}


CanvasSprite* Canvas::Alloc()
{
	CanvasSprite *pSprite = m_pSprites->Alloc();
	if(!pSprite)
		return 0;
	pSprite->m_pCanvas = this;
	return pSprite;
}


bool Canvas::Remove(CanvasSprite *pSprite)
{
	return m_pSprites->Remove(pSprite);
}


bool Canvas::Add(CanvasSprite *pSprite)
{
	int nSprites = m_pSprites->m_nItems + 1;
	if(nSprites > g_nMaxCanvasSprites)
		g_nMaxCanvasSprites = nSprites;
	return m_pSprites->Add(pSprite);
}


void Canvas::Move(DVector *pPos, DRotation *pRot, float fTime)
{
	g_pClientDE->SetObjectPos(m_Object.m_hObject, pPos);
	g_pClientDE->SetObjectRotation(m_Object.m_hObject, pRot);

	CanvasSprite *pSprite = m_pSprites->m_pHead;
	while(pSprite)
	{
		CanvasSprite *pNext = (CanvasSprite*)pSprite->m_pNext;
		if(pSprite->IsDone() == true)
			m_pSprites->Remove(pSprite);
		else
			pSprite->Update(fTime);
		pSprite = pNext;
	}
}


void Canvas::Update(float fTime)
{
	CanvasSprite *pSprite = m_pSprites->m_pHead;
	while(pSprite)
	{
		CanvasSprite *pNext = (CanvasSprite*)pSprite->m_pNext;
		if(pSprite->IsDone() == true)
			m_pSprites->Remove(pSprite);
		else
			pSprite->Update(fTime);
		pSprite = pNext;
	}
}


void Canvas::DrawAll(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser)
{
	Draw(pDraw, hObject, pUser);
}


void Canvas::Draw(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser)
{
	CanvasView *pView = 0;
	pDraw->GetView(&pView);
	if(!pView)
		return;

	CanvasSprite *pSprite = m_pSprites->m_pHead;
	while(pSprite)
	{
		if(g_bDrawBiased || !(pSprite->m_dwFlags & FLAG_SPRITEBIAS))
		{
			if(pSprite->m_dwFlags & FLAG_ROTATEABLESPRITE)
				DrawWorldSprite(pDraw, pView, &pSprite->m_vPos, &pSprite->m_Rot, &pSprite->m_vScale,
					&pSprite->m_vColor, pSprite->m_dwFlags, pSprite->m_hSprite, pSprite->m_fAlpha, pSprite->m_fAngle);
			else
				DrawCameraSprite(pDraw, pView, &pSprite->m_vPos, &pSprite->m_vScale,
					&pSprite->m_vColor, pSprite->m_dwFlags, pSprite->m_hSprite, pSprite->m_fAlpha, pSprite->m_fAngle);
		}
		pSprite = (CanvasSprite*)pSprite->m_pNext;
	}
}


void Canvas::DrawSame(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser)
{
	CanvasView *pView = 0;
	pDraw->GetView(&pView);
	if(!pView)
		return;

	CanvasSprite *pSprite = m_pSprites->m_pHead;
	if(!pSprite)
		return;

	if(pSprite->m_dwFlags & FLAG_ROTATEABLESPRITE)
	{
		while(pSprite)
		{
			DrawWorldSprite(pDraw, pView, &pSprite->m_vPos, &pSprite->m_Rot, &pSprite->m_vScale,
				&pSprite->m_vColor, pSprite->m_dwFlags, pSprite->m_hSprite, pSprite->m_fAlpha, pSprite->m_fAngle);
			pSprite = (CanvasSprite*)pSprite->m_pNext;
		}
	}
	else
	{
		while(pSprite)
		{
			DrawCameraSprite(pDraw, pView, &pSprite->m_vPos, &pSprite->m_vScale,
				&pSprite->m_vColor, pSprite->m_dwFlags, pSprite->m_hSprite, pSprite->m_fAlpha, pSprite->m_fAngle);
			pSprite = (CanvasSprite*)pSprite->m_pNext;
		}
	}
}


// ---------------------------------------------------------------------------
// The draw functions
// ---------------------------------------------------------------------------

#define FAR_SCALE	(1.0f / 256.0f)		// the size at a distance
#define FAR_ALPHA	(1.0f / 768.0f)
#define FAR_TURN	0.00613592332f		// the angle at a distance: 2 pi / 1024

// Sets the states that a sprite needs, but only if they are different.
static inline void SetSpriteStates(ICanvasDraw *pDraw, DDWORD dwFlags)
{
	DDWORD dwSrc, dwDest, dwZRead;
	pDraw->GetState(CANVASSTATE_SRCBLEND, &dwSrc);
	pDraw->GetState(CANVASSTATE_DESTBLEND, &dwDest);
	pDraw->GetState(CANVASSTATE_ZREAD, &dwZRead);

	// 2 (one) with the flag 0x10, or else 6 (one less the alpha).
	DDWORD dwNewDest = ((DBYTE)~dwFlags & 0x10 | 8) >> 2;
	DDWORD dwNewZRead = (DBYTE)~dwFlags >> 7;

	if(dwSrc != CANVASBLEND_SRCALPHA)
		pDraw->SetState(CANVASSTATE_SRCBLEND, CANVASBLEND_SRCALPHA);
	if(dwNewDest != dwDest)
		pDraw->SetState(CANVASSTATE_DESTBLEND, dwNewDest);
	if(dwNewZRead != dwZRead)
		pDraw->SetState(CANVASSTATE_ZREAD, dwNewZRead);
}


// The row of a matrix by a point.
#define MAT_ROW(mat, r, v)	((mat)->m[r][0]*(v).x + (mat)->m[r][1]*(v).y + (mat)->m[r][2]*(v).z)
#define MAT_MULVEC(out, mat, v) \
	{(out).x = MAT_ROW(mat, 0, v); (out).y = MAT_ROW(mat, 1, v); (out).z = MAT_ROW(mat, 2, v);}


void DrawCameraSprite(ICanvasDraw *pDraw, CanvasView *pView, DVector *pPos, DVector *pScale, DVector *pColor, DDWORD dwFlags, HCANVASSPRITE hSprite, float fAlpha, float fAngle)
{
	SetSpriteStates(pDraw, dwFlags);

	DVector vPos;
	DMatrix *pToCamera = pView->m_pWorldToCamera;
	vPos.x = MAT_ROW(pToCamera, 0, *pPos) + pToCamera->m[0][3];
	vPos.y = MAT_ROW(pToCamera, 1, *pPos) + pToCamera->m[1][3];
	vPos.z = MAT_ROW(pToCamera, 2, *pPos) + pToCamera->m[2][3];

	if(pDraw->SetTexture(hSprite) == DE_ERROR)
		return;

	CanvasTextureInfo info;
	pDraw->GetTextureInfo(&info);
	CanvasTextureStage *pStage = &info.m_Stages[info.m_iStage];
	float fWidth = pStage->m_Width;
	float fHeight = pStage->m_Height;
	float fU1 = pStage->m_ScaleU;
	float fU2 = (fWidth - 1.0f) * fU1;
	float fV1 = pStage->m_ScaleV;
	float fV2 = (fHeight - 1.0f) * fV1;

	fWidth *= pScale->x;
	fHeight *= pScale->y;

	float fA = fAlpha * 255.0f;
	DBYTE nA;
	if(dwFlags & FLAG_GLOWSPRITE)
	{
		float fFar = vPos.z * FAR_SCALE;
		fWidth = fFar * fWidth;
		fHeight = fFar * fHeight;

		float fFade = vPos.z * FAR_ALPHA;
		if(fFade < 0.0f)
			fFade = 0.0f;
		else if(fFade > 0.75f)
			fFade = 0.75f;
		nA = (DBYTE)(fFade * fA);

		fAngle = vPos.z * FAR_TURN;
		static DVector vDir;
		VEC_SUB(vDir, vPos, pView->m_Pos);
		float fMag = 1.0f / VEC_MAG(vDir);
		vDir.x = fMag * vDir.x;
		vDir.y = fMag * vDir.y;
		vDir.z = fMag * vDir.z;
		fAngle = VEC_DOT(vDir, pView->m_Right) * MATH_PI + fAngle;
	}
	else
		nA = (DBYTE)fA;

	DMatrix mTurn;
	Mat_Identity(&mTurn);
	((Matrix*)&mTurn)->SetRotation(&pView->m_Forward, fAngle);

	DVector vUp, vRight, vWorldUp, vWorldRight;
	MAT_MULVEC(vWorldUp, &mTurn, pView->m_Up);
	MAT_MULVEC(vWorldRight, &mTurn, pView->m_Right);
	MAT_MULVEC(vUp, pView->m_pView, vWorldUp);
	MAT_MULVEC(vRight, pView->m_pView, vWorldRight);

	VEC_MULSCALAR(vRight, vRight, fWidth);
	VEC_MULSCALAR(vUp, vUp, fHeight);

	DVector vLeftSide, vRightSide;
	VEC_SUB(vLeftSide, vPos, vRight);
	VEC_ADD(vRightSide, vRight, vPos);

	CanvasVertex verts[4];
	VEC_ADD(verts[0].m_Pos, vLeftSide, vUp);
	VEC_ADD(verts[1].m_Pos, vRightSide, vUp);
	VEC_SUB(verts[2].m_Pos, vRightSide, vUp);
	VEC_SUB(verts[3].m_Pos, vLeftSide, vUp);

	DBYTE nR = (DBYTE)(pColor->x * 255.0f);
	DBYTE nG = (DBYTE)(pColor->y * 255.0f);
	DBYTE nB = (DBYTE)(pColor->z * 255.0f);

	verts[0].m_U = fU1;
	verts[0].m_V = fV1;
	verts[0].m_R = nR;
	verts[0].m_G = nG;
	verts[0].m_B = nB;
	verts[0].m_A = nA;
	verts[1].m_U = fU2;
	verts[1].m_V = fV1;
	verts[1].m_R = nR;
	verts[1].m_G = nG;
	verts[1].m_B = nB;
	verts[1].m_A = nA;
	verts[2].m_U = fU2;
	verts[2].m_V = fV2;
	verts[2].m_R = nR;
	verts[2].m_G = nG;
	verts[2].m_B = nB;
	verts[2].m_A = nA;
	verts[3].m_U = fU1;
	verts[3].m_V = fV2;
	verts[3].m_R = nR;
	verts[3].m_G = nG;
	verts[3].m_B = nB;
	verts[3].m_A = nA;

	pDraw->DrawCameraPrimitive(verts, 4, 0);
}


void DrawSpriteCanvas(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser)
{
	CanvasView *pView = 0;
	pDraw->GetView(&pView);
	if(!pView)
		return;

	DDWORD dwSrc, dwDest, dwZRead;
	pDraw->GetState(CANVASSTATE_SRCBLEND, &dwSrc);
	pDraw->GetState(CANVASSTATE_DESTBLEND, &dwDest);
	pDraw->GetState(CANVASSTATE_ZREAD, &dwZRead);

	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hObject);
	DDWORD dwNewDest = ((DBYTE)~dwFlags & 0x10 | 8) >> 2;
	DDWORD dwNewZRead = (DBYTE)~dwFlags >> 7;
	if(dwSrc != CANVASBLEND_SRCALPHA)
		pDraw->SetState(CANVASSTATE_SRCBLEND, CANVASBLEND_SRCALPHA);
	if(dwNewDest != dwDest)
		pDraw->SetState(CANVASSTATE_DESTBLEND, dwNewDest);
	if(dwNewZRead != dwZRead)
		pDraw->SetState(CANVASSTATE_ZREAD, dwNewZRead);

	DVector vObject, vScale, vPos;
	float fAngle;
	g_pClientDE->GetObjectPos(hObject, &vObject);
	g_pClientDE->GetObjectScale(hObject, &vScale);
	g_pClientDE->GetSpriteUnknown_0x160(hObject, &fAngle);

	DMatrix *pToCamera = pView->m_pWorldToCamera;
	vPos.x = MAT_ROW(pToCamera, 0, vObject) + pToCamera->m[0][3];
	vPos.y = MAT_ROW(pToCamera, 1, vObject) + pToCamera->m[1][3];
	vPos.z = MAT_ROW(pToCamera, 2, vObject) + pToCamera->m[2][3];

	if(pDraw->SetDefaultTexture() == DE_ERROR)
		return;

	CanvasTextureInfo info;
	pDraw->GetTextureInfo(&info);
	CanvasTextureStage *pStage = &info.m_Stages[info.m_iStage];
	float fWidth = pStage->m_Width;
	float fHeight = pStage->m_Height;
	float fU1 = pStage->m_ScaleU;
	float fU2 = (fWidth - 1.0f) * fU1;
	float fV1 = pStage->m_ScaleV;
	float fV2 = (fHeight - 1.0f) * fV1;

	fWidth = vScale.x * fWidth;
	fHeight = vScale.y * fHeight;

	float fA;
	g_pClientDE->GetObjectColor(hObject, 0, 0, 0, &fA);
	fA *= 255.0f;

	DBYTE nA;
	if(dwFlags & FLAG_GLOWSPRITE)
	{
		float fFar = vPos.z * FAR_SCALE;
		fWidth = fFar * fWidth;
		fHeight = fFar * fHeight;

		float fFade = vPos.z * FAR_ALPHA;
		if(fFade < 0.0f)
			fFade = 0.0f;
		else if(fFade > 0.75f)
			fFade = 0.75f;
		nA = (DBYTE)(fFade * fA);

		fAngle = vPos.z * FAR_TURN;
		static DVector vDir;
		VEC_SUB(vDir, vPos, pView->m_Pos);
		float fMag = 1.0f / VEC_MAG(vDir);
		vDir.x = fMag * vDir.x;
		vDir.y = fMag * vDir.y;
		vDir.z = fMag * vDir.z;
		fAngle = VEC_DOT(vDir, pView->m_Right) * MATH_PI + fAngle;
	}
	else
		nA = (DBYTE)fA;

	DMatrix mTurn;
	Mat_Identity(&mTurn);
	((Matrix*)&mTurn)->SetRotation(&pView->m_Forward, fAngle);

	DVector vUp, vRight, vWorldUp, vWorldRight;
	MAT_MULVEC(vWorldUp, &mTurn, pView->m_Up);
	MAT_MULVEC(vWorldRight, &mTurn, pView->m_Right);
	MAT_MULVEC(vUp, pView->m_pView, vWorldUp);
	MAT_MULVEC(vRight, pView->m_pView, vWorldRight);

	VEC_MULSCALAR(vRight, vRight, fWidth);
	VEC_MULSCALAR(vUp, vUp, fHeight);

	DVector vLeftSide, vRightSide;
	VEC_SUB(vLeftSide, vPos, vRight);
	VEC_ADD(vRightSide, vRight, vPos);

	CanvasVertex verts[4];
	VEC_ADD(verts[0].m_Pos, vLeftSide, vUp);
	VEC_ADD(verts[1].m_Pos, vRightSide, vUp);
	VEC_SUB(verts[2].m_Pos, vRightSide, vUp);
	VEC_SUB(verts[3].m_Pos, vLeftSide, vUp);

	verts[0].m_U = fU1;
	verts[0].m_V = fV1;
	verts[0].m_R = verts[0].m_G = verts[0].m_B = 0xff;
	verts[0].m_A = nA;
	verts[1].m_U = fU2;
	verts[1].m_V = fV1;
	verts[1].m_R = verts[1].m_G = verts[1].m_B = 0xff;
	verts[1].m_A = nA;
	verts[2].m_U = fU2;
	verts[2].m_V = fV2;
	verts[2].m_R = verts[2].m_G = verts[2].m_B = 0xff;
	verts[2].m_A = nA;
	verts[3].m_U = fU1;
	verts[3].m_V = fV2;
	verts[3].m_R = verts[3].m_G = verts[3].m_B = 0xff;
	verts[3].m_A = nA;

	pDraw->DrawCameraPrimitive(verts, 4, 0);
}


void DrawCanvas(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser)
{
	if(!pUser)
		return;
	if(!g_bDrawBiased)
	{
		if(g_pClientDE->GetObjectFlags(hObject) & FLAG_SPRITEBIAS)
			return;
	}
	((Canvas*)pUser)->DrawSame(pDraw, hObject, pUser);
}


#define LIMIT_COORD(x, d)	if((x) > 100000.0f || (x) < -100000.0f) (x) = (d)

void DrawWorldSprite(ICanvasDraw *pDraw, CanvasView *pView, DVector *pPos, DRotation *pRot, DVector *pScale, DVector *pColor, DDWORD dwFlags, HCANVASSPRITE hSprite, float fAlpha, float fAngle)
{
	SetSpriteStates(pDraw, dwFlags);

	if(pDraw->SetTexture(hSprite) == DE_ERROR)
		return;

	CanvasTextureInfo info;
	pDraw->GetTextureInfo(&info);
	CanvasTextureStage *pStage = &info.m_Stages[info.m_iStage];
	float fWidth = pStage->m_Width;
	float fHeight = pStage->m_Height;
	float fU1 = pStage->m_ScaleU;
	float fU2 = (fWidth - 1.0f) * pStage->m_ScaleU;
	float fV1 = pStage->m_ScaleV;
	float fV2 = (fHeight - 1.0f) * fV1;

	LIMIT_COORD(pRot->m_Vec.x, 0.0f);
	LIMIT_COORD(pRot->m_Vec.y, 0.0f);
	LIMIT_COORD(pRot->m_Vec.z, 0.0f);
	LIMIT_COORD(pRot->m_Spin, 1.0f);

	DMatrix mat;
	RotationToMatrix(pRot, &mat);
	mat.m[0][0] *= pScale->x;
	mat.m[1][0] *= pScale->x;
	mat.m[2][0] *= pScale->x;
	mat.m[0][1] *= pScale->y;
	mat.m[1][1] *= pScale->y;
	mat.m[2][1] *= pScale->y;
	mat.m[0][2] *= pScale->z;
	mat.m[1][2] *= pScale->z;
	mat.m[2][2] *= pScale->z;
	if(pPos)
	{
		mat.m[0][3] = pPos->x;
		mat.m[1][3] = pPos->y;
		mat.m[2][3] = pPos->z;
	}

	DBYTE nR = (DBYTE)(pColor->x * 255.0f);
	DBYTE nG = (DBYTE)(pColor->y * 255.0f);
	DBYTE nB = (DBYTE)(pColor->z * 255.0f);
	DBYTE nA = (DBYTE)(fAlpha * 255.0f);

	CanvasVertex verts[4];
	CanvasVertex *pVert;

	pVert = &verts[s_nTopLeft];
	VEC_SET(pVert->m_Pos, -fWidth, fHeight, 0.0f);
	pVert->m_U = fU1;
	pVert->m_V = fV1;
	pVert->m_R = nR;
	pVert->m_G = nG;
	pVert->m_B = nB;
	pVert->m_A = nA;

	pVert = &verts[s_nTopRight];
	VEC_SET(pVert->m_Pos, fWidth, fHeight, 0.0f);
	pVert->m_U = fU2;
	pVert->m_V = fV1;
	pVert->m_R = nR;
	pVert->m_G = nG;
	pVert->m_B = nB;
	pVert->m_A = nA;

	pVert = &verts[s_nBottomRight];
	VEC_SET(pVert->m_Pos, fWidth, -fHeight, 0.0f);
	pVert->m_U = fU2;
	pVert->m_V = fV2;
	pVert->m_R = nR;
	pVert->m_G = nG;
	pVert->m_B = nB;
	pVert->m_A = nA;

	pVert = &verts[s_nBottomLeft];
	VEC_SET(pVert->m_Pos, -fWidth, -fHeight, 0.0f);
	pVert->m_U = fU1;
	pVert->m_V = fV2;
	pVert->m_R = nR;
	pVert->m_G = nG;
	pVert->m_B = nB;
	pVert->m_A = nA;

	for(int i=0; i < 4; i++)
	{
		DVector vPoint = verts[i].m_Pos;
		float fW = 1.0f / (MAT_ROW(&mat, 3, vPoint) + mat.m[3][3]);
		verts[i].m_Pos.x = (MAT_ROW(&mat, 0, vPoint) + mat.m[0][3]) * fW;
		verts[i].m_Pos.y = (MAT_ROW(&mat, 1, vPoint) + mat.m[1][3]) * fW;
		verts[i].m_Pos.z = (MAT_ROW(&mat, 2, vPoint) + mat.m[2][3]) * fW;
	}

	pDraw->DrawPrimitive(verts, 4, 0);
}


void RotationToMatrix(DRotation *pRot, DMatrix *pMat)
{
	float w = pRot->m_Spin, z = pRot->m_Vec.z, y = pRot->m_Vec.y, x = pRot->m_Vec.x;
	float s = 2.0f / (x*x + y*y + z*z + w*w);
	float xs = s * pRot->m_Vec.x;
	float ys = s * pRot->m_Vec.y;
	float zs = s * pRot->m_Vec.z;
	float wx = xs * pRot->m_Spin;
	float wy = ys * pRot->m_Spin;
	float wz = zs * pRot->m_Spin;
	float xx = xs * pRot->m_Vec.x;
	float xy = ys * pRot->m_Vec.x;
	float xz = zs * pRot->m_Vec.x;
	float yy = ys * pRot->m_Vec.y;
	float yz = zs * pRot->m_Vec.y;
	float zz = zs * pRot->m_Vec.z;

	pMat->m[0][0] = 1.0f - (zz + yy);
	pMat->m[0][1] = xy - wz;
	pMat->m[0][2] = xz + wy;
	pMat->m[1][0] = xy + wz;
	pMat->m[1][1] = 1.0f - (zz + xx);
	pMat->m[1][2] = yz - wx;
	pMat->m[2][0] = xz - wy;
	pMat->m[2][1] = yz + wx;
	pMat->m[2][2] = 1.0f - (yy + xx);
	pMat->m[3][0] = pMat->m[3][1] = pMat->m[3][2] = 0.0f;
	pMat->m[0][3] = pMat->m[1][3] = pMat->m[2][3] = 0.0f;
	pMat->m[3][3] = 1.0f;
}


// Draws all the sprites of a canvas.
void DrawAllCanvas(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser)
{
	if(pUser)
		((Canvas*)pUser)->Draw(pDraw, hObject, pUser);
}
