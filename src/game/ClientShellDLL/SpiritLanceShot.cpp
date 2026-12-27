// SpiritLanceShot.cpp -- the lance of the Beast King, and its beam.
//
// cshell.dll 0x2008e990 to 0x2008ffa0. The names are ours.

#include <string.h>
#include "SpiritLanceShot.h"
#include "ExternalData.h"
#include "Random.h"
#include "Trace.h"
#include "VectorNorm.h"

typedef char CheckSpiritLance[sizeof(SpiritLanceWeapon) == 0x31c ? 1 : -1];
typedef char CheckSpiritLanceShot[sizeof(SpiritLanceShot) == 0xb0 ? 1 : -1];
typedef char CheckLanceBeam[sizeof(LanceBeam) == 0x1a4 ? 1 : -1];
typedef char CheckLanceRing[sizeof(LanceRing) == 0x204 ? 1 : -1];

static float	s_fDamageRadius = 2.0f;		// 0x20111ffc: from the external data
static float	s_fShowTime = 1.0f;			// 0x20112000


SpiritLanceWeapon::SpiritLanceWeapon(CClientShell *pShell)
{
	m_pType = &g_SpiritLance;
	SetShell(pShell);
	g_ExternalData.GetFloat("SpiritLance", "DamageRadius", &s_fDamageRadius);
}


SpiritLanceWeapon::~SpiritLanceWeapon()
{
	HideLight();
}


void SpiritLanceWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);
}


void SpiritLanceWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	m_Model.HideNode("d_lance", true);
	AimFrame frame(&vPos, &rRot);
	ShotMgr::AddShot(&g_ShotMgr, ObjectRef(0), SHOT_SPIRITLANCE, false, NO_SHOT_ID, frame.m_vPos, frame.m_vForward);
	ClientWeapon::Fire(-1, frame.m_vPos, frame.m_rRot);
}


int SpiritLanceWeapon::OnOtherKey(int i, char **ppArgs, int nArgs)
{
	if(stricmp(ppArgs[i-1], "attack_done") == 0)
		m_Model.HideNode("d_lance", false);
	return i;
}


SpiritLanceShot::SpiritLanceShot() : Shot(m_Object)
{
	m_pBeam = 0;
	m_pRing = 0;
}


SpiritLanceShot::~SpiritLanceShot()
{
	if(m_pBeam)
	{
		delete m_pBeam;
		m_pBeam = 0;
	}
	if(m_pRing)
	{
		delete m_pRing;
		m_pRing = 0;
	}
}


void SpiritLanceShot::Init(va_list args)
{
	ARG_VECTOR(args, m_vPos)
	ARG_VECTOR(args, m_vDir)
}


bool SpiritLanceShot::Start(bool bServer)
{
	DVector vPos = m_vPos;
	DVector vDir = m_vDir;
	m_ShowTimer.Start(s_fShowTime);
	// The direction can be vertical.
	DVector vSide;
	if(vDir.y != 1.0f && vDir.y != -1.0f)
	{
		vSide.x = vDir.z;
		vSide.y = 0.0f;
		vSide.z = -vDir.x;
	}
	else
	{
		vSide.x = 1.0f;
		vSide.y = 0.0f;
		vSide.z = 0.0f;
	}
	Normalize(&vSide);
	DVector vCross;
	CrossVec(&vCross, &vDir, &vSide);
	DVector vUp = -vCross;
	Rotation rRot;
	rRot.Align(&vDir, &vUp);
	m_Frame.Set(&vPos, &rRot);

	TraceInfo hit;
	hit.TraceDir(m_vPos, m_vDir, 4000.0f, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterWorld, m_Object.m_hObject, 0x40c3);
	m_fLength = hit.m_fDist;
	m_pBeam = new LanceBeam(m_Frame, m_fLength, 30.0f);
	DVector vPoint = hit.m_vPoint - m_vDir;
	m_pRing = new LanceRing(vPoint, hit.m_Plane.m_Normal);

	HLOCALOBJ hWorld = 0;
	g_pPhysicsLT->GetWorldObject(&hWorld);
	if(hit.m_hPoly != (HPOLY)INVALID_HPOLY && hit.m_hObject == hWorld)
	{
		DDWORD dwSurface;
		g_pClientDE->GetPolyTextureFlags(hit.m_hPoly, &dwSurface);
		if((dwSurface & 0x7fff) || !dwSurface)
		{
			float fScale = Random(0.4f, 0.6f);
			GrowingMark *pMark = AddGrowingMark(vPoint, hit.m_Plane.m_Normal, g_SpiritLance.m_pSprites[3], hit.m_hPoly, 15,
				Random(14.0f, 20.0f), fScale, fScale);
			if(pMark)
				g_pClientDE->SetObjectFlags(pMark->m_Object.m_hObject, g_pClientDE->GetObjectFlags(pMark->m_Object.m_hObject) & ~FLAG_SOLIDLIGHT);
		}
	}
	return true;
}


void SpiritLanceShot::UpdateShot(float fTime)
{
	m_ShowTimer.Update(fTime);
	if(m_pBeam && !m_pBeam->Update(fTime))
	{
		delete m_pBeam;
		m_pBeam = 0;
	}
	if(m_pRing && !m_pRing->Update(fTime))
	{
		delete m_pRing;
		m_pRing = 0;
	}
	if(!m_pBeam && !m_pRing)
		m_bDone = true;
}


