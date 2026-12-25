// MagmaCannonShot.cpp -- the magma cannon of the Demon, and the lines of its shots.
//
// cshell.dll 0x20089000 to 0x2008aa80. The names are ours.

#include <stdlib.h>
#include "MagmaCannonShot.h"
#include "ClientShell.h"
#include "PlayerDecls.h"
#include "Random.h"
#include "RayCast.h"
#include "VectorNorm.h"
#include "WeaponMgr.h"

typedef char CheckMagmaWeapon[sizeof(MagmaCannonWeapon) == 0x330 ? 1 : -1];
typedef char CheckMagmaShot[sizeof(MagmaCannonShot) == 0x17c ? 1 : -1];

#define SOUND_FAILED		((HSOUNDDE)-1)
#define MAX_MAGMA_HITS		4		// the objects that one shot can go through
#define SURF_NOIMPACT		0x80

static DVector	s_vExhausts[2];		// 0x201c0560: relative to the weapon
static int		s_nSeed;			// 0x201c067c


MagmaCannonWeapon::MagmaCannonWeapon(CClientShell *pShell)
{
	m_pType = &g_MagmaCannon;
	SetShell(pShell);
	m_fLastHeat = 0.0f;
	m_fHeat = 0.0f;
	m_hSmokeSound = 0;
	m_pCanvas = 0;
}


MagmaCannonWeapon::~MagmaCannonWeapon()
{
	HideLight();
}


void MagmaCannonWeapon::HideLight()
{
	ClientWeapon::HideLight();
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


void MagmaCannonWeapon::HideMuzzle()
{
	m_Model.HideNode("hide_exhaust1", true);
	m_Model.HideNode("hide_exhaust2", true);
	m_Model.HideNode("hide_smoke", true);
	ClientWeapon::HideMuzzle();
}


bool MagmaCannonWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;

	if(!m_pCanvas)
	{
		DVector vPos;
		DRotation rRot;
		g_pClientDE->GetObjectPos(m_Model, &vPos);
		g_pClientDE->GetObjectRotation(m_Model, &rRot);
		m_pCanvas = CreateCanvas(&vPos, &rRot, m_pType->m_pSprites[2], 0x2c1, DrawCanvas, 0x100);
	}
	m_fHeat = 0.0f;
	m_fLastHeat = 0.0f;
	m_bSmoke = g_pClientShell->m_pWeaponMgr->m_bShow;
	return true;
}


bool MagmaCannonWeapon::Attack()
{
	if(!ClientWeapon::Attack())
		return false;
	if(m_fHeat < 25.0f)
		m_fHeat += 10.0f;
	return true;
}


void MagmaCannonWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);

	Rotation rRot;
	char *pNode = m_Model.FindNode("hide_exhaust1");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &s_vExhausts[0], &rRot);
	pNode = m_Model.FindNode("hide_exhaust2");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &s_vExhausts[1], &rRot);

	if(m_fHeat > 0.0f)
	{
		m_fHeat -= fTime * 5.0f;
		if(m_fHeat < 0.0f)
			m_fHeat = 0.0f;
	}

	if(m_fHeat >= 10.0f)
	{
		int nSmoke = (int)(m_fHeat * 0.125f);
		for(int i=0; i < nSmoke; i++)
			AddSmoke(RandomInt(1), false);

		if(!m_hSmokeSound)
		{
			if(m_fLastHeat < 10.0f)
				PlaySound(8, 1, 0);
			else
				PlaySound(5, 1, 0);
			m_hSmokeSound = PlaySound(6, 1, 0);
			if(!m_hSmokeSound)
				m_hSmokeSound = SOUND_FAILED;
		}
	}
	else if(m_hSmokeSound)
	{
		int nSmoke = (int)(m_fHeat * 4.0f);
		for(int i=0; i < nSmoke; i++)
			AddSmoke(RandomInt(1), true);

		if(m_hSmokeSound != SOUND_FAILED)
			StopSound(m_hSmokeSound);
		m_hSmokeSound = 0;
		PlaySound(7, 1, 0);
	}
	m_fLastHeat = m_fHeat;
}


