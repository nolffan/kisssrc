// SceneLight.cpp -- one light of a scene in the menus.
//
// cshell.dll 0x200106d0 to 0x20010d10. The names are ours.

#include "SceneLight.h"
#include "ClientUtil.h"
#include "ObjectCreate.h"


SceneLight::SceneLight()
{
	m_fPitch = m_fYaw = m_fRoll = 0.0f;
	VEC_INIT(m_vSpeed);
	VEC_SET(m_vColor, 1.0f, 1.0f, 1.0f);
	m_nMove = 0;
	m_hLight = 0;
	m_hObject = 0;
	m_hSprite = 0;
	m_pfnUpdate = 0;
	m_fTimer = 0.0f;
	m_fTimer2 = 0.0f;
}


SceneLight::~SceneLight()
{
	Term();
}


void SceneLight::Create(int nUnknown)
{
	ObjectCreate create(OT_LIGHT);

	*create.m_pFlags = FLAG_VISIBLE | FLAG_DONTLIGHTBACKFACING;
	m_hLight = CreateObject(&create);
	if(m_hLight)
	{
		DVector vPos;
		VEC_SET(vPos, 0.0f, 0.0f, 172.0f);
		g_pClientDE->SetObjectPos(m_hLight, &vPos);

		DRotation rRot;
		ROT_INIT(rRot);
		g_pClientDE->SetObjectRotation(m_hLight, &rRot);
		g_pClientDE->SetLightColor(m_hLight, 1.0f, 1.0f, 10.0f);
		g_pClientDE->SetLightRadius(m_hLight, 512.0f);
	}
}


void SceneLight::Update(float fTime)
{
	DVector vPos;

	if(fTime > 0.2f)
		fTime = 0.2f;

	switch(m_nMove)
	{
		case LIGHTMOVE_ORBIT:
			if(m_hObject)
			{
				g_pClientDE->GetObjectPos(m_hObject, &vPos);
				OrbitObject(m_hLight, vPos, &m_fPitch, m_vSpeed.x * fTime, &m_fYaw, m_vSpeed.y * fTime, false);
			}
			break;
		case LIGHTMOVE_ORBITTIMED:
			if(m_hObject && m_fTimer2 > 2.0f)
			{
				g_pClientDE->GetObjectPos(m_hObject, &vPos);
				OrbitObject(m_hLight, vPos, &m_fPitch, m_vSpeed.x * fTime, &m_fYaw, m_vSpeed.y * fTime, false);
			}
			break;
		case LIGHTMOVE_WITH:
			if(m_hObject)
			{
				g_pClientDE->GetObjectPos(m_hObject, &vPos);
				g_pClientDE->SetObjectPos(m_hLight, &vPos);
			}
			break;
		case LIGHTMOVE_NODE:
			if(m_hObject)
			{
				if(g_pClientDE->GetModelNodeTransform(m_hObject, m_NodeName, &m_vNode, &m_rNode) == DTRUE)
					g_pClientDE->SetObjectPos(m_hLight, &m_vNode);
			}
			break;
	}

	if(m_hSprite)
	{
		g_pClientDE->GetObjectPos(m_hLight, &vPos);
		g_pClientDE->SetObjectPos(m_hSprite, &vPos);
	}

	if(m_pfnUpdate)
		m_pfnUpdate(this, fTime);
}


void SceneLight::Term()
{
	if(m_hLight)
		g_pClientDE->DeleteObject(m_hLight);
	if(m_hSprite)
		g_pClientDE->DeleteObject(m_hSprite);
	m_hObject = 0;
	m_hLight = 0;
	m_hSprite = 0;
	m_pfnUpdate = 0;
	m_fTimer = 0.0f;
	m_fTimer2 = 0.0f;
}


HLOCALOBJ SceneLight::CreateSprite(DBYTE nType, char *pFile, char *pSkin, DDWORD dwFlags)
{
	if(nType != OT_MODEL && nType != OT_SPRITE)
		return 0;

	ObjectCreate create(nType);
	create.SetFilename(pFile);
	create.SetSkinName(pSkin);
	*create.m_pFlags = dwFlags;
	m_hSprite = CreateObject(&create);
	if(m_hSprite)
	{
		DVector vPos;
		VEC_INIT(vPos);
		g_pClientDE->SetObjectPos(m_hSprite, &vPos);

		DRotation rRot;
		ROT_INIT(rRot);
		g_pClientDE->SetObjectRotation(m_hSprite, &rRot);
		g_pClientDE->SetObjectColor(m_hSprite, 1.0f, 1.0f, 1.0f, 1.0f);

		DVector vScale;
		VEC_SET(vScale, 0.25f, 0.25f, 0.25f);
		g_pClientDE->SetObjectScale(m_hSprite, &vScale);
	}
	return m_hSprite;
}
