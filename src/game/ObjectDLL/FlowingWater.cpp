// FlowingWater.cpp -- CFlowingWater, a mesh with flowing water.
//
// object.lto 0x10039730 to 0x1003a2d0.

#include <stdlib.h>
#include "FlowingWater.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PropReader.h"
#include "Rotation.h"
#include "WaterMesh.h"
#include "../Shared/MsgIds.h"


BEGIN_CLASS(CFlowingWater)
	ADD_STRINGPROP_FLAG(mesh_name, "", 0)
	ADD_LONGINTPROP_FLAG(keyframe, 0, 0)
	ADD_REALPROP_FLAG(velocity, 0.0f, 0)
	ADD_STRINGPROP_FLAG(grid_sizes, "64", 0)
END_CLASS_DEFAULT_FLAGS(CFlowingWater, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


int		ParseArgs(char *pText, char **ppArgs);		// 0x10103940: cuts the text into words

static char		*s_pWords[100];						// 0x101526d8


CFlowingWater::CFlowingWater()
{
	m_fVelocity = 0.0f;
	m_nKeyframe = 0;
	m_nGridSizes[3] = 0;
	m_nGridSizes[2] = 0;
	m_nGridSizes[1] = 0;
	m_nGridSizes[0] = 0;
}


CFlowingWater::~CFlowingWater()
{
}


void CFlowingWater::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader prop;
		prop.GetFloat(&m_fVelocity, "velocity");
		prop.GetLong(&m_nKeyframe, "keyframe");

		FixedString<256> meshName;
		prop.GetString256(meshName, "mesh_name");
		FixedString<256> gridSizes;
		prop.GetString256(gridSizes, "grid_sizes");

		char text[256];
		strcpy(text, gridSizes);
		int nWords = ParseArgs(text, s_pWords);
		if(nWords > 0)
			m_nGridSizes[0] = atoi(s_pWords[0]);
		if(nWords > 1)
			m_nGridSizes[1] = atoi(s_pWords[1]);
		if(nWords > 2)
			m_nGridSizes[2] = atoi(s_pWords[2]);
		if(nWords > 3)
			m_nGridSizes[3] = atoi(s_pWords[3]);

		m_MeshName.Set(meshName);
		if(m_fVelocity < 0.0f)
			m_fVelocity = 0.0f;
		if(m_fVelocity > 1024.0f)
			m_fVelocity = 1024.0f;
	}
}


void CFlowingWater::InitialUpdate(int nType)
{
	if(nType != 3)
	{
		g_WaterMeshes.Add(m_MeshName);

		ObjectMessage msg(this);
		msg.WriteObject(m_hObject);
		msg.WriteByte(SFX_WATERMESH);

		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		msg.WriteVector(vPos);

		Rotation rot;
		g_pServerDE->GetObjectRotation(m_hObject, &rot);
		msg.WriteRotation(rot);

		msg.WriteFloat(m_fVelocity);
		msg.WriteString(m_MeshName);
		msg.WriteDWord(m_nKeyframe);
		msg.WriteWord(m_nGridSizes[0]);
		msg.WriteWord(m_nGridSizes[1]);
		msg.WriteWord(m_nGridSizes[2]);
		msg.WriteWord(m_nGridSizes[3]);
		msg.SendToAll(MID_SFX);
		g_pServerDE->RemoveObject(m_hObject);
	}
}