void MagmaCannonWeapon::UpdateAlways(float fTime)
{
	if(m_pCanvas)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_Model, &vPos);
		Rotation rRot;
		g_pClientDE->GetObjectRotation(m_Model, &rRot);
		m_pCanvas->Move(&vPos, &rRot, fTime);
	}
}


void MagmaCannonWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	s_nSeed = RandomInt(0xffff);
	if(g_pClientShell->IsNetClient())
	{
		DVector vDir;
		rRot.GetForward(&vDir);
		FireMagmaBlast(g_NetClient.m_nID, vPos, vDir, s_nSeed);
	}
	SendAttack(nIndex, vPos, rRot, 0x10);
}


void MagmaCannonWeapon::WriteAttack(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageWord(hWrite, (D_WORD)s_nSeed);
}


// The smoke follows the exhaust. The number of the exhaust is 0x28 bytes after the point.
static void GetExhaustPos(DVector *pPos)		// 0x20089760
{
	*pPos = s_vExhausts[((int*)pPos)[10]];
}


void MagmaCannonWeapon::AddSmoke(int nExhaust, bool bStop)
{
	if(!m_bSmoke)
		return;

	SmokeSpawn smoke;
	DVector vPos;
	vPos.x = Random(-0.1f, 0.1f);
	vPos.y = -0.1f;
	vPos.z = Random(-0.1f, 0.1f);
	smoke.m_vPos = vPos;
	float fScale = Random(0.001f, 0.005f);
	VEC_SET(smoke.m_vScale, fScale, fScale, fScale);
	fScale = Random(0.02f, 0.05f);
	VEC_SET(smoke.m_vEndScale, fScale, fScale, fScale);
	smoke.m_Filename.Set(m_pType->m_pSprites[2]);
	VEC_SET(smoke.m_vAccel, 0.0f, 4.0f, 0.0f);
	smoke.m_pfnPath = GetExhaustPos;
	smoke.m_pPathUser = (void*)nExhaust;
	smoke.m_fTime = Random(1.0f, 1.25f);
	smoke.m_dwFlags = 0x2c0;
	if(bStop)
		smoke.m_vAccel.y = Random(6.0f, 12.0f);

	if(m_pCanvas)
	{
		CanvasSprite *pSprite = (CanvasSprite*)smoke.Create(m_pCanvas);
		if(pSprite)
		{
			m_pCanvas->Add(pSprite);
			pSprite->SetColor(0.1f, 0.1f, 0.1f, 1.0f);
		}
	}
}


void MagmaCannonWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	m_bSmoke = bShow;
	if(m_pCanvas)
		m_pCanvas->Clear();
}


MagmaCannonShot::MagmaCannonShot() : Shot(m_Object)
{
}


MagmaCannonShot::~MagmaCannonShot()
{
	Remove();
}


void MagmaCannonShot::Remove()
{
	m_Poly.Remove();
	if(m_hOwner)
	{
		g_pClientDE->DeleteObject(m_hOwner);
		m_hOwner = 0;
	}
	Stop();
}


void MagmaCannonShot::Init(va_list args)
{
	char nID = (char)va_arg(args, int);
	ARG_VECTOR(args, m_vStart)
	ARG_VECTOR(args, m_vEnd)
	ARG_VECTOR(args, m_vNormal)
	m_hPoly = va_arg(args, HPOLY);
	m_nHitFlags = (char)va_arg(args, int);
	m_vStart.x -= 5.0f;
	m_vStart.y -= 5.0f;
	m_vStart.z -= 5.0f;
	m_pType = &g_MagmaCannon;

	if(nID == (char)g_NetClient.m_nID && IsPlayerCamera())
		return;

	PlayerView *pView = g_NetClient.m_Views.Find(nID);
	if(pView && pView->m_pWeapons[6] && pView->m_pWeapons[6]->m_pModel)
	{
		Rotation rRot;
		ObjectHandle model(pView->m_pWeapons[6]->m_pModel->m_hModels[1]);
		char *pNode = model.FindNode("#muzzle");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(model.m_hObject, pNode, &m_vStart, &rRot);
	}
}


