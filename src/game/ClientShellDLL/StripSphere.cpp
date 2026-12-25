// StripSphere.cpp -- a sphere of polygons, one strip for each ring.
//
// cshell.dll 0x200b6760 to 0x200b72d0. The names are ours.

#include <string.h>
#include "StripSphere.h"
#include "TrigTable.h"
#include "VectorNorm.h"

#define SPHERE_ANGLE	179.0f


StripSphere::StripSphere()
{
	m_Color.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_fU = 0.0f;
	m_fV = 0.0f;
	m_fRepeatU = 1.0f;
	m_fRepeatV = 1.0f;
	m_fTurn = 0.0f;
	m_fStart = 0.0f;
	m_fEnd = 1.0f;
	memset(m_pStrips, 0, sizeof(m_pStrips));
	m_hObject = 0;
	m_bOwner = false;
	m_nStrips = 0;
}


StripSphere::~StripSphere()
{
}


void StripSphere::Create(int nStrips, int nSegments, char *pSprite)
{
	CreateObject(pSprite);

	m_nStrips = nStrips;
	if(nStrips > MAX_SPHERE_STRIPS)
		m_nStrips = MAX_SPHERE_STRIPS;
	m_nSegments = nSegments;
	m_fStripAngle = SPHERE_ANGLE / (float)m_nStrips;

	for(int i=0; i < m_nStrips; i++)
	{
		if(m_pStrips[i])
			delete m_pStrips[i];

		m_pStrips[i] = new PolyStrip(m_nSegments);
		if(m_pStrips[i])
			m_pStrips[i]->SetContainer(ObjectRef(m_hObject));
	}
}


void StripSphere::Update(DVector vPos, DVector vDir, DVector vScale)
{
	DVector vRight;

	if(vDir.y > 0.95f || vDir.y < -0.95f)
	{
		vRight.x = 1.0f;
		vRight.y = 0.0f;
		vRight.z = 0.0f;
	}
	else
	{
		vRight.x = vDir.z;
		vRight.z = -vDir.x;
		vRight.y = 0.0f;
		NormalizeVector(vRight);
	}

	Rotation rRot;
	DVector vUp;
	CrossVec(&vUp, &vDir, &vRight);
	rRot.Align(&vDir, &vUp);

	AimFrame frame(&vPos, &rRot);
	Update(frame, vScale);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	StripSphere::Update   [0x200b6ab0]
//	PURPOSE:	Makes the polygons from m_fStart to m_fEnd
// ----------------------------------------------------------------------- //

void StripSphere::Update(AimFrame frame, DVector vScale)
{
	m_Frame = frame;
	DeletePolys();
	g_pClientDE->SetObjectPos(m_hObject, &frame.m_vPos);

	float fPart = m_fStart;
	float fAngle = m_fStart * SPHERE_ANGLE + 0.5f;

	g_TickCounters.Start(g_nSphereTicks);
	float fSin = SinDegrees(fAngle);
	float fCos = CosDegrees(fAngle);
	g_TickCounters.Stop(g_nSphereTicks);

	for(int i=0; i < m_nStrips; i++)
	{
		PolyStrip *pStrip = m_pStrips[i];
		float fOldPart = fPart;
		StripRing start;
		StripRing end;

		start.m_vCenter = frame.m_vPos + frame.m_vForward * fCos * vScale.z;
		start.m_vUp = frame.m_vUp;
		start.m_fHeight = vScale.y * fSin;
		start.m_vRight = frame.m_vRight;
		start.m_fWidth = vScale.x * fSin;
		start.m_fAngle = m_fTurn;

		fAngle += m_fStripAngle;
		fPart = fAngle * (1.0f / SPHERE_ANGLE);
		if(fPart > m_fEnd)
		{
			fAngle -= m_fStripAngle - (m_fEnd - fOldPart) / (fPart - fOldPart) * m_fStripAngle;
			fPart = m_fEnd;
		}

		g_TickCounters.Start(g_nSphereTicks);
		fSin = SinDegrees(fAngle);
		fCos = CosDegrees(fAngle);
		g_TickCounters.Stop(g_nSphereTicks);

		end.m_vCenter = frame.m_vPos + frame.m_vForward * fCos * vScale.z;
		end.m_vUp = frame.m_vUp;
		end.m_fHeight = vScale.y * fSin;
		end.m_vRight = frame.m_vRight;
		end.m_fWidth = vScale.x * fSin;
		end.m_fAngle = m_fTurn;

		if(!pStrip)
			continue;

		pStrip->m_Corners[0].m_Color = m_Color;
		pStrip->m_Corners[1].m_Color = m_Color;
		pStrip->m_Corners[2].m_Color = m_Color;
		pStrip->m_Corners[3].m_Color = m_Color;
		pStrip->m_fU = fOldPart * m_fRepeatU + m_fU;
		pStrip->m_fScaleU = fPart * m_fRepeatU + m_fU - pStrip->m_fU;
		pStrip->m_fV = m_fV;
		pStrip->m_fScaleV = m_fRepeatV;
		pStrip->AddCylinder(&start, &end);

		if(fPart >= m_fEnd)
			break;
	}
}


void StripSphere::CreateObject(char *pSprite)
{
	if(m_hObject)
		return;

	ObjectCreateStruct create;
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE;
	create.m_Flags2 = 0x10;
	if(pSprite)
	{
		create.m_Flags |= FLAG_LINESYSTEMSPRITE;
		strcpy(create.m_Filename, pSprite);
	}

	m_hObject = MakeObject(&create);
	m_bOwner = true;
}


void StripSphere::DeleteObject()
{
	if(m_hObject && m_bOwner)
	{
		if(g_pObjectHook)
			g_pObjectHook->OnDelete(ObjectRef(m_hObject));
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
		m_bOwner = false;
	}
}


void StripSphere::DeletePolys()
{
	for(int i=0; i < m_nStrips; i++)
	{
		if(m_pStrips[i])
			m_pStrips[i]->DeleteAll();
	}
}


void StripSphere::Remove()
{
	DeletePolys();
	DeleteObject();

	for(int i=0; i < m_nStrips; i++)
	{
		if(m_pStrips[i])
		{
			delete m_pStrips[i];
			m_pStrips[i] = 0;
		}
	}
}