LanceBeam::LanceBeam(AimFrame frame, float fLength, float f3) : m_Strip(20)
{
	m_Frame = frame;
	m_fLength = fLength;
	m_Timer.Start(s_fShowTime);
	m_fAngle = Random(0.0f, 360.0f);
	m_Unknown1a0 = f3;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE | FLAG_SOLIDLIGHT;
	strcpy(create.m_SkinName, g_SpiritLance.m_pSprites[1]);
	m_hContainer = MakeObject(&create);
	g_pClientDE->SetObjectPos(m_hContainer, &frame.m_vPos);
	m_Strip.SetContainer(ObjectRef(m_hContainer.m_hObject));
}


LanceBeam::~LanceBeam()
{
	m_Strip.Clear();
	if(m_hContainer.m_hObject)
	{
		DestroyObject(m_hContainer.m_hObject);
		m_hContainer.m_hObject = 0;
	}
}


bool LanceBeam::Update(float fTime)
{
	if(m_Timer.IsDone(fTime))
		return false;

	float fLeft = 1.0f - m_Timer.GetFraction();
	m_Strip.DeleteAll();
	float fAlpha = fLeft * 0.9f;
	m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_fScaleU = m_fLength * (1.0f/32.0f);
	m_Strip.m_fU -= fTime;
	if(m_Strip.m_fU < 0.0f)
		m_Strip.m_fU += 1.0f;

	HLOCALOBJ hContainer = m_Strip.m_hStrip;
	g_pClientDE->SetObjectFlags(hContainer, g_pClientDE->GetObjectFlags(hContainer) | FLAG_SOLIDLIGHT);
	g_pClientDE->SetObjectFlags2(hContainer, g_pClientDE->GetObjectFlags2(hContainer) | 0x10);
	g_pClientDE->SetObjectPos(hContainer, &m_Frame.m_vPos);

	StripRing start;
	start.m_vCenter = m_Frame.m_vPos;
	start.m_fHeight = s_fDamageRadius;
	start.m_fWidth = s_fDamageRadius;
	start.m_vUp = m_Frame.m_vUp;
	start.m_vRight = m_Frame.m_vRight;
	start.m_fAngle = 0.0f;
	StripRing end = start;
	end.m_vCenter += m_Frame.m_vForward * m_fLength;
	m_Strip.AddCylinder(&start, &end);
	return true;
}


LanceRing::LanceRing(DVector vPos, DVector vNormal) : m_Strip(20)
{
	m_Timer.Start(s_fShowTime);
	m_fAngle = Random(0.0f, 360.0f);
	// The direction can be vertical.
	DVector vSide;
	if(vNormal.y != 1.0f && vNormal.y != -1.0f)
	{
		vSide.x = vNormal.z;
		vSide.y = 0.0f;
		vSide.z = -vNormal.x;
	}
	else
	{
		vSide.x = 1.0f;
		vSide.y = 0.0f;
		vSide.z = 0.0f;
	}
	Normalize(&vSide);
	DVector vCross;
	CrossVec(&vCross, &vNormal, &vSide);
	DVector vUp = -vCross;
	Rotation rRot;
	rRot.Align(&vNormal, &vUp);
	m_Frame.Set(&vPos, &rRot);

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE | FLAG_SOLIDLIGHT;
	strcpy(create.m_SkinName, g_SpiritLance.m_pSprites[2]);
	m_hContainer = MakeObject(&create);
	g_pClientDE->SetObjectPos(m_hContainer, &m_Frame.m_vPos);
	m_Strip.SetContainer(ObjectRef(m_hContainer));
	m_Strip.m_fScaleV = 32.0f;
	g_pClientDE->SetObjectFlags(m_hContainer, g_pClientDE->GetObjectFlags(m_hContainer) | FLAG_SOLIDLIGHT);
	g_pClientDE->SetObjectFlags2(m_hContainer, g_pClientDE->GetObjectFlags2(m_hContainer) | 0x10);
	g_pClientDE->SetObjectPos(m_hContainer, &m_Frame.m_vPos);

	m_Inner.m_vCenter = m_Frame.m_vPos;
	m_Inner.m_fAngle = 0.0f;
	m_Inner.m_fHeight = 0.05f;
	m_Inner.m_fWidth = 0.05f;
	m_Inner.m_vUp = m_Frame.m_vUp;
	m_Inner.m_vRight = m_Frame.m_vRight;
	m_Outer = m_Inner;
}


LanceRing::~LanceRing()
{
	m_Strip.Clear();
}


bool LanceRing::Update(float fTime)
{
	if(m_Timer.IsDone(fTime))
		return false;

	float fPart = m_Timer.GetFraction();
	m_Strip.DeleteAll();
	float fAlpha = (1.0f - fPart) * 0.9f;
	m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);

	m_Inner.m_fHeight = m_Inner.m_fWidth = s_fDamageRadius * fPart * fPart * 6.0f - 2.0f;
	m_Outer.m_fHeight = m_Outer.m_fWidth = fPart * fPart * 40.0f + 40.0f;
	m_Inner.m_fAngle += fTime * 128.0f;
	if(m_Inner.m_fAngle >= 360.0f)
		m_Inner.m_fAngle -= 360.0f;
	m_Outer.m_fAngle = m_Inner.m_fAngle;
	m_Strip.AddCylinder(&m_Inner, &m_Outer);
	return true;
}