bool MagmaCannonShot::Start(bool bServer)
{
	m_vDir = m_vEnd - m_vStart;
	m_vLine = m_vDir;
	m_fLength = m_fDist = VEC_MAG(m_vDir);
	Normalize(&m_vDir);

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_SOLIDLIGHT;
	m_hOwner = MakeObject(&create);
	if(!m_hOwner)
		return false;

	m_Poly.m_Corners[0].m_vPos = DVector(m_vStart.x - 4.0f, m_vStart.y, m_vStart.z);
	m_Poly.m_Corners[1].m_vPos = DVector(m_vStart.x + 4.0f, m_vStart.y, m_vStart.z);
	m_Poly.m_Corners[2].m_vPos = DVector(m_vEnd.x - 4.0f, m_vEnd.y, m_vEnd.z);
	m_Poly.m_Corners[3].m_vPos = DVector(m_vEnd.x + 4.0f, m_vEnd.y, m_vEnd.z);
	m_Poly.m_dwFlags |= 2;
	m_Poly.Create(m_hOwner, m_pType->m_pSprites[1]);

	float fTime = m_fDist * 0.0005f;
	if(fTime >= 0.1f)
		fTime = 0.1f;
	m_fTime = m_fLeft = fTime;

	if(!(m_nHitFlags & 3))
	{
		SmokeSpawn smoke;
		float fScale = Random(0.3f, 0.6f);
		VEC_SET(smoke.m_vEndScale, fScale, fScale, fScale);
		fScale = (float)(fScale * 0.5);
		VEC_SET(smoke.m_vAccel, 0.0f, 2.0f, 0.0f);
		VEC_SET(smoke.m_vScale, fScale, fScale, fScale);
		smoke.m_vPos = m_vEnd - m_vDir;
		smoke.m_fTime = 0.5f;
		smoke.Add(0);

		SparkSpawn spark;
		spark.m_vPos = m_vEnd;
		((Vector3*)&spark.m_vDir)->Reflect(&m_vDir, &m_vNormal);
		spark.m_fTime = Random(0.4f, 0.75f);
		spark.m_fHalfWidth = 0.75f;
		spark.m_fSpeed = Random(50.0f, 100.0f);
		spark.m_fLength = 2.0f;
		spark.Create(true);

		AddMarks(m_vEnd, m_vNormal, m_hPoly);
	}
	return true;
}


void MagmaCannonShot::UpdateShot(float fTime)
{
	m_fLeft -= fTime;
	StripQuad *pLine = m_Poly.m_pLine;
	if(!pLine)
		return;

	m_Poly.MoveContainer();
	float fPart = 1.0f - m_fLeft / m_fTime;
	DVector vPos = m_vStart + m_vLine * fPart;
	pLine->m_Corners[0].m_vPos = DVector(vPos.x - 4.0f, vPos.y, vPos.z);
	vPos = m_vStart + m_vLine * fPart;
	pLine->m_Corners[1].m_vPos = DVector(vPos.x + 4.0f, vPos.y, vPos.z);

	float fAlpha = 1.0f - fPart;
	pLine->m_Corners[2].m_Color[3] = pLine->m_Corners[3].m_Color[3] = fAlpha;
	pLine->m_Corners[0].m_Color[3] = pLine->m_Corners[1].m_Color[3] = fAlpha * 0.75f;

	if(fPart >= 1.0f || fPart < 0.0f)
		Remove();
}


void MagmaCannonShot::AddMarks(DVector vPos, DVector vNormal, HPOLY hPoly)
{
	if(hPoly == (HPOLY)INVALID_HPOLY)
		return;

	DDWORD dwSurface;
	g_pClientDE->GetPolyTextureFlags(hPoly, &dwSurface);
	if((dwSurface & 0x8000) || (!(dwSurface & 0x7fff) && dwSurface))
		return;

	char *pSprite;
	int nKind = 1;
	if(dwSurface & 1)
		pSprite = m_pType->m_pSprites[3];
	else if(dwSurface & 0x12)
	{
		nKind = 2;
		pSprite = m_pType->m_pSprites[4];
	}
	else if(dwSurface & 0x4108)
		pSprite = m_pType->m_pSprites[5];
	else if(dwSurface & 0x3804)
		pSprite = m_pType->m_pSprites[6];
	else
	{
		nKind = 0;
		pSprite = m_pType->m_pSprites[7];
	}

	AddWallMark(vPos, vNormal, pSprite, hPoly, nKind);
	WallMark *pGlow = AddTimedWallMark(vPos, vNormal, m_pType->m_pSprites[8], hPoly, nKind, Random(1.0f, 3.0f));
	if(pGlow)
	{
		DVector vScale;
		g_pClientDE->GetObjectScale(pGlow->m_hObject, &vScale);
		vScale *= 2.5f;
		g_pClientDE->SetObjectScale(pGlow->m_hObject, &vScale);
	}
}


