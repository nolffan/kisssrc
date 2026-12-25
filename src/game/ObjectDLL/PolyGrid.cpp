// PolyGrid.cpp -- PolyGrid, a surface that moves: water, or a plasma.
//
// object.lto 0x100f7840 to 0x100f8890. The names of the functions are ours.

#include <string.h>
#include "PolyGrid.h"
#include "CacheList.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "Random.h"
#include "SaveLoad.h"

#define SFX_POLYGRID		1
#define MAX_POLYGRID_POLIES	0x7fff


BEGIN_CLASS(PolyGrid)
	ADD_VECTORPROP_FLAG(Dims, PF_DIMS | PF_LOCALDIMS)
	ADD_COLORPROP_FLAG(Color1, 255.0f, 255.0f, 255.0f, 0)
	ADD_COLORPROP_FLAG(Color2, 255.0f, 255.0f, 255.0f, 0)
	ADD_STRINGPROP_FLAG(SpriteSurfaceName, "Sprites\\VolumeBrushSprites\\Water1.spr", 0)
	ADD_REALPROP_FLAG(XScaleMin, 15.0f, 0)
	ADD_REALPROP_FLAG(XScaleMax, 15.0f, 0)
	ADD_REALPROP_FLAG(YScaleMin, 15.0f, 0)
	ADD_REALPROP_FLAG(YScaleMax, 15.0f, 0)
	ADD_REALPROP_FLAG(XScaleDuration, 10.0f, 0)
	ADD_REALPROP_FLAG(YScaleDuration, 10.0f, 0)
	ADD_REALPROP_FLAG(XPan, 10.0f, 0)
	ADD_REALPROP_FLAG(YPan, 10.0f, 0)
	ADD_REALPROP_FLAG(Alpha, 0.7f, 0)
	ADD_LONGINTPROP_FLAG(NumPolies, 160, 0)
	PROP_DEFINEGROUP(PlasmaInfo, PF_GROUP1)
		ADD_LONGINTPROP_FLAG(PlasmaType, 1, PF_GROUP1)
		ADD_LONGINTPROP_FLAG(Ring1Rate, 50, PF_GROUP1)
		ADD_LONGINTPROP_FLAG(Ring2Rate, 10, PF_GROUP1)
		ADD_LONGINTPROP_FLAG(Ring3Rate, 30, PF_GROUP1)
		ADD_LONGINTPROP_FLAG(Ring4Rate, 20, PF_GROUP1)
END_CLASS_DEFAULT_FLAGS(PolyGrid, ClientSFX, NULL, NULL, 0)


PolyGrid::PolyGrid()
{
	VEC_SET(m_vMin, -32.0f, -32.0f, 0.0f);
	VEC_SET(m_vMax, 32.0f, 32.0f, 0.0f);
	VEC_SET(m_vColor1, 50.0f, 50.0f, 200.0f);
	VEC_SET(m_vColor2, 0.0f, 0.0f, 220.0f);
	m_fXScaleMin = 15.0f;
	m_fXScaleMax = 15.0f;
	m_fYScaleMin = 15.0f;
	m_fYScaleMax = 15.0f;
	m_fXScaleDuration = 10.0f;
	m_fYScaleDuration = 10.0f;
	m_fXPan = 10.0f;
	m_fYPan = 10.0f;
	m_fAlpha = 0.7f;
	m_bFromLevel = false;
	m_nPolies = 160;
	m_nPlasmaType = 1;
	m_nRingRate[0] = 50;
	m_nRingRate[1] = 10;
	m_nRingRate[2] = 30;
	m_nRingRate[3] = 20;
}


void PolyGrid::Setup(DVector *pMin, DVector *pMax, DVector *pTroughColor, DVector *pCrestColor,
	char *pSprite, float fXScaleMin, float fXScaleMax, float fYScaleMin, float fYScaleMax,
	float fXScaleDuration, float fYScaleDuration, float fXPan, float fYPan,
	float fAlpha, DDWORD nPolies)
{
	if(!pMin || !pMax || !pTroughColor || !pCrestColor || nPolies < 4)
		return;

	VEC_COPY(m_vMin, *pMin);
	VEC_COPY(m_vMax, *pMax);
	g_pServerDE->SetObjectDims(m_hObject, pMin, pMax);
	VEC_COPY(m_vColor1, *pTroughColor);
	VEC_COPY(m_vColor2, *pCrestColor);

	D_WORD nTrough = ColorTo565(pTroughColor);
	D_WORD nCrest = ColorTo565(pCrestColor);

	if(nPolies > MAX_POLYGRID_POLIES)
		nPolies = MAX_POLYGRID_POLIES;

	HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
	g_pServerDE->WriteToMessageByte(hWrite, SFX_POLYGRID);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMin);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMax);
	g_pServerDE->WriteToMessageWord(hWrite, nTrough);
	g_pServerDE->WriteToMessageWord(hWrite, nCrest);
	g_pServerDE->WriteToMessageFloat(hWrite, fXScaleMin);
	g_pServerDE->WriteToMessageFloat(hWrite, fXScaleMax);
	g_pServerDE->WriteToMessageFloat(hWrite, fYScaleMin);
	g_pServerDE->WriteToMessageFloat(hWrite, fYScaleMax);
	g_pServerDE->WriteToMessageFloat(hWrite, fXScaleDuration);
	g_pServerDE->WriteToMessageFloat(hWrite, fYScaleDuration);
	g_pServerDE->WriteToMessageFloat(hWrite, fXPan);
	g_pServerDE->WriteToMessageFloat(hWrite, fYPan);
	g_pServerDE->WriteToMessageFloat(hWrite, fAlpha);
	g_pServerDE->WriteToMessageString(hWrite, pSprite);
	g_pServerDE->WriteToMessageWord(hWrite, (D_WORD)nPolies);
	g_pServerDE->WriteToMessageByte(hWrite, m_nPlasmaType);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[0]);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[1]);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[2]);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[3]);
	g_pServerDE->EndMessage(hWrite);
}


// Copies a path. Each '\', and each pair of them, becomes one '/'.
inline void CopyPath(char *pDest, char *pSrc)
{
	unsigned int i, j;
	for(i=0, j=0; i < POLYGRID_NAME_LEN && pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}

	if(i < POLYGRID_NAME_LEN)
		pDest[j] = 0;
	else
		pDest[POLYGRID_NAME_LEN] = 0;
}


void PolyGrid::PreCreate(ObjectCreate *pCreate, int nType)
{
	*pCreate->m_pFlags = FLAG_VISIBLE;

	PropReader props;
	char *pName;
	long nVal;

	props.GetString(&pName, "SpriteSurfaceName");
	if(pName)
		CopyPath(m_Sprite, pName);

	if(g_pServerDE->GetPropVector("Dims", &m_vMin) == DE_OK)
	{
		VEC_COPY(m_vMax, m_vMin);
		m_bFromLevel = true;
	}

	g_pServerDE->GetPropVector("Color1", &m_vColor1);
	g_pServerDE->GetPropVector("Color2", &m_vColor2);
	g_pServerDE->GetPropReal("XScaleMin", &m_fXScaleMin);
	g_pServerDE->GetPropReal("XScaleMax", &m_fXScaleMax);
	g_pServerDE->GetPropReal("YScaleMin", &m_fYScaleMin);
	g_pServerDE->GetPropReal("YScaleMax", &m_fYScaleMax);
	g_pServerDE->GetPropReal("XScaleDuration", &m_fXScaleDuration);
	g_pServerDE->GetPropReal("YScaleDuration", &m_fYScaleDuration);
	g_pServerDE->GetPropReal("XPan", &m_fXPan);
	g_pServerDE->GetPropReal("YPan", &m_fYPan);
	g_pServerDE->GetPropReal("Alpha", &m_fAlpha);

	if(g_pServerDE->GetPropLongInt("NumPolies", &nVal) == DE_OK)
		m_nPolies = nVal;

	g_pServerDE->GetPropLongInt("PlasmaType", &nVal);
	m_nPlasmaType = (DBYTE)nVal;
	g_pServerDE->GetPropLongInt("Ring1Rate", &nVal);
	m_nRingRate[0] = (DBYTE)nVal;
	g_pServerDE->GetPropLongInt("Ring2Rate", &nVal);
	m_nRingRate[1] = (DBYTE)nVal;
	g_pServerDE->GetPropLongInt("Ring3Rate", &nVal);
	m_nRingRate[2] = (DBYTE)nVal;
	g_pServerDE->GetPropLongInt("Ring4Rate", &nVal);
	m_nRingRate[3] = (DBYTE)nVal;
}


void PolyGrid::InitialUpdate(DVector *pMovement, int nType)
{
	if(nType != (int)INITIALUPDATE_SAVEGAME)
	{
		g_pServerDE->SetObjectUserFlags(m_hObject, 2);

		if(m_bFromLevel)
			Setup(&m_vMin, &m_vMax, &m_vColor1, &m_vColor2, m_Sprite,
				m_fXScaleMin, m_fXScaleMax, m_fYScaleMin, m_fYScaleMax,
				m_fXScaleDuration, m_fYScaleDuration, m_fXPan, m_fYPan, m_fAlpha, m_nPolies);
	}

	CacheFiles();
}


void PolyGrid::CacheFiles()
{
	if(m_Sprite[0])
		g_CacheList.Add(FT_SPRITE, m_Sprite);
}


void PolyGrid::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMin);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMax);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vColor1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vColor2);
	SaveFloat(hWrite, m_fXScaleMin);
	SaveFloat(hWrite, m_fXScaleMax);
	SaveFloat(hWrite, m_fYScaleMin);
	SaveFloat(hWrite, m_fYScaleMax);
	SaveFloat(hWrite, m_fXScaleDuration);
	SaveFloat(hWrite, m_fYScaleDuration);
	SaveFloat(hWrite, m_fXPan);
	SaveFloat(hWrite, m_fYPan);
	SaveFloat(hWrite, m_fAlpha);
	g_pServerDE->WriteToMessageByte(hWrite, m_nPlasmaType);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[0]);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[1]);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[2]);
	g_pServerDE->WriteToMessageByte(hWrite, m_nRingRate[3]);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPolies);
	g_pServerDE->WriteToMessageString(hWrite, m_Sprite);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFromLevel);
}


void PolyGrid::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	g_pServerDE->ReadFromMessageVector(hRead, &m_vMin);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vMax);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vColor1);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vColor2);
	m_fXScaleMin = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fXScaleMax = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYScaleMin = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYScaleMax = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fXScaleDuration = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYScaleDuration = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fXPan = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYPan = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAlpha = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nPlasmaType = g_pServerDE->ReadFromMessageByte(hRead);
	m_nRingRate[0] = g_pServerDE->ReadFromMessageByte(hRead);
	m_nRingRate[1] = g_pServerDE->ReadFromMessageByte(hRead);
	m_nRingRate[2] = g_pServerDE->ReadFromMessageByte(hRead);
	m_nRingRate[3] = g_pServerDE->ReadFromMessageByte(hRead);
	m_nPolies = g_pServerDE->ReadFromMessageDWord(hRead);
	strncpy(m_Sprite, g_pServerDE->ReadFromMessageString(hRead), POLYGRID_NAME_LEN);
	m_Sprite[POLYGRID_NAME_LEN] = 0;
	m_bFromLevel = g_pServerDE->ReadFromMessageByte(hRead);
}