void FireMagmaBlast(int nID, DVector vPos, DVector vDir, int nSeed)
{
	Rotation rRot;
	rRot.Align(&vDir, &g_vUp);
	AimFrame aim;
	aim.Set(&vPos, &rRot);
	AimFrame frame;

	srand(nSeed);
	int seeds[MAX_MAGMA_SHOTS];
	for(int i=0; i < g_MagmaCannon.m_nShots; i++)
		seeds[i] = RandomInt(0xffff);

	for(i=0; i < g_MagmaCannon.m_nShots; i++)
	{
		frame = aim;
		srand(seeds[i]);
		frame.Spread(g_MagmaCannon.m_vSpread, 4.0f, g_MagmaCannon.m_Unknown14);
		// Each second shot has an effect.
		if(!(i & 1))
			FireMagmaShot(nID, frame);
	}
}


void AimFrame::Spread(DVector vSpread, float fAngle, DVector vOffset)
{
	DVector vForward = m_vForward;
	DVector vRight = m_vRight;
	DVector vUp = m_vUp;

	float fRight = Random(0.0f, vSpread.x) - vSpread.x * 0.5f;
	float fUp = Random(0.0f, vSpread.y) - vSpread.y * 0.5f;
	g_pClientDE->EulerRotateX(&m_rRot, DEG_TO_RAD(-(fUp * fAngle)));
	g_pClientDE->EulerRotateY(&m_rRot, DEG_TO_RAD(fRight * fAngle));
	g_pClientDE->GetRotationVectors(&m_rRot, &m_vUp, &m_vRight, &m_vForward);

	m_vPos += vRight * (vOffset.x + fRight);
	m_vPos += vUp * (vOffset.y + fUp);
	m_vPos += vForward * vOffset.z;
}


void FireMagmaShot(DBYTE nID, AimFrame frame)
{
	float fLeft = g_MagmaCannon.m_fRange;
	float fRange = fLeft;
	RayHit hit;
	float fDamageLeft = g_MagmaCannon.m_fMaxDamage;
	DVector vPos = frame.m_vPos;
	char nHitFlags = 0;
	HLOCALOBJ hWorld = 0;
	g_pPhysicsLT->GetWorldObject(&hWorld);
	int nHits = 0;

	do
	{
		hit.Cast(vPos, frame.m_vForward, fLeft, INTERSECT_OBJECTS | 0x04, FilterObject, 0, 0x4443);
		vPos = hit.m_vPoint;
		fLeft -= hit.m_fFraction * fRange;
		if(fLeft <= 0.0f || fDamageLeft <= 0.0f)
			break;
		if(hWorld == hit.m_hObject)
			break;
		nHits++;
	}
	while(nHits < MAX_MAGMA_HITS);

	HPOLY hPoly = hit.m_hPoly;
	if(hWorld != hit.m_hObject)
		hPoly = (HPOLY)INVALID_HPOLY;
	DDWORD dwSurface;
	g_pClientDE->GetPolyTextureFlags(hit.m_hPoly, &dwSurface);
	if(dwSurface & SURF_NOIMPACT)
	{
		hPoly = (HPOLY)INVALID_HPOLY;
		nHitFlags = 2;
	}

	DVector vNormal = hit.m_Plane.m_Normal;
	ShotMgr::AddShot(&g_ShotMgr, ObjectRef(0), SHOT_MAGMACANNON, false, NO_SHOT_ID,
		nID, frame.m_vPos, vPos, vNormal, hPoly, nHitFlags);
}
